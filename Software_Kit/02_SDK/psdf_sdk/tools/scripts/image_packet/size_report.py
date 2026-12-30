import os
import re
import xml.etree.ElementTree as ET
from collections import defaultdict
from pathlib import Path


METRIC_KEYS = ("xip", "sram-code", "sram-data")
EMPTY_SIZES = {key: 0 for key in METRIC_KEYS}

OBJECT_RULE_RE = re.compile(
    r"^\$\(IntermediateDirectory\)/(?P<obj>[^:\s]+)\$\(ObjectSuffix\):\s*(?P<src>.+?)\s*$"
)
SECTION_ROW_RE = re.compile(
    r"^\s*\[\s*\d+\]\s+(?P<name>\S+)\s+\S+\s+(?P<addr>[0-9a-fA-F]+)\s+[0-9a-fA-F]+\s+(?P<size>[0-9a-fA-F]+)"
)
CONTRIBUTION_RE = re.compile(
    r"^\s+(?P<a>\S+)\s+(?P<b>0x[0-9a-fA-F]+)\s+(?P<c>0x[0-9a-fA-F]+)\s+(?P<obj>.+?)\s*$"
)
CONTINUATION_RE = re.compile(
    r"^\s+(?P<addr>0x[0-9a-fA-F]+)\s+(?P<size>0x[0-9a-fA-F]+)\s+(?P<obj>.+?)\s*$"
)
FILL_RE = re.compile(
    r"^\s*\*fill\*\s+(?P<addr>0x[0-9a-fA-F]+)\s+(?P<size>0x[0-9a-fA-F]+)\s*$"
)


class PathNode:
    def __init__(self, name, is_dir=False, parent=None):
        self.name = name
        self.is_dir = is_dir
        self.parent = parent
        self.children = {}
        self.sizes = dict(EMPTY_SIZES)
        self.path = ""
        self.rel_path = ""
        self.depth = 0


class DirectoryTreeBuilder:
    def __init__(self, root_name="sdk"):
        self.root = PathNode(root_name, is_dir=True)
        self.all_nodes = [self.root]

    def add_path(self, rel_path, sizes):
        if not rel_path:
            return

        rel_path = rel_path.replace(os.sep, "/").replace("\\", "/")
        parts = [part for part in rel_path.split("/") if part not in ("", ".", "..")]
        if not parts:
            return

        current = self.root
        for i, part in enumerate(parts):
            is_last = i == len(parts) - 1
            if part not in current.children:
                node = PathNode(part, is_dir=not is_last, parent=current)
                node.depth = current.depth + 1
                current.children[part] = node
                self.all_nodes.append(node)
            else:
                node = current.children[part]

            if is_last:
                node.is_dir = False
                node.rel_path = "/".join(parts)
                for key in METRIC_KEYS:
                    node.sizes[key] += sizes.get(key, 0)

            current = node

    def add_paths(self, rel_paths):
        for rel_path, sizes in rel_paths.items():
            self.add_path(rel_path, sizes)

    def _sum_children(self, node):
        for child in node.children.values():
            self._sum_children(child)
            for key in METRIC_KEYS:
                node.sizes[key] += child.sizes[key]

    def get_root_node(self):
        self._sum_children(self.root)
        return self.root

    @staticmethod
    def _format_metric(size, total):
        if size <= 0:
            return "-"

        percent = (size * 100.0 / total) if total else 0.0
        if size >= 1024:
            return f"{size / 1024:9.2f}K {percent:6.2f}%"
        return f"{size:7}B {percent:6.2f}%"

    def _print_tree(self, node, prefix, is_last, totals):
        connector = "\\--- " if is_last else "+--- "
        file_tree = prefix + connector + node.name
        cells = [
            self._format_metric(node.sizes[key], totals[key])
            for key in METRIC_KEYS
        ]
        print(
            f"{file_tree:<68} | {cells[0]:>26} | {cells[1]:>26} | {cells[2]:>26}"
        )

        children = sorted(
            node.children.values(),
            key=lambda child: (not child.is_dir, child.name.lower()),
        )
        for i, child in enumerate(children):
            new_prefix = prefix + ("     " if is_last else "|    ")
            self._print_tree(child, new_prefix, i == len(children) - 1, totals)

    def print_tree(self):
        totals = {key: self.root.sizes[key] for key in METRIC_KEYS}
        print("\n+ sdk file stat")
        print(
            f"{'sdk tree':<68} | {'xip-code (KB / %)':>26} | "
            f"{'sram-code (KB / %)':>26} | {'sram-data (KB / %)':>26}"
        )
        print("-" * (68 + 4 + 26 * 3))
        self._print_tree(self.root, "", True, totals)
        print("-" * (68 + 4 + 26 * 3))
        total_cells = [
            self._format_metric(self.root.sizes[key], totals[key])
            for key in METRIC_KEYS
        ]
        print(
            f"{'Total':<68} | {total_cells[0]:>26} | "
            f"{total_cells[1]:>26} | {total_cells[2]:>26}"
        )


class SizeReport:
    def __init__(self):
        self.project_path = None
        self.sdk_path = None

    def get_object_source_map(self, project_dir, sdk_dir, project_name=None):
        project_mk = os.path.normpath(
            os.path.join(project_dir, str(project_name) + ".mk")
        )
        source_map = {}
        if not os.path.exists(project_mk):
            return source_map

        with open(project_mk, encoding="utf-8", errors="replace") as f:
            for line in f:
                match = OBJECT_RULE_RE.match(line)
                if not match:
                    continue

                src_path = match.group("src").strip()
                abs_src = os.path.normpath(os.path.join(project_dir, src_path))
                try:
                    rel_src = os.path.relpath(abs_src, sdk_dir)
                except ValueError:
                    continue
                source_map[match.group("obj") + ".o"] = rel_src.replace(os.sep, "/")

        return source_map

    def get_file_list(self, project_dir, sdk_dir, project_name):
        return list(self.get_object_source_map(project_dir, sdk_dir, project_name).values())

    def _get_memory_regions(self, map_file_path):
        sections = {}
        in_headers = False
        with open(map_file_path, encoding="utf-8", errors="replace") as f:
            for line in f:
                if line.startswith("Section Headers:"):
                    in_headers = True
                    continue
                if not in_headers:
                    continue
                if line.startswith("Key to Flags:"):
                    break

                match = SECTION_ROW_RE.match(line)
                if match:
                    addr = int(match.group("addr"), 16)
                    size = int(match.group("size"), 16)
                    sections[match.group("name")] = (addr, size)

        def section_range(name):
            addr, size = sections.get(name, (0, 0))
            return addr, addr + size

        sram_code_start, _ = section_range("isram_text")
        _, sram_rodata_end = section_range("isram_rodata")
        if sram_rodata_end == 0:
            _, sram_rodata_end = section_range("isram_text")

        sram_data_start, _ = section_range("dsram_data")
        _, sram_bss_end = section_range("dsram_bss")
        if sram_bss_end == 0:
            _, sram_bss_end = section_range("dsram_data")

        xip_code_start, _ = section_range("ixip_text")
        _, xip_rodata_end = section_range("ixip_rodata")
        if xip_rodata_end == 0:
            _, xip_rodata_end = section_range("ixip_text")

        stack_start, stack_end = section_range("dsram_stack")

        regions = {
            "sram-code": (sram_code_start, sram_rodata_end),
            "sram-data": (sram_data_start, sram_bss_end),
            "xip": (xip_code_start, xip_rodata_end),
            "sram-stack": (stack_start, stack_end),
        }
        return {"sections": sections, "regions": regions}

    def _region_for_addr(self, addr, memory_regions):
        regions = memory_regions["regions"]
        for key in METRIC_KEYS:
            start, end = regions[key]
            if start <= addr < end:
                return key
        return None

    def _resolve_input_path(self, raw_path):
        converted = raw_path.replace("\\", os.sep).replace("/", os.sep)
        if os.path.isabs(converted) or (
            len(converted) > 1 and converted[1] == ":"
        ):
            return os.path.normpath(converted)
        return os.path.normpath(os.path.join(self.project_path, converted))

    def _to_tree_path(self, abs_path):
        norm_path = os.path.normpath(abs_path)
        try:
            rel_path = os.path.relpath(norm_path, self.sdk_path)
        except ValueError:
            rel_path = os.path.abspath(norm_path)

        display = rel_path.replace(os.sep, "/")
        if display == ".." or display.startswith("../"):
            return "[toolchain]/" + Path(norm_path).name
        return display

    def _resolve_object(self, raw_object, source_map):
        norm = raw_object.replace("\\", "/")
        while norm.startswith("./"):
            norm = norm[2:]
        norm = re.sub(r"/+", "/", norm)

        if ".a(" in norm:
            idx = norm.find(".a(")
            archive_path = norm[: idx + 2]
            member = norm[idx + 3:]
            if member.endswith(")"):
                member = member[:-1]
            abs_archive = self._resolve_input_path(archive_path)
            return self._to_tree_path(abs_archive), member, True

        obj_name = os.path.basename(norm)
        if obj_name in source_map:
            return source_map[obj_name], None, False

        abs_obj = self._resolve_input_path(norm)
        return self._to_tree_path(abs_obj), None, False

    def _collect_file_sizes(self, map_file_path, source_map, memory_regions):
        file_sizes = defaultdict(dict)
        lib_info = defaultdict(
            lambda: {"sizes": dict(EMPTY_SIZES), "members": set()}
        )
        fill_stats = {
            "sram-code": 0,
            "sram-data": 0,
            "sram-stack": 0,
            "xip": 0,
            "other": 0,
        }

        started = False
        with open(map_file_path, encoding="utf-8", errors="replace") as f:
            for line in f:
                if "Linker script and memory map" in line:
                    started = True
                    continue
                if not started:
                    continue
                if "Cross Reference Table" in line or "Discarded input sections" in line:
                    break

                fill_match = FILL_RE.match(line)
                if fill_match:
                    addr = int(fill_match.group("addr"), 16)
                    size = int(fill_match.group("size"), 16)
                    region = self._region_for_addr(addr, memory_regions)
                    if region:
                        fill_stats[region] += size
                    else:
                        fill_stats["other"] += size
                    continue

                contribution_match = CONTRIBUTION_RE.match(line)
                if contribution_match:
                    second = contribution_match.group("b")
                    third = contribution_match.group("c")
                    obj = contribution_match.group("obj").strip()
                    addr = int(second, 16)
                    size = int(third, 16)

                    if not obj or "LONG" in obj or "*fill*" in obj:
                        continue

                    region = self._region_for_addr(addr, memory_regions)
                    if not region:
                        continue

                    file_path, member, is_lib = self._resolve_object(obj, source_map)
                    file_sizes[file_path][region] = (
                        file_sizes[file_path].get(region, 0) + size
                    )
                    if is_lib:
                        lib_info[file_path]["sizes"][region] += size
                        lib_info[file_path]["members"].add(member)
                    continue

                continuation_match = CONTINUATION_RE.match(line)
                if continuation_match:
                    addr = int(continuation_match.group("addr"), 16)
                    size = int(continuation_match.group("size"), 16)
                    obj = continuation_match.group("obj").strip()

                    if not obj or "LONG" in obj or "*fill*" in obj:
                        continue

                    region = self._region_for_addr(addr, memory_regions)
                    if not region:
                        continue

                    file_path, member, is_lib = self._resolve_object(obj, source_map)
                    file_sizes[file_path][region] = (
                        file_sizes[file_path].get(region, 0) + size
                    )
                    if is_lib:
                        lib_info[file_path]["sizes"][region] += size
                        lib_info[file_path]["members"].add(member)

        for rel_source in set(source_map.values()):
            if rel_source not in file_sizes:
                file_sizes[rel_source] = dict(EMPTY_SIZES)

        return {
            "files": {
                path: dict(sizes) for path, sizes in file_sizes.items()
            },
            "libs": {
                path: {
                    "sizes": dict(info["sizes"]),
                    "members": len(info["members"]),
                }
                for path, info in lib_info.items()
            },
            "fill": fill_stats,
        }

    def _print_memory_stat(self, memory_regions):
        regions = memory_regions["regions"]
        names = ("sram-code", "sram-data", "sram-stack", "xip")
        mem_section = {}
        for name in names:
            start, end = regions.get(name, (0, 0))
            mem_section[name] = {
                "start": start,
                "end": end,
                "size": max(0, end - start),
            }

        print("\n+ memory stat")
        print(
            f"{'memory-type':>16}: {'start-addr':>16} | {'end-addr':>16} | "
            f"{'size':>16} (KB / B)"
        )
        print("-" * 128)
        for name, info in mem_section.items():
            size = info["size"]
            print(
                f"{name:>16}: {hex(info['start']):>16} | {hex(info['end']):>16} | "
                f"{size / 1024:>6.2f}KB / {size:>8}"
            )

    def _print_lib_stat(self, libs):
        print("\n+ lib stat")
        print(
            f"{'lib path':74} | {'members':>8} | {'sram-code':>16} | "
            f"{'sram-data':>16} | {'xip-code':>16}"
        )
        print("-" * (74 + 4 + 8 + 16 * 3))
        for lib_path in sorted(libs.keys()):
            sizes = libs[lib_path]["sizes"]
            members = libs[lib_path]["members"]
            print(
                f"{lib_path:<74} | {members:>8} | {sizes['sram-code']:>16} | "
                f"{sizes['sram-data']:>16} | {sizes['xip']:>16}"
            )

    def _print_fill_stat(self, fill_stats):
        print("\n+ fill stat")
        print(
            f"{'fill-memory':>16}: {'sram-code-size':>16} | "
            f"{'sram-data-size':>16} | {'flash-size':>16} (Bytes)"
        )
        print("-" * 128)
        print(
            f"{' ':>16}: {fill_stats['sram-code']:>16} | "
            f"{fill_stats['sram-data']:>16} | {fill_stats['xip']:>16}"
        )

    def report(self):
        self.project_path = os.environ.get("CURRENT_PRJ_PATH")
        self.sdk_path = os.environ.get("SDK_ROOT_DIR")
        if not self.project_path or not self.sdk_path:
            raise RuntimeError("CURRENT_PRJ_PATH and SDK_ROOT_DIR must be set")

        project_cdkws = os.path.normpath(
            os.path.join(self.project_path, "project.cdkws")
        )
        root = ET.parse(project_cdkws).getroot()

        project_name = None
        cfg_name = None
        for sub in root.findall("BuildMatrix"):
            for cfg in sub.findall("WorkspaceConfiguration"):
                for prj in cfg.findall("Project"):
                    project_name = prj.get("Name")
                    cfg_name = prj.get("ConfigName")

        map_file_path = os.path.normpath(
            os.path.join(
                self.project_path, "Lst", str(cfg_name) + ".map"
            )
        )

        source_map = self.get_object_source_map(
            self.project_path, self.sdk_path, project_name
        )
        memory_regions = self._get_memory_regions(map_file_path)
        collected = self._collect_file_sizes(
            map_file_path, source_map, memory_regions
        )

        root_name = os.path.basename(os.path.normpath(self.sdk_path)) or "sdk"
        tree = DirectoryTreeBuilder(root_name)
        tree.add_paths(collected["files"])
        tree.get_root_node()
        tree.print_tree()

        self._print_memory_stat(memory_regions)
        self._print_lib_stat(collected["libs"])
        self._print_fill_stat(collected["fill"])
