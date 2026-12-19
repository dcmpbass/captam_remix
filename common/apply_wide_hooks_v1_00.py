#!/usr/bin/env python3
# v1.00 — Apply or verify the optional Hor+ ultrawide hooks in locally generated title code.
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 dcmpbass
"""Apply or verify the optional ultrawide hooks described by a title's wide-hooks JSON spec.

The installer runs this after `rexglue codegen` and before the build (--apply), and again after the
build (--verify). Each hooked function is found by name in the generated units. Its exact text must
match the pinned SHA-256 before it is edited, and the edited text must match the pinned result.
Anything unexpected stops the install; rerun the installer with --no-wide-hooks to build without
the optional hooks. The hooks stay inactive unless the launcher enables them (see the README).

usage: apply_wide_hooks_v1_00.py SPEC RECOMP_DIR (--check | --apply | --verify [--executable FILE])
"""

import argparse
import hashlib
import json
import os
from pathlib import Path
import sys
import tempfile

BLOCK_END = "\n}\n"


class HookError(Exception):
    pass


def sha256(text):
    return hashlib.sha256(text.encode("utf-8")).hexdigest()


def read_units(folder, prefix):
    folder = Path(folder)
    units = {}
    for path in sorted(folder.glob(f"{prefix}_recomp.*.cpp")):
        if path.is_symlink() or not path.is_file():
            raise HookError(f"unexpected generated unit: {path.name}")
        units[path.name] = path.read_text(encoding="utf-8")
    if not units:
        raise HookError(f"no generated {prefix}_recomp.*.cpp units in {folder}")
    return units


def find_block(units, address):
    """Return (unit name, block) for the one definition of sub_<address>."""
    tag = f"DEFINE_REX_FUNC(sub_{address}) {{\n"
    found = [(name, text) for name, text in units.items() if tag in text]
    if len(found) != 1 or found[0][1].count(tag) != 1:
        raise HookError(f"expected one definition of sub_{address}, found {len(found)} units")
    name, text = found[0]
    start = text.index(tag)
    if start and text[start - 1] != "\n":
        raise HookError(f"sub_{address} does not start a line")
    end = text.find(BLOCK_END, start)
    if end < 0:
        raise HookError(f"no end for sub_{address}")
    return name, text[start:end + len(BLOCK_END)]


def edit_block(block, address, edits):
    for old, new in edits:
        if block.count(old) != 1:
            raise HookError(f"sub_{address}: expected one edit anchor, found {block.count(old)}")
        block = block.replace(old, new)
    return block


def load_spec(path):
    spec = json.loads(Path(path).read_text(encoding="utf-8"))
    if spec.get("version") != "v1.00" or spec.get("placement") not in ("prepend", "after-first-line"):
        raise HookError("unsupported wide-hooks spec")
    if not spec.get("functions") or not spec["unit_glob"].endswith("_recomp.*.cpp"):
        raise HookError("incomplete wide-hooks spec")
    return spec


def add_include(text, spec):
    line = spec["include"] + "\n"
    if spec["placement"] == "prepend":
        return line + text
    first, newline, rest = text.partition("\n")
    if not newline:
        raise HookError("generated unit has no first line")
    return first + "\n" + line + rest


def plan(spec, recomp):
    """Return {unit: new text} after checking every pinned digest."""
    prefix = spec["unit_glob"].split("_recomp.")[0]
    units = read_units(Path(recomp) / "generated/default", prefix)
    include = spec["include"] + "\n"
    if any(include in text for text in units.values()):
        raise HookError("the generated code already contains the hooks; use a fresh output directory")
    result = {}
    for address, item in sorted(spec["functions"].items()):
        name, block = find_block({n: result.get(n, t) for n, t in units.items()}, address)
        if sha256(block) != item["sha256_before"]:
            raise HookError(f"sub_{address} differs from the supported code generation")
        edited = edit_block(block, address, item["edits"])
        if sha256(edited) != item["sha256_after"]:
            raise HookError(f"sub_{address} edit result differs from the pinned result")
        text = result.get(name, units[name])
        result[name] = text.replace(block, edited, 1)
    return {name: add_include(text, spec) for name, text in result.items()}


def verify(spec, recomp, executable=None):
    prefix = spec["unit_glob"].split("_recomp.")[0]
    units = read_units(Path(recomp) / "generated/default", prefix)
    include = spec["include"] + "\n"
    touched = set()
    for address, item in sorted(spec["functions"].items()):
        name, block = find_block(units, address)
        if sha256(block) != item["sha256_after"]:
            raise HookError(f"sub_{address} is not in its hooked form after the build")
        touched.add(name)
    for name, text in units.items():
        if text.count(include) != (1 if name in touched else 0):
            raise HookError(f"unexpected hook include state in {name}")
    if executable is not None:
        marker = spec["binary_marker"].encode()
        if marker not in Path(executable).read_bytes():
            raise HookError("the built executable does not contain the hooks")
    return len(spec["functions"]), len(touched)


def write_units(recomp, texts):
    folder = Path(recomp) / "generated/default"
    for name, text in texts.items():
        target = folder / name
        mode = target.stat().st_mode & 0o777
        handle, temporary = tempfile.mkstemp(prefix=f".{name}.", dir=folder)
        try:
            with os.fdopen(handle, "w", encoding="utf-8", newline="") as stream:
                stream.write(text)
            os.chmod(temporary, mode)
            os.replace(temporary, target)
        except BaseException:
            if os.path.exists(temporary):
                os.unlink(temporary)
            raise


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("spec")
    parser.add_argument("recomp")
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--check", action="store_true")
    mode.add_argument("--apply", action="store_true")
    mode.add_argument("--verify", action="store_true")
    parser.add_argument("--executable")
    args = parser.parse_args()
    try:
        spec = load_spec(args.spec)
        header = Path(args.recomp) / "src" / spec["header"]
        if not header.is_file():
            raise HookError(f"missing hook header src/{spec['header']}")
        if args.verify:
            functions, units = verify(spec, args.recomp, args.executable)
            print(f"Ultrawide hooks verified: {functions} functions in {units} units")
            return 0
        texts = plan(spec, args.recomp)
        if args.apply:
            write_units(args.recomp, texts)
        print(f"Ultrawide hooks {'applied' if args.apply else 'checked'}: "
              f"{len(spec['functions'])} functions in {len(texts)} units")
        return 0
    except (OSError, ValueError, KeyError, HookError) as error:
        print(f"Ultrawide hooks: {error}", file=sys.stderr)
        print("Rerun the installer with --no-wide-hooks to build without the optional hooks.", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
