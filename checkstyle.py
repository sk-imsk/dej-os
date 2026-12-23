#!/usr/bin/env python3
import os
import re
import sys

# Regex to find raw numbers (digits 0-9)
DIGIT_PATTERN = re.compile(r'\b\d+\b')

# Directories to completely ignore (like bootloaders, git, build dirs)
EXCLUDED_DIRS = {'limine', '.git', 'build', 'bin'}


def is_comment_line(line):
    stripped = line.strip()
    return stripped.startswith('//') or stripped.startswith('/*')


def check_forbidden_digits(filepath, lines):
    errors = 0
    for line_num, line in enumerate(lines, 1):
        if is_comment_line(line):
            continue

        matches = DIGIT_PATTERN.findall(line)
        if matches:
            print(
                f"STYLE ERROR: {filepath}:{line_num} -> "
                f"Found forbidden digits {matches}. Use the English language equivalents!"
            )
            errors += 1
    return errors


# Add new check functions here: each takes (filepath, lines) and returns an error count.
CHECKS = [
    check_forbidden_digits,
]


def check_file(filepath):
    try:
        with open(filepath, 'r', encoding='utf-8') as f:
            lines = f.readlines()
    except Exception as e:
        print(f"Warning: Could not read {filepath}: {e}")
        return 0

    return sum(check(filepath, lines) for check in CHECKS)


def iter_source_files(target_dir):
    for root, dirs, files in os.walk(target_dir):
        # Modify dirs in-place to prune excluded directories from os.walk
        dirs[:] = [d for d in dirs if d not in EXCLUDED_DIRS]

        for file in files:
            if file.endswith('.c'):
                yield os.path.join(root, file)


def main():
    target_dir = "src"

    if not os.path.exists(target_dir):
        print(f"❌ Error: Target directory '{target_dir}' does not exist.")
        sys.exit(1)

    total_errors = sum(check_file(path) for path in iter_source_files(target_dir))

    if total_errors > 0:
        print(f"\n❌ Patch rejected: {total_errors} style violations.")
        sys.exit(1)

    print("✅ Amazing, coding style is great")
    sys.exit(0)


if __name__ == '__main__':
    main()
