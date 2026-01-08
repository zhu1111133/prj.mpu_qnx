"""
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
"""

"""Compare two quality reports to find new issues.

The quality reports must be csv files. This script compares a current report
with a previous report to identify new issues that have been introduced.

This module provides an abstract base class DiffReport that enforces implementation
of filtering and issue identification logic in subclasses. You can either directly
access the subclasses (QacReport, CocoUnittestReport, CoverityReport,
SupersetUnittestReport, CompilerWarningReport, etc.) or use the
compare_quality_reports function for automatic type detection.
"""

#  C O P Y R I G H T
# ------------------------------------------------------------------------------
#  Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# ==============================================================================

import csv
import logging
import pathlib
import re
import sys
from abc import ABC, abstractmethod
from typing import Any
from .jira_ticket_creation import create_quality_diff_problem_tickets
import fire  # type: ignore[import-untyped]
import git

logger = logging.getLogger(__name__)
logging.basicConfig(level=logging.INFO)

# Modify these severity thresholds as needed
QAC_MIN_WARNING_SEVERITY_TO_CHECK = 8 # Max is 9
COMPILER_WARNING_MIN_SEVERITY_TO_CHECK = 0 # Only 0 and 1
COVERITY_MIN_IMPACT_TO_CHECK = "Medium"  # Impact levels: Low, Medium, High

# Error codes for diff checker
DIFF_CHECKER_ERROR_CODES = {"NEW_ISSUES_FOUND": 1}
QL_DIFF_CHECKER_BUILD_FOLDER = "build/quality_diff_results"

class DiffReport(ABC):
    """Abstract base class for comparing two CSV quality reports and finding differences.

    Reads in two CSV report paths and compares them to find new issues.
    Subclasses must implement get_filtered_report() and _create_issue_identifier() methods.

    Args:
        current_report_path (path to current CSV file): string
        previous_report_path (path to previous CSV file): string
    """

    @staticmethod
    def _normalize_file_path(file_path: str) -> str:
        """Normalize file paths by removing workspace-specific prefixes and leading slashes.

        This handles paths like:
        - /__w/1/s/file.c -> file.c
        - __w/1/prj_name/file.c -> file.c
        - /file.c -> file.c

        Args:
            file_path: The original file path from the report

        Returns:
            Normalized file path relative to the repository root
        """
        if not file_path:
            return file_path

        # Strip leading slashes
        normalized_path = file_path.lstrip("/")

        # Pattern 1: __w/<number>/s/ (common pattern on Azure pipeline)
        normalized_path = re.sub(r"^__w/\d+/s/", "", normalized_path)

        # Pattern 2: __w/<number>/<any_project_name>/
        normalized_path = re.sub(r"^__w/\d+/[^/]+/", "", normalized_path)

        # Remove any remaining leading slashes
        normalized_path = normalized_path.lstrip("/")

        return normalized_path

    def __init__(self, current_report_path: str, previous_report_path: str):
        repo = git.Repo(".", search_parent_directories=True)
        if repo.working_tree_dir is None:
            raise RuntimeError("Repo.working_tree_dir is None")
        self.path_to_buildfolder = pathlib.Path(repo.working_tree_dir) / QL_DIFF_CHECKER_BUILD_FOLDER
        self.path_to_buildfolder.mkdir(parents=True, exist_ok=True)

        # Load current report
        try:
            with pathlib.Path(current_report_path).open(newline="") as csv_file:
                csv_dict_reader = csv.DictReader(csv_file)
                self.current_report: list[dict] = []
                for line in csv_dict_reader:
                    self.current_report.append(line)
                self.current_report_name: str = pathlib.Path(current_report_path).name
            print(f"📊 Loaded current report: {self.current_report_name} ({len(self.current_report)} entries)")
        except FileNotFoundError:
            print(f"❌ Error, current report not found: {current_report_path}")
            sys.exit(1)

        # Load previous report
        try:
            with pathlib.Path(previous_report_path).open(newline="") as csv_file:
                csv_dict_reader = csv.DictReader(csv_file)
                self.previous_report: list[dict] = []
                for line in csv_dict_reader:
                    self.previous_report.append(line)
                self.previous_report_name: str = pathlib.Path(previous_report_path).name
            print(f"📊 Loaded previous report: {self.previous_report_name} ({len(self.previous_report)} entries)")
        except FileNotFoundError:
            print(f"❌ Error, previous report not found: {previous_report_path}")
            sys.exit(1)

        self.new_issues: list[dict] = []
        self.affected_files: set[str] = set()

    @abstractmethod
    def get_filtered_report(self, report: list[dict]) -> list[dict[str, Any]]:
        """Filter the report based on specific criteria. Must be implemented by subclasses.

        Args:
            report: The report to filter

        Returns:
            List of relevant report entries after applying subclass-specific filtering
        """
        pass

    @abstractmethod
    def _create_issue_identifier(self, issue: dict) -> tuple:
        """Create a unique identifier for an issue. Must be implemented by subclasses.

        Args:
            issue: The issue dictionary

        Returns:
            Tuple representing the unique identifier for the issue
        """
        pass

    def compare_reports(self) -> int:
        """Compare current and previous reports to find new issues.

        Returns:
            int: exit_code
        """
        print(f"🔍 Comparing reports:")
        print(f"Current report:  {self.current_report_name} ({len(self.current_report)} entries)")
        print(f"Previous report: {self.previous_report_name} ({len(self.previous_report)} entries)")

        # Apply filtering to both reports
        filtered_current = self.get_filtered_report(self.current_report)
        filtered_previous = self.get_filtered_report(self.previous_report)

        print(f"🔍 After filtering:")
        print(f"Current report:  {len(filtered_current)} relevant entries")
        print(f"Previous report: {len(filtered_previous)} relevant entries")

        # Create sets of issues for comparison using filtered reports
        previous_issues = set()
        for issue in filtered_previous:
            issue_id = self._create_issue_identifier(issue)
            previous_issues.add(issue_id)

        # Find new issues in filtered current report
        for issue in filtered_current:
            issue_id = self._create_issue_identifier(issue)

            if issue_id not in previous_issues:
                self.new_issues.append(issue)
                # Track affected files - check multiple possible column names
                filename = (issue.get("Filename", "") or
                           issue.get("FilePath", "") or
                           issue.get("File path", "") or
                           issue.get("strippedMainEventFilePathname", "")) # specific to coverity reports
                if filename:
                    self.affected_files.add(filename)

        num_new_issues = len(self.new_issues)

        if num_new_issues > 0:
            print(f"⚠️ Found {num_new_issues} new issues in {len(self.affected_files)} files")
            self._create_gaps_file()
            self._log_affected_files()
            print(f"❌ Quality check failed: New issues detected!")
            return DIFF_CHECKER_ERROR_CODES["NEW_ISSUES_FOUND"]
        else:
            print(f"✅ Quality check passed: No new issues found")
            return 0

    def _create_gaps_file(self) -> None:
        """Create CSV file with new issues for JIRA ticket creation."""
        # Use the class name for dynamic file naming
        class_name = type(self).__name__
        gaps_file_path = self.path_to_buildfolder / f"{class_name}_gap_files.csv"

        # Handle path display safely
        try:
            relative_path = gaps_file_path.relative_to(pathlib.Path.cwd())
            print(f"📄 Creating gaps file: {relative_path}")
        except ValueError:
            print(f"📄 Creating gaps file: {gaps_file_path}")

        if self.new_issues:
            # Normalize paths in issues before writing
            normalized_issues = []
            for issue in self.new_issues:
                normalized_issue = issue.copy()

                # Normalize common path field names
                if "Filename" in normalized_issue:
                    normalized_issue["Filename"] = self._normalize_file_path(normalized_issue["Filename"])
                if "FilePath" in normalized_issue:
                    normalized_issue["FilePath"] = self._normalize_file_path(normalized_issue["FilePath"])
                if "File path" in normalized_issue:
                    normalized_issue["File path"] = self._normalize_file_path(normalized_issue["File path"])
                if "strippedMainEventFilePathname" in normalized_issue:
                    normalized_issue["strippedMainEventFilePathname"] = self._normalize_file_path(normalized_issue["strippedMainEventFilePathname"])

                normalized_issues.append(normalized_issue)

            with gaps_file_path.open("w+", newline="") as file_to_publish:
                heading_line = normalized_issues[0].keys()
                csv_writer = csv.DictWriter(file_to_publish, fieldnames=heading_line)
                csv_writer.writeheader()
                for issue in normalized_issues:
                    csv_writer.writerow(issue)

    def _log_affected_files(self) -> None:
        """Log the files that have new issues."""
        sorted_files = sorted(self.affected_files)
        total_files = len(sorted_files)

        print(f"📁 Files with new issues:")

        if total_files > 5:
            # Show only top 5 files if there are too many
            for i, filename in enumerate(sorted_files[:5], 1):
                print(f"{i:2d}. {filename}")
            print(f"... and {total_files - 5} more files (showing top 5 only)")
        else:
            # Show all files if 5 or fewer
            for i, filename in enumerate(sorted_files, 1):
                print(f"   {i:2d}. {filename}")

class QacReport(DiffReport):
    """Reads in two QAC reports and compares them to find new issues.

    Args:
        current_report_path (path to current csv file that contains the report): string
        previous_report_path (path to previous csv file that contains the report): string
        qac_min_severity: Custom minimum severity threshold (optional)
    """

    def __init__(self, current_report_path: str, previous_report_path: str, qac_min_severity: int = None):
        super().__init__(current_report_path, previous_report_path)
        self.qac_min_severity = qac_min_severity if qac_min_severity is not None else QAC_MIN_WARNING_SEVERITY_TO_CHECK
        print(f"🔧 Using QAC severity filter: Level {self.qac_min_severity}+ warnings")

    def get_filtered_report(self, report: list[dict]) -> list[dict[str, Any]]:
        """Filter the QAC report to find files with unsuppressed warnings level.

        Args:
            report: The report to filter

        Returns:
            List of relevant report entries with unsuppressed warnings level
        """
        relevant_qac_report_lines: list[dict[str, Any]] = []

        if report:
            for qac_file_entry in report:
                # Filter warnings based on minimum severity threshold
                severity_threshold_check: bool = (
                    int(qac_file_entry["Severity"]) >= self.qac_min_severity
                )
                # Remove all entries with suppressed warnings
                unsuppressed_warning: bool = int(qac_file_entry["Suppression type bitmask"]) == 0
                if severity_threshold_check and unsuppressed_warning:
                    # cast to string avoids None values for empty cells
                    relevant_qac_report_lines.append({key: str(qac_file_entry[key]) for key in qac_file_entry})

            print(
                f"🔍 QAC Filter: {len(relevant_qac_report_lines)}/{len(report)} entries with unsuppressed level {self.qac_min_severity}+ warnings"
            )
        return relevant_qac_report_lines

    def _create_issue_identifier(self, issue: dict) -> tuple:
        """Create a unique identifier for QAC issues.

        Args:
            issue: The issue dictionary

        Returns:
            Tuple representing the unique identifier for the QAC issue
        """
        # For QAC reports, use Filename, Line number, Column number, and Producer component
        file_path = self._normalize_file_path(issue.get("Filename", ""))

        return (
            file_path,
            issue.get("Line number", ""),
            issue.get("Column number", ""),
            issue.get("Producer component:Message number", "")
        )

class CompilerWarningReport(DiffReport):
    """Reads in two compiler warning reports and compares them to find new issues.

    Args:
        current_report_path (path to current csv file that contains the report): string
        previous_report_path (path to previous csv file that contains the report): string
        warning_min_severity: Custom minimum severity threshold (optional)
    """

    def __init__(self, current_report_path: str, previous_report_path: str, warning_min_severity: int = None):
        super().__init__(current_report_path, previous_report_path)
        self.warning_min_severity = warning_min_severity if warning_min_severity is not None else COMPILER_WARNING_MIN_SEVERITY_TO_CHECK
        print(f"🔧 Using Compiler Warning severity filter: Level {self.warning_min_severity}+ warnings")

    def get_filtered_report(self, report: list[dict]) -> list[dict[str, Any]]:
        """Filter the compiler warning report based on domain and severity.

        Args:
            report: The report to filter

        Returns:
            List of relevant report entries from compiler domain with appropriate severity
        """
        relevant_compiler_warning_lines: list[dict[str, Any]] = []

        if report:
            for warning_entry in report:
                # Only include warnings from compiler domain
                is_compiler_warning: bool = str(warning_entry.get("Domain", "")).lower() == "compiler"

                # Filter by severity level
                try:
                    severity_level = int(warning_entry.get("Severity", "0"))
                    meets_severity_threshold: bool = severity_level >= self.warning_min_severity
                except (ValueError, TypeError):
                    # If severity is not a valid number, include it (safer approach)
                    meets_severity_threshold = True

                if is_compiler_warning and meets_severity_threshold:
                    # Cast to string avoids None values for empty cells
                    relevant_compiler_warning_lines.append({key: str(warning_entry[key]) for key in warning_entry})

            print(
                f"🔍 Compiler Warning Filter: {len(relevant_compiler_warning_lines)}/{len(report)} compiler domain warnings (severity >= {self.warning_min_severity})"
            )
        return relevant_compiler_warning_lines

    def _create_issue_identifier(self, issue: dict) -> tuple:
        """Create a unique identifier for compiler warning issues.

        Args:
            issue: The issue dictionary

        Returns:
            Tuple representing the unique identifier for the compiler warning issue
        """
        # For compiler warnings, use File path, Row, Column, Type, and Message
        file_path = self._normalize_file_path(issue.get("File path", ""))

        return (
            file_path,
            issue.get("Row", ""),
            issue.get("Column", ""),
            issue.get("Type", ""),
            issue.get("Message", "")
        )

class CoverityReport(DiffReport):
    """Reads in two Coverity reports and compares them to find new issues.

    Args:
        current_report_path (path to current csv file that contains the report): string
        previous_report_path (path to previous csv file that contains the report): string
        coverity_min_impact: Custom minimum impact threshold (default: "Medium")
    """

    # Impact level hierarchy for Coverity filtering
    IMPACT_LEVELS = {
        "Low": 1,
        "Medium": 2,
        "High": 3
    }

    def __init__(self, current_report_path: str, previous_report_path: str, coverity_min_impact: str = None):
        super().__init__(current_report_path, previous_report_path)
        self.coverity_min_impact = coverity_min_impact if coverity_min_impact is not None else COVERITY_MIN_IMPACT_TO_CHECK
        print(f"🔧 Using Coverity impact filter: {self.coverity_min_impact}+ issues")

    def get_filtered_report(self, report: list[dict]) -> list[dict[str, Any]]:
        """Filter the Coverity report based on impact level and other criteria.

        Args:
            report: The report to filter

        Returns:
            List of relevant report entries with appropriate impact level
        """
        relevant_coverity_lines: list[dict[str, Any]] = []

        if report:
            min_impact_level = self.IMPACT_LEVELS.get(self.coverity_min_impact, 2)  # Default to Medium

            for issue_entry in report:
                # Get impact level for this issue
                issue_impact = str(issue_entry.get("impact", "")).strip()
                issue_impact_level = self.IMPACT_LEVELS.get(issue_impact, 0)

                # Filter by impact level
                meets_impact_threshold: bool = issue_impact_level >= min_impact_level

                if meets_impact_threshold:
                    relevant_coverity_lines.append({key: str(issue_entry[key]) for key in issue_entry})

            print(
                f"🔍 Coverity Filter: {len(relevant_coverity_lines)}/{len(report)} issues with {self.coverity_min_impact}+ impact level."
            )
        return relevant_coverity_lines

    def _create_issue_identifier(self, issue: dict) -> tuple:
        """Create a unique identifier for Coverity issues.

        Args:
            issue: The issue dictionary

        Returns:
            Tuple representing the unique identifier for the Coverity issue
        """
        # For Coverity reports, use strippedMainEventFilePathname, mainEventLineNumber,
        # checkerName, and cid (Coverity Issue ID) for uniqueness
        file_path = self._normalize_file_path(issue.get("strippedMainEventFilePathname", ""))

        return (
            file_path,
            issue.get("mainEventLineNumber", ""),
            issue.get("checkerName", ""),
            issue.get("category", ""),
            issue.get("cid", ""),
            issue.get("mainEventDescription", "")
        )

def compare_quality_reports(
    current_report_path: str,
    previous_report_path: str,
    qac_min_severity: int = None,
    warning_min_severity: int = None,
    coverity_min_impact: str = None,
    auto_create_tickets: bool = False,
    jira_url: str = "https://rb-tracker.bosch.com:443/tracker08",
    branch_name: str = "develop",
    jira_token: str = "",
    dry_run: bool = False
) -> None:
    """Compare two quality reports to find new issues.

    This function automatically detects the report type based on filename patterns
    and instantiates the appropriate subclass for proper filtering. Optionally,
    it can automatically create JIRA tickets when new issues are found.

    Args:
        current_report_path: Path to the current report CSV file
        previous_report_path: Path to the previous report CSV file
        qac_min_severity: Custom minimum severity threshold for QAC reports (default: 8)
        warning_min_severity: Custom minimum severity threshold for compiler warnings (default: 0)
        coverity_min_impact: Custom minimum impact threshold for Coverity reports (default: "Medium")
        auto_create_tickets: Whether to automatically create JIRA tickets for new issues
        jira_url: JIRA URL for ticket creation (default: test environment)
        branch_name: Branch name for git operations (default: develop)
        jira_token: JIRA token for authentication (default: empty)
        dry_run: Performs validation without creating tickets
    """
    # loop for preventing the Error OverflowError: Python int too large to convert to C long
    max_int = sys.maxsize
    while True:
        try:
            csv.field_size_limit(max_int)
            break
        except OverflowError:
            max_int = int(max_int / 10)

    # Auto-detect report type based on filename patterns
    current_filename = pathlib.Path(current_report_path).name.lower()
    previous_filename = pathlib.Path(previous_report_path).name.lower()

    # Determine report type based on filename patterns
    if "qacli-view" in current_filename or "qacli-view" in previous_filename:
        print("🔍 Detected report type: QAC")
        diff_report = QacReport(current_report_path, previous_report_path, qac_min_severity)
    elif "compiler_warnings" in current_filename or "compiler_warnings" in previous_filename:
        print("🔍 Detected report type: Compiler Warning")
        diff_report = CompilerWarningReport(current_report_path, previous_report_path, warning_min_severity)
    elif "json-output-merged" in current_filename or "json-output-merged" in previous_filename or "coverity" in current_filename or "coverity" in previous_filename:
        print("🔍 Detected report type: Coverity")
        diff_report = CoverityReport(current_report_path, previous_report_path, coverity_min_impact)
    else:
        print("❌ Could not detect report type from filenames. Supported types: qac, compiler_warnings, coverity")
        print("Error: Report type not supported. Please use files with supported naming patterns:")
        print("- QAC reports: must contain 'qacli-view' in filename")
        print("- Compiler warning reports: must contain 'compiler_warnings' in filename")
        print("- Coverity reports: must contain 'json-output-merged' or 'coverity' in filename")
        sys.exit(1)

    exit_code = diff_report.compare_reports()

    if exit_code != 0:
        class_name = type(diff_report).__name__
        gaps_file_path = diff_report.path_to_buildfolder / f"{class_name}_gap_files.csv"

        # Handle path display safely
        try:
            relative_path = gaps_file_path.relative_to(pathlib.Path.cwd())
            manual_command = f"{relative_path} --jira_url {jira_url} --branch_name {branch_name}"
            print(f"New quality issues found. Gaps file created at: {relative_path}")
        except ValueError:
            manual_command = f"{gaps_file_path} --jira_url {jira_url} --branch_name {branch_name}"
            print(f"New quality issues found. Gaps file created at: {gaps_file_path}")

        if auto_create_tickets:
            # Automatically create JIRA tickets if requested
            print("\n🎫 Auto-creating JIRA tickets for new quality issues...")
            try:
                # Create tickets
                result = create_quality_diff_problem_tickets(
                    str(gaps_file_path),
                    jira_url,
                    branch_name,
                    jira_token,
                    dry_run
                )

                if result:
                    print(f"✅ JIRA tickets created successfully!")
                elif dry_run:
                    print("💡 Dry run completed.")
                else:
                    print("⚠️ No tickets were created...")

            except Exception as e:
                print(f"❌ Error creating JIRA tickets: {e}")
                print("You can manually create tickets using:")
                print(f"create-problem-tickets {manual_command}")
        else:
            print("💡 To automatically create JIRA tickets, use method `compare_and_create_tickets`")
            print(f"Or manually create tickets using: create-problem-tickets {manual_command}")
    else:
        print("No new quality issues found.")

def compare_and_create_tickets(
    current_report_path: str,
    previous_report_path: str,
    qac_min_severity: int = None,
    warning_min_severity: int = None,
    coverity_min_impact: str = None,
    jira_url: str = "https://rb-tracker.bosch.com:443/tracker08",
    branch_name: str = "develop",
    jira_token: str = "",
    dry_run: bool = False
) -> None:
    """Convenience function that compares reports and automatically creates JIRA tickets.

    This is equivalent to calling compare_quality_reports with auto_create_tickets=True.

    Args:
        current_report_path: Path to the current report CSV file
        previous_report_path: Path to the previous report CSV file
        qac_min_severity: Custom minimum severity threshold for QAC reports (default: 8)
        warning_min_severity: Custom minimum severity threshold for compiler warnings (default: 0)
        coverity_min_impact: Custom minimum impact threshold for Coverity reports (default: "Medium")
        jira_url: JIRA URL for ticket creation (default: test environment)
        branch_name: Branch name for git operations (default: develop)
        jira_token: JIRA token for authentication (default: empty)
        dry_run: Performs validation without creating tickets
    """
    compare_quality_reports(
        current_report_path=current_report_path,
        previous_report_path=previous_report_path,
        qac_min_severity=qac_min_severity,
        warning_min_severity=warning_min_severity,
        coverity_min_impact=coverity_min_impact,
        auto_create_tickets=True,
        jira_url=jira_url,
        branch_name=branch_name,
        jira_token=jira_token,
        dry_run=dry_run
    )

def cli() -> None:
    """Calls the appropriate method with fire.Fire."""
    fire.Fire({
        'compare_quality_reports': compare_quality_reports,
        'compare_and_create_tickets': compare_and_create_tickets
    })

if __name__ == "__main__":
    cli()