import argparse
from pathlib import Path
import subprocess
import sys

# Violations are suppressed by mentioning this text in the same line or line before.
# Example:
#   psx::abort(); // keyword-check-suppress
#
#   // keyword-check-suppress
#   psx::abort();
#
SUPPRESSION_COMMENT = "keyword-check-suppress"

def remove_suppressed_violations(violations : list) -> list:
    """
    Remove those violations from the list, which mention either in the same line or line before 
    the violation suppression comment.
    Violations have the format: <file path>:<line number>:<matched line>
    """
    violations_without_suppression = []
    for violation in violations:
        parts = violation.split(":")
        filename = parts[0]
        line = int(parts[1])
        lineIndex = line-1 # grep line numbers start at 1, python list indices start at 0
        with open(filename, 'r') as f:
            content = f.readlines()
            if SUPPRESSION_COMMENT not in str(content[lineIndex-1:lineIndex+1]):
                violations_without_suppression.append(violation)
    return violations_without_suppression

def read_keyword_patterns(file_path : Path) -> list:
    """
    Read the keywords from the file and return them as a list.
    """
    patterns=[]
    with open(file_path, 'r') as f:
        patterns = f.read().splitlines()

    # Filter out comments
    patterns = [p for p in patterns if not p.startswith("#")]
    # Filter out empty lines and lines with only whitespace
    patterns = [p for p in patterns if not p == "" and not p.isspace()]
    return patterns

if __name__ == '__main__':
    my_parser = argparse.ArgumentParser()
    my_parser.add_argument('-k', "--keywords", action='store', type=Path, required=True, help="Path to the file containing forbidden keywords")
    my_parser.add_argument('-d', "--directory", action='store', nargs='+', type=Path, required=True, help="List of directories (absolute path) to search for keywords (recursively)")
    my_parser.add_argument('-o', "--output", action='store', type=Path, required=False, help="Store the output in a file")
    my_parser.add_argument('-f', "--fail-on-violation", action='store_true', required=False, help="Exit with code 1 if a forbidden keyword is found (default: exit code 0)")
    args = my_parser.parse_args()

    patterns = read_keyword_patterns(args.keywords)

    # Execute grep and collect violations from the output
    violations = []
    file_pattern = "--include=\"*.hpp\" --include=\"*.cpp\" --include=\"*.c\" --include=\"*.h\" --include=\"*.ftl\""
    for pattern in patterns:
        print(f"Checking source code for pattern '{pattern}'")
        for dir in args.directory:
            cmd=f"grep -n -R {file_pattern} -P '{pattern}' {dir}"
            results=subprocess.run(cmd, shell=True, capture_output=True, text=True, executable="/bin/bash")
            # grep exit codes are: 0 (match found), 1 (no match found), 2 (error)
            if results.returncode == 2:
                print("ERROR: grep command failed: " + results.stderr)
                sys.exit(1)

            if results.stdout:
                lines = filter(None, results.stdout.split("\n"))
                violations.extend(lines)

    violations = remove_suppressed_violations(violations)

    # Save violations to file
    if args.output:
        with open(args.output, "w") as f:
            f.writelines("\n".join(violations))

    for violation in violations:
        print("ERROR (keyword violation): " + violation)

    # If enabled, return non-zero exit code if violations were found
    if len(violations) > 0 and args.fail_on_violation:
        sys.exit(1)
