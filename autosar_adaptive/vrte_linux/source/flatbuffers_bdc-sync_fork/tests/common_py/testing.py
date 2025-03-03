# copyright 2023 Robert Bosch GmbH. All rights reserved.

from .miscellaneous import timestamp

from dataclasses import dataclass
from typing import BinaryIO, List, Optional
from xml.etree import ElementTree
from xml.sax.saxutils import escape as xml_escape

import enum
import sys
import time


class TestStatus(enum.Enum):
    """
    Describes reason for termination of test
    """
    COMPLETED = enum.auto()
    FAILURE = enum.auto()
    ERROR = enum.auto()
    SKIPPED = enum.auto()


@dataclass
class TestResult:
    """Class representing result of test execution

    Attributes:
        status (TestStatus): status of test execution
        message (Optional[str]): message to communicate reason for failure or skip
    """
    status: TestStatus
    message: Optional[str]


class TestScenarioABC:
    """Abstract base class for scenarios

    Attributes:
        name (str): Name of test case
    """

    def __init__(self, name: str):
        self.name: str = name

    def run(self) -> TestResult:
        raise NotImplementedError("This is an abstract base class")


class TestSuiteLogger:

    def __init__(self, suite_name: str):
        self._suite_name: str = suite_name
        self._case_elems: List[ElementTree.Element] = []

    def run_and_log_test(self, scenario: TestScenarioABC) -> None:
        """
        Call runner with scenario, and log result.

        :param scenario: Scenario to be passed to runner
        :param runner: Function that executes scenario
        """
        start = time.time()
        try:
            result = scenario.run()
        except (Exception, SystemExit) as e:
            result = TestResult(TestStatus.ERROR, repr(e))
        end = time.time()

        duration = end - start
        self._log_result(scenario.name, duration, result)

    def xml(self) -> ElementTree.Element:
        """
        Collate all test cases into a single test suite XML node compatible with JUnit.

        :return: JUnit XML Element representing testsuite
        """
        attrs = {
            "name": self._suite_name,
            "tests": len(self._case_elems),
            "failures": self._count_status(TestStatus.FAILURE),
            "disabled": 0,
            "skipped": self._count_status(TestStatus.SKIPPED),
            "errors": self._count_status(TestStatus.ERROR),
            "time": f"{self._time_total():.3f}",
            "timestamp": timestamp()
        }

        # make sure all values are strings
        for key in attrs:
            attrs[key] = str(attrs[key])

        # create test suite element
        elem = ElementTree.Element("testsuite", attrs)
        for cx in self._case_elems:
            elem.append(cx)
        return elem

    def _log_result(self, name: str, duration: float, result: TestResult) -> None:
        """
        Log the result of a single test case.

        :param name: Name of test case
        :param duration: Duration in seconds of test case execution
        :param result: Result of test execution
        """
        attrs = {
            "name": name,
            "status": "run",
            "result": result.status.name.lower(),
            "time": f"{duration:.3f}",
            "timestamp": timestamp(),
            "classname": self._suite_name
        }

        # make sure all values are strings
        for key in attrs:
            attrs[key] = str(attrs[key])

        # create new test case
        elem = ElementTree.Element("testcase", attrs)

        # add message element if result has message
        if result.message is not None:
            msg = ElementTree.Element(
                attrs["result"],
                {"message": xml_escape(result.message)}
            )
            elem.append(msg)

        # save test case
        self._case_elems.append(elem)

    def _count_status(self, status: TestStatus) -> int:
        """
        Sum the number of tests with a given status.
        """
        count = 0
        for cx in self._case_elems:
            if cx.attrib["result"] == status.name.lower():
                count += 1
        return count

    def _time_total(self) -> float:
        """
        Sum the total number of time each test case spent executing.
        """
        total = 0.0
        for cx in self._case_elems:
            total += float(cx.attrib["time"])
        return total


def write_test_suites_xml(suites: List[TestSuiteLogger], output: BinaryIO, name: str = "AllTests") -> None:
    """
    Write test XML containing suites to output, as if writing a JUnit XML file.

    :param suites: Test suites in the order they should be written to output
    :param output: Writable IO object (usually file) to which to write results
    :param name: Name of testsuites XML element
    """
    elems: ElementTree = [s.xml() for s in suites]
    total_of = lambda k : str(sum([int(e.attrib[k]) for e in elems]))
    attrs = {
        "tests": total_of("tests"),
        "failures": total_of("failures"),
        "disabled": total_of("disabled"),
        "errors": total_of("errors"),
        "time": f"{sum([float(e.attrib['time']) for e in elems]):.3f}",
        "timestamp": timestamp(),
        "name": name
    }

    # create test suites element
    elem = ElementTree.Element("testsuites", attrs)
    for e in elems:
        elem.append(e)
    tree = ElementTree.ElementTree(elem)

    # write header elements
    output.write(b"""<?xml version="1.0" encoding="UTF-8"?>\n""")
    # pretty-printing requires python3.9+
    if sys.version_info.major == 3 and sys.version_info.minor >= 9:
        ElementTree.indent(tree, space="    ", level=0)
    else:
        output.write(b"""<!-- Pretty printing XML requires Python 3.9 or later -->\n""")

    # write tree from root node
    tree.write(output)


def write_test_error_xml(message: str, output: BinaryIO, name: str = "AllTests") -> None:
    """
    Write test XML containing error message to output, as if writing a JUnit XML file.

    :param message: Error message
    :param output: Writable IO object (usually file) to which to write results
    :param name: Name of testsuites XML element
    """
    attrs = {
        "tests": 0,
        "failures": 0,
        "disabled": 0,
        "errors": 1,
        "time": "0.000",
        "timestamp": timestamp(),
        "name": name
    }
    for key in attrs:
        attrs[key] = str(attrs[key])

    # create test suites element
    elem = ElementTree.Element("testsuites", attrs)

    # add error
    err = ElementTree.Element("error", {"message": xml_escape(message)})
    elem.append(err)

    # convert into tree
    tree = ElementTree.ElementTree(elem)

    # write header elements
    output.write(b"""<?xml version="1.0" encoding="UTF-8"?>\n""")
    # pretty-printing requires python3.9+
    if sys.version_info.major == 3 and sys.version_info.minor >= 9:
        ElementTree.indent(tree, space="    ", level=0)
    else:
        output.write(b"""<!-- Pretty printing XML requires Python 3.9 or later -->\n""")

    # write tree from root node
    tree.write(output)
