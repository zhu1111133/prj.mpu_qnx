# Quality diff checker and JIRA ticket creation utils

This folder contains a utility package that is used for Nightly Pipeline run check to compare quality reports between builds (QAC, Compiler Warnings, Coverity,...) and then create problem tickets based on the differences found.

The original package was authored by Meike Aichele (XC-AS/EDP1) from OD, this current modified tool for MPC4 use-case (quality difference checking) is based on the author's implementation.

## What does the package do?

The functions provided in the file `check_diff_quality_files.py` compare current quality reports with previous build reports to identify new quality issues. The program creates detailed CSV reports with the differences found and can automatically create JIRA tickets for new issues.

Key capabilities:
- **QAC Report Comparison**: Compare current QAC analysis results with previous build results to identify new quality issues.
- **Compiler Warning Report Comparison**: Compare current compiler warning reports with previous build results to identify new warnings.
- **JIRA ticket creation**: Creates problem tickets for new quality issues with duplicate ticket detection capability

## Installation

The package can be installed with pip like this:

```console
python -m pip install --editable tools/jira_quality_diff_ticket_creation
```

The JIRA automation ticket creation feature require JIRA token to work, set it up with:

```console
export APIKEYJIRA=<your-jira-token>
```

## Usage with CLI

You can call:

```console
check-quality-diff compare-quality-reports --current_report_path "current_report_path" --previous_report_path "previous_report_path"
```

and

```console
create-problem-tickets "path_to_files_with_gaps" (enter the output file of quality diff check here) --jira_url "https://rb-tracker.bosch.com:443/tracker08-q or https://rb-tracker.bosch.com:443/tracker08" --branch_name "develop"
```

to create afterwards problem tickets for the findings.

Or call this command to check diff and automatically create JIRA ticket:

```console
check-quality-diff compare_and_create_tickets --current_report_path "current_report_path" --previous_report_path "previous_report_path"
```

### User-friendly PR comments

One typical use case for the tool in a PR is to act as a quality gate for identifying new quality issues.
To simplify the navigation for the reader, the tool can post PR comments with the most relevant information:

- A list of the affected files with new quality issues.
<!-- - A direct link to the detailed report. -->

In order to enable this, PR and build ID and details for the communication with the host need to be provided, see input arguments to compare_quality_reports().
If not all relevant arguments are provided, the tool runs as usual with the only difference that it does not attempt to create a comment.

## Features

### Quality Difference Checking Features

- **Severity Filtering**: Automatically filters QAC, Compiler Warning issues by severity

### JIRA Ticket Creation Features

- **JIRA Ticket Creation**: Creates problem tickets based on quality difference analysis
- **Duplicate Prevention**: Checks for existing tickets to avoid duplicates
- **URL Generation**: Provides direct links to created tickets
- **User Assignment**: Automatically assigns tickets to commit authors when possible

## Example Output

### Quality Difference Check Output

```console
🔍 Analyzing QAC reports...
📊 Found 3 new issues in current report
✅ Analysis complete - 2 files affected

New QAC issues found:
📁 src/module1.c: 1 new issue(s)
📁 src/module2.c: 2 new issue(s)

📄 Detailed results saved to: build/quality_diff_results/<quality-type>_diff_results.csv
```

### JIRA Ticket Creation Output

```console
🎫 Creating JIRA tickets for quality issues...
✅ Created ticket MPCGIV-XXXX: QAC Level 7 issue in src/module1.c
   🔗 https://rb-tracker.bosch.com:443/tracker08/browse/MPCGIV-XXXX
✅ Created ticket MPCGIV-XXXX: QAC Level 8 issue in src/module2.c  
   🔗 https://rb-tracker.bosch.com:443/tracker08/browse/MPCGIV-XXXX
```
