# Keyword Checker Tool

Tool Version: 1.0

## Overview

The keyword checker tool searches all source files in a list of directories (recursively) for "forbidden" keywords.
The keywords are specified as perl regular expressions in a separate text file. Upon completion, the tool generates a file containing all matches and can optionally return a non-zero exit code in case any matches are found.

The tool considers the following file extensions as "source files": [*.hpp, *.cpp, *.c, *.h, *.ftl]. Files with other extensions are ignored.

For valid usage of any "forbidden" keyword, the line can be commented with a suppression comment to exclude this match from the search.

## Usage

### Use Case 1: Generate output file and return exit code 0

`python3 check_keywords.py -k forbidden_keywords.txt --directory tests/ --output matches.txt`

### Use Case 2 : Return non-zero exit code if any match is found

`python3 check_keywords.py -k forbidden_keywords.txt --directory tests/ --fail-on-violation`

### Specification of keywords

Keywords are specified as perl regular expressions. Special characters need to be escaped.
Empty lines or lines starting with '#' are ignored.

```
std::abort\(\)
# Used to raise exception from ara::core::Result error
ThrowAsException\(\)
```

### Suppression of matches

The suppression comment may be used in the same line or the line above the match.

```c++
psx::abort(); // keyword-check-suppress

// keyword-check-suppress
psx::abort();
```
