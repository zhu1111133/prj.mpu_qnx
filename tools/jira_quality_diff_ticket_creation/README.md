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

#### Dry-Run Mode

To test the ticket creation process without actually creating tickets in JIRA, use the `--dry-run` flag:

```console
create-problem-tickets "path_to_files_with_gaps" --dry-run
```

In dry-run mode, the tool will:
- Parse the quality reports
- Validate all ticket data
- Show what tickets would be created (summary, assignee, components)
- **NOT** create any actual JIRA tickets

This is useful for:
- Testing the tool configuration
- Verifying ticket assignments before creation
- Previewing the output

Or call this command to check diff and automatically create JIRA ticket:

```console
check-quality-diff compare_and_create_tickets --current_report_path "current_report_path" --previous_report_path "previous_report_path"
```

This will perform the quality check and show what tickets would be created, but won't actually create them in JIRA.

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
🔍 Detected report type: Compiler Warning
📊 Loaded current report: compiler_warnings_greenhills_new.csv (288 entries)
📊 Loaded previous report: compiler_warnings_greenhills_prev.csv (335 entries)
🔧 Using Compiler Warning severity filter: Level 0+ warnings
🔍 Comparing reports:
Current report:  compiler_warnings_greenhills_sus.csv (288 entries)
Previous report: compiler_warnings_greenhills_new.csv (335 entries)
🔍 Compiler Warning Filter: 272/288 compiler domain warnings (severity >= 0)
🔍 Compiler Warning Filter: 321/335 compiler domain warnings (severity >= 0)
🔍 After filtering:
Current report:  272 relevant entries
Previous report: 321 relevant entries
⚠️ Found 175 new issues in 27 files
📄 Creating gaps file: build/quality_diff_results/CompilerWarningReport_gap_files.csv
📁 Files with new issues:
 1. /xxxxxxxxxx
 2. /xxxx/xxxxxxxxx
 3. /xxxxxxxxxxxxxxxxxx
 4. /xxx/xxxxx
 5. /xx/xxxx
... and 22 more files (showing top 5 only)
❌ Quality check failed: New issues detected!
```

### JIRA Ticket Creation Output

```console
🎫 Creating JIRA tickets for quality issues...
✅ Created ticket MPCGIV-XXXX: QAC Level 7 issue in src/module1.c
   🔗 https://rb-tracker.bosch.com:443/tracker08/browse/MPCGIV-XXXX
✅ Created ticket MPCGIV-XXXX: QAC Level 8 issue in src/module2.c  
   🔗 https://rb-tracker.bosch.com:443/tracker08/browse/MPCGIV-XXXX
```

### Dry-Run Output

```console
🔍 DRY-RUN MODE - No tickets will be created
📋 Would create 2 ticket(s):

  1. Summary: New QAC warning(s) found in src/module1.c
     Assignee: user123 - user123_fullname
     Problem file associate last commit: https://github.boschdevcloud.com/org/project/commit/commit-sha

  2. Summary: New Compiler warning(s) found in src/module2.c
     Assignee: user456 - user456_fullname
     Problem file associate last commit: https://github.boschdevcloud.com/org/project/commit/commit-sha
```