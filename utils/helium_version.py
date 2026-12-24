#!/usr/bin/env python3

# Copyright 2025 The Helium Authors
# You can use, redistribute, and/or modify this source code under
# the terms of the GPL-3.0 license that can be found in the LICENSE file.
"""
Script to generate Helium version numbers
and inject them into the Chromium build tree.
"""

import argparse
from pathlib import Path

CHROME_VERSION_BASE = 136


def get_version_part(path):
    """
    Gets the (first) digit representing a part of
    the version from a particular file.
    """
    with open(path, "r", encoding="utf-8") as file:
        return int(file.readline().split(".")[0].strip())


def append_version(file, name, version):
    """Appends a version part to the chromium VERSION file"""
    file.write(f"{name}={version}\n")


def check_existing_version(path):
    """Verifies that the version has not yet been added to the build tree"""
    with open(path, "r", encoding="utf-8") as file:
        if "HELIUM" in file.read():
            raise ValueError("file already contains helium versioning")


def parse_args():
    """Argument parsing"""
    parser = argparse.ArgumentParser()
    parser.add_argument("--tree", type=Path, required=True)
    parser.add_argument("--platform-tree", type=Path)
    parser.add_argument("--chromium-tree", type=Path)
    parser.add_argument("--print", action=argparse.BooleanOptionalAction)
    args = parser.parse_args()
    return (args.tree, args.platform_tree, args.chromium_tree, args.print)


def get_edition_version(platform_tree, derived):
    """
    Returns the version the product reports, which an edition may name outright.

    A platform tree that ships a version.txt says "this is version X" and the
    derived parts stop mattering to the product string; one that does not keeps
    Helium's own MAJOR.MINOR.PATCH.PLATFORM.  The four derived parts are still
    written into chrome/VERSION either way, because the macOS plist and the
    Windows installer resources name them individually.
    """
    if platform_tree is None:
        return derived

    version_path = platform_tree / "version.txt"
    if not version_path.is_file():
        return derived

    with open(version_path, "r", encoding="utf-8") as file:
        version = file.readline().strip()
    return version or derived


def get_version_parts(tree, platform_tree):
    """Compiles all the version parts into the full version"""
    version_paths = {
        "HELIUM_MAJOR": tree / "version.txt",
        "HELIUM_MINOR": tree / "chromium_version.txt",
        "HELIUM_PATCH": tree / "revision.txt",
    }

    if platform_tree is not None:
        version_paths["HELIUM_PLATFORM"] = platform_tree / "revision.txt"

    version_parts = {}
    for name, path in version_paths.items():
        delta = 0 if name != "HELIUM_MINOR" else -CHROME_VERSION_BASE
        version_parts[name] = str(get_version_part(path) + delta)

    version_parts["HELIUM_VERSION"] = get_edition_version(
        platform_tree, ".".join(version_parts.values()))
    return version_parts


def main():
    """CLI entrypoint"""
    tree, platform_tree, chromium_tree, should_print = parse_args()

    version_parts = get_version_parts(tree, platform_tree)
    if should_print:
        print(version_parts["HELIUM_VERSION"])
    else:
        chrome_version_path = chromium_tree / "chrome/VERSION"
        check_existing_version(chrome_version_path)
        with open(chrome_version_path, "a", encoding="utf-8") as file:
            for name, version in version_parts.items():
                append_version(file, name, version)


if __name__ == "__main__":
    main()
