# Coverage gatekeepers

## Uncovered files

`uncovered_files.py` tries to discover the files that are present in the project source diectory
but do not show up in the code coverage report.

It does that by collecting all source files(i.e. *.cpp) and comparing them with the ones found in
the CTC XML report.

There's also a [config file](./uncovered_files.conf) which can be used to:
- specify the directories from where to collect the source files
- exceptions, i.e. files which are expected to be uncovered for some reason

## Check coverage

`check_coverage.py` checks if code coverage meets the required threshold.

It needs the reports in XML form.

It assumes that the CTC report is reduced to decision coverage
(i.e. `ctcpost` is run with the `-fd` flag).

There's also a [config file](./check_coverage.conf) which can be used to:
- specify the threshold for each individual file and the overall threshold for the whole report
- exceptions, i.e. files which don't meet the thresholds for some reason
