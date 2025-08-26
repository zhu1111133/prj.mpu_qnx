########################################################################################################################
# \file
#
# \brief  Contains some classes for coverage statistics
#
# This module uses prettytable. You can install it via :
#    pip install prettytable
#
# \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
########################################################################################################################
#!/usr/bin/python
import csv
from prettytable import PrettyTable


class CoverageC0C1:
    """
    Class to represent coverage statistics for C0 and C1.
    """

    c0 = None
    c1 = None

    def __init__(self):
        self.c0 = 0
        self.c1 = 0


class Percentage:
    """
    A class to represent a percentage.

    Attributes:
        c0 (float): The value of the first percentage.
        c1 (float): The value of the second percentage.
    """

    c0 = None
    c1 = None

    def __init__(self):
        self.c0 = 0.0
        self.c1 = 0.0


class CoveredLines:
    """
    Represents the coverage statistics for a set of lines.

    Attributes:
        covered_lines (CoverageC0C1): The coverage statistics for covered lines.
        total_lines (CoverageC0C1): The coverage statistics for total lines.
        percentage (Percentage): The coverage percentage.
    """

    covered_lines = None
    total_lines = None
    percentage = None

    def __init__(self):
        self.covered_lines = CoverageC0C1()
        self.total_lines = CoverageC0C1()
        self.percentage = Percentage()


class Statistics:
    """
    The Statistics class represents the coverage statistics for different categories.

    Attributes:
        overall (CoveredLines): The overall coverage statistics.
        rb_diag (CoveredLines): The coverage statistics for rb_diag category.
        core (CoveredLines): The coverage statistics for core category.
        overall_wo_rbdiag_core (CoveredLines): The overall coverage statistics without rb_diag and core categories.
    """

    overall = None
    rb_diag = None
    core = None
    overall_wo_rbdiag_core = None

    def __init__(self):
        """
        Initialize the CovStatistics object.

        This method initializes the different CoveredLines objects used for coverage statistics.
        """
        self.overall = CoveredLines()
        self.rb_diag = CoveredLines()
        self.overall_wo_rbdiag_core = CoveredLines()
        self.core = CoveredLines()

    def getOverallValues(self):
        """
        Returns the overall values.
        """
        return self.overall

    def get_core_percentage(self):
        """
        Returns the core percentage.
        """
        return self.core.percentage

    def get_rb_diag_percentage(self):
        """
        Returns the rb_diag percentage.
        """
        return self.rb_diag.percentage

    def calculate(self):
        """
        Calculate the coverage statistics.

        This method calculates the coverage percentages for different categories.
        """
        if self.rb_diag.total_lines.c0 > 0:
            self.rb_diag.percentage.c0 = round(
                (self.rb_diag.covered_lines.c0 / self.rb_diag.total_lines.c0)*100, 2)
            self.rb_diag.percentage.c1 = round(
                (self.rb_diag.covered_lines.c1 / self.rb_diag.total_lines.c1)*100, 2)
        else:
            print("Error: statistics.rb_diag.total_lines.c0 is zero.")
            return

        if self.core.total_lines.c0 > 0:
            self.core.percentage.c0 = round(
                (self.core.covered_lines.c0 / self.core.total_lines.c0)*100, 2)
            self.core.percentage.c1 = round(
                (self.core.covered_lines.c1 / self.core.total_lines.c1)*100, 2)
        else:
            print("Error: statistics.core.total_lines.c0 is zero.")
            return

        if self.overall.total_lines.c0 > 0:
            self.overall.percentage.c0 = round(
                (self.overall.covered_lines.c0 / self.overall.total_lines.c0)*100, 2)
            self.overall.percentage.c1 = round(
                (self.overall.covered_lines.c1 / self.overall.total_lines.c1)*100, 2)
        else:
            print("Error: statistics.overall.total_lines.c0 is zero.")
            return

        # overall without rb_diag
        # TER%-C1(Decision)
        self.overall_wo_rbdiag_core.percentage.c1 = round(((self.overall.covered_lines.c1 - self.rb_diag.covered_lines.c1 - self.core.covered_lines.c1) / (
            self.overall.total_lines.c1 - self.rb_diag.total_lines.c1 - self.core.total_lines.c1) * 100), 2)

        # Lines-C1
        self.overall_wo_rbdiag_core.covered_lines.c1 = self.overall.covered_lines.c1 - \
            self.rb_diag.covered_lines.c1 - self.core.covered_lines.c1

        # Total Lines C1
        self.overall_wo_rbdiag_core.total_lines.c1 = self.overall.total_lines.c1 - \
            self.rb_diag.total_lines.c1 - self.core.total_lines.c1

        # TER%-C0(Statement)
        self.overall_wo_rbdiag_core.percentage.c0 = round(((self.overall.covered_lines.c0 - self.rb_diag.covered_lines.c0 - self.core.covered_lines.c0) / (
            self.overall.total_lines.c0 - self.rb_diag.total_lines.c0 - self.core.total_lines.c0) * 100), 2)

        # Lines-C0
        self.overall_wo_rbdiag_core.covered_lines.c0 = self.overall.covered_lines.c0 - \
            self.rb_diag.covered_lines.c0 - self.core.covered_lines.c0

        # Total Lines C0
        self.overall_wo_rbdiag_core.total_lines.c0 = self.overall.total_lines.c0 - \
            self.rb_diag.total_lines.c0 - self.core.total_lines.c0

    def write_to_csv_file(self, fileName):
        """
        Write the coverage statistics to a CSV file.

        Parameters:
            fileName (str): The name of the CSV file.

        Returns:
            None
        """
        with open(fileName, 'w', newline='') as file:
            writer = csv.writer(file, delimiter=";")
            writer.writerow(
                [
                    "",
                    "TER%-C0(Statement)",
                    "Lines-C0",
                    "Total Lines C0",
                    "TER%-C1(Decision)",
                    "Decisions-C1",
                    "Total Decisions C1"
                ]
            )
            writer.writerow(
                [
                    "rb-diag (ASIL-B, Goal: 100%)",
                    self.rb_diag.percentage.c0,
                    self.rb_diag.covered_lines.c0,
                    self.rb_diag.total_lines.c0,
                    self.rb_diag.percentage.c1,
                    self.rb_diag.covered_lines.c1,
                    self.rb_diag.total_lines.c1
                ]
            )

            writer.writerow(
                [
                    "core (QM, Goal: 90%)",
                    self.core.percentage.c0,
                    self.core.covered_lines.c0,
                    self.core.total_lines.c0,
                    self.core.percentage.c1,
                    self.core.covered_lines.c1,
                    self.core.total_lines.c1
                ]
            )

            writer.writerow(
                [
                    "Overall w/o rb-diag, core (QM, Goal: 90%)",
                    self.overall_wo_rbdiag_core.percentage.c0,
                    self.overall_wo_rbdiag_core.covered_lines.c0,
                    self.overall_wo_rbdiag_core.total_lines.c0,
                    self.overall_wo_rbdiag_core.percentage.c1,
                    self.overall_wo_rbdiag_core.covered_lines.c1,
                    self.overall_wo_rbdiag_core.total_lines.c1
                ]
            )

            writer.writerow(
                [
                    "Overall (Mixed)",
                    self.overall.percentage.c0,
                    self.overall.covered_lines.c0,
                    self.overall.total_lines.c0,
                    self.overall.percentage.c1,
                    self.overall.covered_lines.c1,
                    self.overall.total_lines.c1
                ]
            )

    def print_to_console(self):
        """
        Print the coverage statistics to the console.
        """
        statistics_table = PrettyTable()
        statistics_table.field_names = [
            'Statistical values', 'TER%-C0(Statement)', 'Lines-C0', 'Total Lines C0', 'TER%-C1(Decision)', 'Decisions-C1', 'Total Decisions C1']
        statistics_table.add_row([
            "rb-diag (ASIL-B, Goal: 100%)",
            ('%.1f %%' % self.rb_diag.percentage.c0),
            self.rb_diag.covered_lines.c0,
            self.rb_diag.total_lines.c0,
            ('%.1f %%' % self.rb_diag.percentage.c1),
            self.rb_diag.covered_lines.c1,
            self.rb_diag.total_lines.c1
        ])

        statistics_table.add_row([
            "core (QM, Goal:  90%)",
            ('%.1f %%' % self.core.percentage.c0),
            self.core.covered_lines.c0,
            self.core.total_lines.c0,
            ('%.1f %%' % self.core.percentage.c1),
            self.core.covered_lines.c1,
            self.core.total_lines.c1
        ])

        statistics_table.add_row([
            "Overall w/o rb-diag, core (QM, Goal:  90%)",
            ('%.1f %%' % self.overall_wo_rbdiag_core.percentage.c0),
            self.overall_wo_rbdiag_core.covered_lines.c0,
            self.overall_wo_rbdiag_core.total_lines.c0,
            ('%.1f %%' % self.overall_wo_rbdiag_core.percentage.c1),
            self.overall_wo_rbdiag_core.covered_lines.c1,
            self.overall_wo_rbdiag_core.total_lines.c1
        ])
        statistics_table.add_row([
            "Overall (Mixed)",
            ('%.1f %%' % self.overall.percentage.c0),
            self.overall.covered_lines.c0,
            self.overall.total_lines.c0,
            ('%.1f %%' % self.overall.percentage.c1),
            self.overall.covered_lines.c1,
            self.overall.total_lines.c1
        ])
        statistics_table.align = "r"
        statistics_table.align["Category"] = "l"
        print(statistics_table)

