# Coverage gatekeepers

## Uncovered files

`uncovered_files.py` tries to discover the files that are present in the project source diectory
but do not show up in the code coverage report.

It does that by collecting all source files(i.e. *.cpp) and comparing them with the ones found in
the CTC XML report.

Files which are expected to be uncovered can be ignored via the file passed to `-e` flag.

## Check coverage

`check_coverage.py` checks if code coverage meets the required conditions:
- is over required threshold(e.g. 80%)
- it's not worse than the previous version

It needs the reports in XML form.

It assumes that the CTC report is reduced to decision coverage
(i.e. `ctcpost` is run with the `-fd` flag).
