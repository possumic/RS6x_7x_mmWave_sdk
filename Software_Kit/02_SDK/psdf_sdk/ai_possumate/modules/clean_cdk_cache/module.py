#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""psmate clean-cdk-cache module: delete CDK build cache files."""

from __future__ import annotations

import argparse
import subprocess
from pathlib import Path


COMMAND = "clean-cdk-cache"
SCRIPT_PATH = Path(__file__).resolve()
RELEASE_ROOT = SCRIPT_PATH.parents[2]
TOOL_PATH = RELEASE_ROOT / "tools" / "clean_cdk_cache.ps1"


def run_clean_cdk_cache(args: argparse.Namespace, engine) -> int:
    if not TOOL_PATH.is_file():
        return engine.fail(
            f"Bundled clean_cdk_cache.ps1 was not found: {TOOL_PATH}",
            2,
        )

    project_root = args.project_root
    if not project_root:
        try:
            sdk_root = engine.find_sdk_root(
                getattr(args, "sdk_root", None),
                required=False,
            )
            if sdk_root is not None:
                project_root = str(Path(sdk_root) / "project")
        except Exception:
            pass

    command = [
        "powershell.exe",
        "-NoProfile",
        "-ExecutionPolicy",
        "Bypass",
        "-File",
        str(TOOL_PATH),
    ]
    if project_root:
        command += ["-ProjectRoot", project_root]
    if args.dry_run:
        command.append("-WhatIf")

    print(f"CLEAN_CDK_SCRIPT={TOOL_PATH}")
    print(f"CLEAN_CDK_PROJECT_ROOT={project_root or 'auto (SDK project)'}")
    print(f"CLEAN_CDK_DRY_RUN={str(args.dry_run).lower()}")

    proc = subprocess.run(command, check=False)
    if proc.returncode != 0:
        return engine.fail(
            "clean_cdk_cache.ps1 failed.",
            proc.returncode or 1,
        )

    print("CLEAN_CDK_CACHE_OK=1")
    return 0


def add_parser(sub, engine) -> None:
    parser = sub.add_parser(
        COMMAND,
        help="Clean generated CDK build cache under the SDK project tree.",
    )
    parser.add_argument(
        "--project-root",
        default=None,
        help="SDK project root. Defaults to <sdk>/project.",
    )
    parser.add_argument(
        "--dry-run",
        action="store_true",
        help="Preview files that would be removed.",
    )
    parser.set_defaults(handler=lambda args: run_clean_cdk_cache(args, engine))
