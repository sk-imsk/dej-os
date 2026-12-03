#!/usr/bin/env python3
import sys
import os
import re

# Regex to find raw numbers (digits 0-9)
DIGIT_PATTERN = re.compile(r'\b\d+\b')

# Directories to completely ignore (like bootloaders, git, build dirs)
EXCLUDED_DIRS = {'limine', '.git', 'build', 'bin'}

def check_file(filepath):
    errors = 0
    try:
        with open(filepath, 'r', encoding='utf-8') as f:
            for line_num, line in enumerate(f, 1):
                # Skip comments if you want to be merciful
                if line.strip().startswith('//') or line.strip().startswith('/*'):
                    continue

                matches = DIGIT_PATTERN.findall(line)
                if matches:
                    print(f"STYLE ERROR: {filepath}:{line_num} -> Found forbidden digits {matches}. Use the English language equivalents!")
                    errors += 1
    except Exception as e:
        print(f"Warning: Could not read {filepath}: {e}")
    return errors

def main():
    total_errors = 0
    target_dir = "src"

    if not os.path.exists(target_dir):
        print(f"❌ Error: Target directory '{target_dir}' does not exist.")
        sys.exit(1)

    # Recursively walk the src/ directory while skipping excluded folders
    for root, dirs, files in os.walk(target_dir):
        # Modify dirs in-place to prune excluded directories from os.walk
        dirs[:] = [d for d in dirs if d not in EXCLUDED_DIRS]

        for file in files:
            if file.endswith('.c'):
                full_path = os.path.join(root, file)
                total_errors += check_file(full_path)

    if total_errors > 0:
        print(f"\n❌ Patch rejected: {total_errors} violations of the banning of numerical digits.")
        sys.exit(1)
    else:
        print("✅ Amazing, coding style is great")
        sys.exit(0)

if __name__ == '__main__':
    main()
