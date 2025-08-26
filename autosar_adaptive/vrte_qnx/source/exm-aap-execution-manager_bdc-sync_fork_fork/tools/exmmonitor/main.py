#!/usr/bin/python
"""
    Check quality metrics and post it as PR comments.

    Usage:

    For code coverage only,
    python3 tools/exmmonitor/main.py -dc 90 -sc 90 -d <domain>

    For code coverage and sca,
    python3 tools/exmmonitor/main.py -dc 90 -sc 90 -d <domain> --sca -b <branch> -i <buildid> -w 300

    Argument list:
        - -dc is the threshold for decision coverage
        - -sc is threshold for statement coverage
        - -d is domain
        - -sca to enable posting sca reports as PR comment or not
        - -rb reference branch to compare the coverage (optional)
        - -w waiting time for fetching sca report (in second) (optional: default=300)
        - -u is username (optional)
"""

from check_quality_metrics import check_quality_metrics


if __name__ == "__main__":
    check_quality_metrics()
