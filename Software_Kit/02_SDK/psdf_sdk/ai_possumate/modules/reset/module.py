#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""psmate reset module: reset the radar through the bundled reset script."""

from __future__ import annotations

import argparse
import subprocess
from pathlib import Path


COMMAND = "reset"
SCRIPT_PATH = Path(__file__).resolve()
RELEASE_ROOT = SCRIPT_PATH.parents[2]
TOOL_PATH = RELEASE_ROOT / "tools" / "reset.ps1"


def run_reset(args: argparse.Namespace, engine) -> int:
    if not TOOL_PATH.is_file():
        return engine.fail(
            f"Bundled reset.ps1 was not found: {TOOL_PATH}",
            2,
        )

    try:
        port = engine.pick_port(args.port)
        baud = int(args.baud)
    except Exception as exc:
        return engine.fail(str(exc), 1)

    if baud <= 0:
        return engine.fail("--baud must be positive.", 1)
    if args.retry_times < 1 or args.wait_ack_timeout_ms < 0:
        return engine.fail(
            "--retry-times must be >= 1 and --wait-ack-timeout-ms must be >= 0.",
            1,
        )

    dll_path = None
    try:
        sdk_root = engine.find_sdk_root(
            getattr(args, "sdk_root", None),
            required=False,
        )
        dll_path = engine.find_download_dll(
            getattr(args, "dll_path", None),
            sdk_root,
            required=False,
        )
    except Exception:
        dll_path = None

    command = [
        "powershell.exe",
        "-NoProfile",
        "-ExecutionPolicy",
        "Bypass",
        "-File",
        str(TOOL_PATH),
        "-Port",
        port,
        "-BaudRate",
        str(baud),
        "-RetryTimes",
        str(args.retry_times),
        "-WaitAckTimeoutMs",
        str(args.wait_ack_timeout_ms),
    ]
    if dll_path is not None:
        command += ["-DllPath", str(dll_path)]
    if args.dry_run:
        command += ["-DryRun", "True"]

    print(f"RESET_SCRIPT={TOOL_PATH}")
    print(f"RESET_PORT={port}")
    print(f"RESET_BAUD={baud}")
    print(f"RESET_DLL={dll_path if dll_path is not None else 'auto'}")

    proc = subprocess.run(command, check=False)
    if proc.returncode != 0:
        return proc.returncode

    print("RESET_COMMAND_OK=1")
    return 0


def add_parser(sub, engine) -> None:
    parser = sub.add_parser(
        COMMAND,
        help="Reset radar firmware with the bundled DownloadLib reset script.",
    )
    parser.add_argument(
        "--port",
        default=None,
        help="DownloadLib COM port. Defaults to psmate.conf or auto-detect.",
    )
    parser.add_argument(
        "--baud",
        default=engine.DEFAULT_BURN_BAUD,
        help="DownloadLib baud.",
    )
    parser.add_argument(
        "--retry-times",
        type=int,
        default=3,
        help="DownloadLib connection retry count.",
    )
    parser.add_argument(
        "--wait-ack-timeout-ms",
        type=int,
        default=5000,
        help="DownloadLib ACK timeout in milliseconds.",
    )
    parser.add_argument(
        "--dll",
        dest="dll_path",
        default=None,
        help="Optional DownloadLib.dll path.",
    )
    parser.add_argument(
        "--dry-run",
        action="store_true",
        help="Validate the reset environment without opening hardware.",
    )
    parser.set_defaults(handler=lambda args: run_reset(args, engine))
