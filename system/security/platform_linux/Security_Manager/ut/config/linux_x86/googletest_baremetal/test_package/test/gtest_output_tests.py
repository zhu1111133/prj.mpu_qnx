#!/usr/bin/env python
#
# Copyright 2006, Google Inc.
# All rights reserved.
#
# Redistribution and use in source and binary forms, with or without
# modification, are permitted provided that the following conditions are
# met:
#
#     * Redistributions of source code must retain the above copyright
# notice, this list of conditions and the following disclaimer.
#     * Redistributions in binary form must reproduce the above
# copyright notice, this list of conditions and the following disclaimer
# in the documentation and/or other materials provided with the
# distribution.
#     * Neither the name of Google Inc. nor the names of its
# contributors may be used to endorse or promote products derived from
# this software without specific prior written permission.
#
# THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
# "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
# LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
# A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
# OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
# SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
# LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
# DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
# THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
# (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
# OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

"""Unit test for the gtest_xml_output and gtest_json_output module"""
import os
import sys
import json
from unittest import skipIf, skipUnless
from xml.dom import minidom

from framework.config import Qnx
import framework.framework as GTestFramework
import framework.utils.gtest_test_utils as GTestUtils
import framework.utils.gtest_xml_test_utils as GTestXmlTestUtils
import framework.utils.gtest_json_test_utils as GTestJsonTestUtils

GTestFramework.init("gtest_output")

GTEST_FILTER_FLAG = "--gtest_filter"
GTEST_LIST_TESTS_FLAG = "--gtest_list_tests"
GTEST_OUTPUT_FLAG = "--gtest_output"
GTEST_DEFAULT_OUTPUT_XML_FILE = "test_detail.xml"
GTEST_DEFAULT_OUTPUT_JSON_FILE = "test_detail.json"
GTEST_PROGRAM_NAME = "gtest_output_tests_"
COMMAND = sys.argv[1:]

# The flag indicating stacktraces are not supported
NO_STACKTRACE_SUPPORT_FLAG = "--no_stacktrace_support"

# The environment variables for test sharding.
TOTAL_SHARDS_ENV_VAR = "GTEST_TOTAL_SHARDS"
SHARD_INDEX_ENV_VAR = "GTEST_SHARD_INDEX"

SUPPORTS_STACK_TRACES = NO_STACKTRACE_SUPPORT_FLAG not in sys.argv
if SUPPORTS_STACK_TRACES:
    STACK_TRACE_TEMPLATE = ""

EXPECTED_NON_EMPTY_XML = """<?xml version="1.0" encoding="UTF-8"?>
<testsuites tests="26" failures="5" disabled="2" errors="0" time="*" timestamp="*" name="AllTests" ad_hoc_property="42">
  <testsuite name="SuccessfulTest" tests="1" failures="0" disabled="0" skipped="0" errors="0" time="*" timestamp="*">
    <testcase name="Succeeds" status="run" result="completed" time="*" timestamp="*" classname="SuccessfulTest"/>
  </testsuite>
  <testsuite name="FailedTest" tests="1" failures="1" disabled="0" skipped="0" errors="0" time="*" timestamp="*">
    <testcase name="Fails" status="run" result="completed" time="*" timestamp="*" classname="FailedTest">
      <failure message="gtest_output_tests.cpp:*&#x0A;Expected equality of these values:&#x0A;  1&#x0A;  2" type=""><![CDATA[gtest_output_tests.cpp:*
Expected equality of these values:
  1
  2%(stack)s]]></failure>
    </testcase>
  </testsuite>
  <testsuite name="MixedResultTest" tests="3" failures="1" disabled="1" skipped="0" errors="0" time="*" timestamp="*">
    <testcase name="Succeeds" status="run" result="completed" time="*" timestamp="*" classname="MixedResultTest"/>
    <testcase name="Fails" status="run" result="completed" time="*" timestamp="*" classname="MixedResultTest">
      <failure message="gtest_output_tests.cpp:*&#x0A;Expected equality of these values:&#x0A;  1&#x0A;  2" type=""><![CDATA[gtest_output_tests.cpp:*
Expected equality of these values:
  1
  2%(stack)s]]></failure>
      <failure message="gtest_output_tests.cpp:*&#x0A;Expected equality of these values:&#x0A;  2&#x0A;  3" type=""><![CDATA[gtest_output_tests.cpp:*
Expected equality of these values:
  2
  3%(stack)s]]></failure>
    </testcase>
    <testcase name="DISABLED_test" status="notrun" result="suppressed" time="*" timestamp="*" classname="MixedResultTest"/>
  </testsuite>
  <testsuite name="XmlQuotingTest" tests="1" failures="1" disabled="0" skipped="0" errors="0" time="*" timestamp="*">
    <testcase name="OutputsCData" status="run" result="completed" time="*" timestamp="*" classname="XmlQuotingTest">
      <failure message="gtest_output_tests.cpp:*&#x0A;Failed&#x0A;XML output: &lt;?xml encoding=&quot;utf-8&quot;&gt;&lt;top&gt;&lt;![CDATA[cdata text]]&gt;&lt;/top&gt;" type=""><![CDATA[gtest_output_tests.cpp:*
Failed
XML output: <?xml encoding="utf-8"><top><![CDATA[cdata text]]>]]&gt;<![CDATA[</top>%(stack)s]]></failure>
    </testcase>
  </testsuite>
  <testsuite name="InvalidCharactersTest" tests="1" failures="1" disabled="0" skipped="0" errors="0" time="*" timestamp="*">
    <testcase name="InvalidCharactersInMessage" status="run" result="completed" time="*" timestamp="*" classname="InvalidCharactersTest">
      <failure message="gtest_output_tests.cpp:*&#x0A;Failed&#x0A;Invalid characters in brackets []" type=""><![CDATA[gtest_output_tests.cpp:*
Failed
Invalid characters in brackets []%(stack)s]]></failure>
    </testcase>
  </testsuite>
  <testsuite name="DisabledTest" tests="1" failures="0" disabled="1" skipped="0" errors="0" time="*" timestamp="*">
    <testcase name="DISABLED_test_not_run" status="notrun" result="suppressed" time="*" timestamp="*" classname="DisabledTest"/>
  </testsuite>
  <testsuite name="SkippedTest" tests="3" failures="1" disabled="0" skipped="2" errors="0" time="*" timestamp="*">
    <testcase name="Skipped" status="run" result="skipped" time="*" timestamp="*" classname="SkippedTest">
      <skipped message="gtest_output_tests.cpp:*&#x0A;"><![CDATA[gtest_output_tests.cpp:*
%(stack)s]]></skipped>
    </testcase>
    <testcase name="SkippedWithMessage" status="run" result="skipped" time="*" timestamp="*" classname="SkippedTest">
      <skipped message="gtest_output_tests.cpp:*&#x0A;It is good practice to tell why you skip a test."><![CDATA[gtest_output_tests.cpp:*
It is good practice to tell why you skip a test.%(stack)s]]></skipped>
    </testcase>
    <testcase name="SkippedAfterFailure" status="run" result="completed" time="*" timestamp="*" classname="SkippedTest">
      <failure message="gtest_output_tests.cpp:*&#x0A;Expected equality of these values:&#x0A;  1&#x0A;  2" type=""><![CDATA[gtest_output_tests.cpp:*
Expected equality of these values:
  1
  2%(stack)s]]></failure>
      <skipped message="gtest_output_tests.cpp:*&#x0A;It is good practice to tell why you skip a test."><![CDATA[gtest_output_tests.cpp:*
It is good practice to tell why you skip a test.%(stack)s]]></skipped>
    </testcase>

  </testsuite>
  <testsuite name="PropertyRecordingTest" tests="4" failures="0" disabled="0" skipped="0" errors="0" time="*" timestamp="*" SetUpTestSuite="yes" TearDownTestSuite="aye">
    <testcase name="OneProperty" status="run" result="completed" time="*" timestamp="*" classname="PropertyRecordingTest">
      <properties>
        <property name="key_1" value="1"/>
      </properties>
    </testcase>
    <testcase name="IntValuedProperty" status="run" result="completed" time="*" timestamp="*" classname="PropertyRecordingTest">
      <properties>
        <property name="key_int" value="1"/>
      </properties>
    </testcase>
    <testcase name="ThreeProperties" status="run" result="completed" time="*" timestamp="*" classname="PropertyRecordingTest">
      <properties>
        <property name="key_1" value="1"/>
        <property name="key_2" value="2"/>
        <property name="key_3" value="3"/>
      </properties>
    </testcase>
    <testcase name="TwoValuesForOneKeyUsesLastValue" status="run" result="completed" time="*" timestamp="*" classname="PropertyRecordingTest">
      <properties>
        <property name="key_1" value="2"/>
      </properties>
    </testcase>
  </testsuite>
  <testsuite name="NoFixtureTest" tests="3" failures="0" disabled="0" skipped="0" errors="0" time="*" timestamp="*">
     <testcase name="RecordProperty" status="run" result="completed" time="*" timestamp="*" classname="NoFixtureTest">
       <properties>
         <property name="key" value="1"/>
       </properties>
     </testcase>
     <testcase name="ExternalUtilityThatCallsRecordIntValuedProperty" status="run" result="completed" time="*" timestamp="*" classname="NoFixtureTest">
       <properties>
         <property name="key_for_utility_int" value="1"/>
       </properties>
     </testcase>
     <testcase name="ExternalUtilityThatCallsRecordStringValuedProperty" status="run" result="completed" time="*" timestamp="*" classname="NoFixtureTest">
       <properties>
         <property name="key_for_utility_string" value="1"/>
       </properties>
     </testcase>
  </testsuite>
  <testsuite name="Single/ValueParamTest" tests="4" failures="0" disabled="0" skipped="0" errors="0" time="*" timestamp="*">
    <testcase name="HasValueParamAttribute/0" value_param="33" status="run" result="completed" time="*" timestamp="*" classname="Single/ValueParamTest" />
    <testcase name="HasValueParamAttribute/1" value_param="42" status="run" result="completed" time="*" timestamp="*" classname="Single/ValueParamTest" />
    <testcase name="AnotherTestThatHasValueParamAttribute/0" value_param="33" status="run" result="completed" time="*" timestamp="*" classname="Single/ValueParamTest" />
    <testcase name="AnotherTestThatHasValueParamAttribute/1" value_param="42" status="run" result="completed" time="*" timestamp="*" classname="Single/ValueParamTest" />
  </testsuite>
  <testsuite name="TypedTest/0" tests="1" failures="0" disabled="0" skipped="0" errors="0" time="*" timestamp="*">
    <testcase name="HasTypeParamAttribute" type_param="*" status="run" result="completed" time="*" timestamp="*" classname="TypedTest/0" />
  </testsuite>
  <testsuite name="TypedTest/1" tests="1" failures="0" disabled="0" skipped="0" errors="0" time="*" timestamp="*">
    <testcase name="HasTypeParamAttribute" type_param="*" status="run" result="completed" time="*" timestamp="*" classname="TypedTest/1" />
  </testsuite>
  <testsuite name="Single/TypeParameterizedTestSuite/0" tests="1" failures="0" disabled="0" skipped="0" errors="0" time="*" timestamp="*">
    <testcase name="HasTypeParamAttribute" type_param="*" status="run" result="completed" time="*" timestamp="*" classname="Single/TypeParameterizedTestSuite/0" />
  </testsuite>
  <testsuite name="Single/TypeParameterizedTestSuite/1" tests="1" failures="0" disabled="0" skipped="0" errors="0" time="*" timestamp="*">
    <testcase name="HasTypeParamAttribute" type_param="*" status="run" result="completed" time="*" timestamp="*" classname="Single/TypeParameterizedTestSuite/1" />
  </testsuite>
</testsuites>""" % {
    "stack": STACK_TRACE_TEMPLATE
}

EXPECTED_FILTERED_TEST_XML = """<?xml version="1.0" encoding="UTF-8"?>
<testsuites tests="1" failures="0" disabled="0" errors="0" time="*"
            timestamp="*" name="AllTests" ad_hoc_property="42">
  <testsuite name="SuccessfulTest" tests="1" failures="0" disabled="0" skipped="0"
             errors="0" time="*" timestamp="*">
    <testcase name="Succeeds" status="run" result="completed" time="*" timestamp="*" classname="SuccessfulTest"/>
  </testsuite>
</testsuites>"""

EXPECTED_SHARDED_TEST_XML = """<?xml version="1.0" encoding="UTF-8"?>
<testsuites tests="3" failures="0" disabled="0" errors="0" time="*" timestamp="*" name="AllTests" ad_hoc_property="42">
  <testsuite name="SuccessfulTest" tests="1" failures="0" disabled="0" skipped="0" errors="0" time="*" timestamp="*">
    <testcase name="Succeeds" status="run" result="completed" time="*" timestamp="*" classname="SuccessfulTest"/>
  </testsuite>
  <testsuite name="PropertyRecordingTest" tests="1" failures="0" disabled="0" skipped="0" errors="0" time="*" timestamp="*" SetUpTestSuite="yes" TearDownTestSuite="aye">
    <testcase name="IntValuedProperty" status="run" result="completed" time="*" timestamp="*" classname="PropertyRecordingTest">
      <properties>
        <property name="key_int" value="1"/>
      </properties>
    </testcase>
  </testsuite>
  <testsuite name="Single/ValueParamTest" tests="1" failures="0" disabled="0" skipped="0" errors="0" time="*" timestamp="*">
    <testcase name="HasValueParamAttribute/0" value_param="33" status="run" result="completed" time="*" timestamp="*" classname="Single/ValueParamTest" />
  </testsuite>
</testsuites>"""


@skipUnless(
    GTestFramework.get_config().is_options_tests_supported(),
    "Platform doesn't support options tests",
)
class GTestXMLOutputUnitTest(GTestXmlTestUtils.GTestXMLTestCase):
    """
    Unit test for Google Test's XML output functionality.
    """

    """
  /** @brief
  *
  * \Author HOL7HC
  * \Status done
  * \Req __________pass
  * \Req SysRS_1236
  * \Reviewer OD81HC
  * \Origin Bosch
  * \hideinitializer

  | Testobject  | testNonEmptyXmlOutputP      |
  | :---------- | :-------------------------- |
  | Author      | HOL7HC                      |
  | Last Change | 07.12.2021                  |
  | Review      | OD81HC, 13.12.2021          |

  *   Test for the API function "myTestExecutable.exe --gtest_output=xml:path_to_output_file":
  * - <b>Test-Preconditions:</b>
  * 	- The source file 'gtest_output_tests.cpp' must be compiled.
  *   - '_TestXmlOutput()'function must be predefined.
  *   - '_TestXmlOutput()'function will confirm that the XML document generated by running the executable matches the expected filter for the xml.
  * - <b>Test-Goal:</b>
  * 	- Verify that the --gtest_output flag is working properly: Verifies XML output for a Google Test binary with non-empty output. Runs a test program that generates a non-empty XML output, and tests that the XML output is expected.
  * - <b>Test-Steps:</b>
  * 	- EXPECTED_NON_EMPTY_XML is the expected report from the source file with 26 tests, 5 tests fail, 2 tests disable, 2 tests skip and 17 tests pass.
  *   - Call '_TestXmlOutput' function with the executable file as input and the expected result. If the output is as expected, return the pass, otherwise fail
  * - <b>Expected Result:</b>
  * 	- OK.
  *   - Manual check: make sure the testNonEmptyXmlOutputP is runnable. 
  *  \latexonly \newpage \endlatexonly
  */
  """

    def testNonEmptyXmlOutputP(self):
        self._TestXmlOutput(GTEST_PROGRAM_NAME, EXPECTED_NON_EMPTY_XML, 1)

    """
  /** @brief
  *
  * \Author HOL7HC
  * \Status done
  * \Req __________pass
  * \Req SysRS_1236
  * \Reviewer OD81HC
  * \Origin Bosch
  * \hideinitializer

  | Testobject  | testFilteredTestXmlOutputP |
  | :---------- | :------------------------- |
  | Author      | HOL7HC                     |
  | Last Change | 07.12.2021                 |
  | Review      | OD81HC, 13.12.2021         |

  *   Test for the API function "myTestExecutable.exe --gtest_output=xml:path_to_output_file":
  * - <b>Test-Preconditions:</b>
  * 	- The source file 'gtest_output_tests.cpp' must be compiled.
  *   - '_TestXmlOutput()'function must be predefined.
  *   - '_TestXmlOutput()'function will confirm that the XML document generated by running the executable matches the expected filter for the xml.
  * - <b>Test-Goal:</b>
  * 	- Verify that the --gtest_output flag is working properly: Verifies XML output when a filter is applied. Runs a test program that executes only some tests and verifies that non-selected tests do not show up in the XML output.
  * - <b>Test-Steps:</b>
  * 	- Call '_TestXmlOutput()' function with option --gtest_filter
  * - <b>Expected Result:</b>
  * 	- OK.
  *   - Manual check: make sure the testFilteredTestXmlOutputP is runnable.
  *  \latexonly \newpage \endlatexonly
  */
  """

    def testFilteredTestXmlOutputP(self):
        self._TestXmlOutput(
            GTEST_PROGRAM_NAME,
            EXPECTED_FILTERED_TEST_XML,
            0,
            extra_args=["%s=SuccessfulTest.*" % GTEST_FILTER_FLAG],
        )

    """
  /** @brief
  *
  * \Author HOL7HC
  * \Status done
  * \Req __________pass
  * \Req SysRS_1236
  * \Reviewer OD81HC
  * \Origin Bosch
  * \hideinitializer
  
  | Testobject  | testDefaultOutputXmlFileP  |
  | :---------- | :------------------------- |
  | Author      | HOL7HC                     |
  | Last Change | 07.12.2021                 |
  | Review      | OD81HC, 13.12.2021         |
  
  *   Test for the API function "myTestExecutable.exe --gtest_output=xml:path_to_output_file":
  * - <b>Test-Preconditions:</b>
  * 	- The source file 'gtest_output_tests.cpp' must be compiled.
  * - <b>Test-Goal:</b>
  * 	- Verify that the --gtest_output flag is working properly: Confirms that Google Test produces an XML output file with the expected default name if no name is explicitly specified.
  * - <b>Test-Steps:</b>
  *   - Default output declaration is 'test_detail.xml'
  * 	- Get the path and run the executable of gtest_output_tests with Subprocess: gtest_output.exe --gtest_output=xml
  *   - Confirm the output filename is the same as expected.
  * - <b>Expected Result:</b>
  * 	- OK.
  *   - Manual check: make sure the testDefaultOutputXmlFileP is runnable.
  *  \latexonly \newpage \endlatexonly
  */
  """

    def testDefaultOutputXmlFileP(self):
        local_output_file = os.path.join(
            GTestUtils.GetTempDir(), GTEST_DEFAULT_OUTPUT_XML_FILE
        )
        remote_output_file = GTEST_DEFAULT_OUTPUT_XML_FILE
        args = ["%s=xml" % GTEST_OUTPUT_FLAG]
        executor = GTestFramework.create_executor()
        (exit_code, _) = executor.execute(args, {})
        self.assertEqual(1, exit_code)
        self.assertEqual(True, executor.download(remote_output_file, local_output_file))

    """
  /** @brief
  *
  * \Author HOL7HC
  * \Status done
  * \Req __________pass
  * \Req SysRS_1236
  * \Reviewer
  * \Origin Bosch
  * \hideinitializer
  
  | Testobject  | testSuppressedXmlOutputP |
  | :---------- | :----------------------- |
  | Author      | HOL7HC                   |
  | Last Change | 07.12.2021               |
  | Review      | OD81HC, 13.12.2021       |
  
  *   Test for the API function "myTestExecutable.exe --gtest_output=xml:path_to_output_file":
  * - <b>Test-Preconditions:</b>
  * 	- The source file 'gtest_output_tests.cpp' must be compiled.
  * - <b>Test-Goal:</b>
  * 	- Verify that the --gtest_output flag is working properly: Tests that no XML file is generated if the default XML listener is shut down before RUN_ALL_TESTS is invoked.
  * - <b>Test-Steps:</b>
  * 	- Run the executable file with option --gtest_output=xml:path --shut_down_xml by Subprocess.
  *   - Confirm no XML file is generated.
  * - <b>Expected Result:</b>
  * 	- OK.
  *   - Manual check: make sure the testSuppressedXmlOutputP is runnable.
  *  \latexonly \newpage \endlatexonly
  */
  """

    def testSuppressedXmlOutputP(self):
        local_xml_path = os.path.join(
            GTestUtils.GetTempDir(), GTEST_PROGRAM_NAME + "out.xml"
        )
        remote_xml_path = GTEST_PROGRAM_NAME + "out.xml"
        args = ["%s=xml:%s" % (GTEST_OUTPUT_FLAG, remote_xml_path), "--shut_down_xml"]
        executor = GTestFramework.create_executor()
        (exit_code, _) = executor.execute(args, {})
        self.assertEqual(
            1,
            exit_code,
            "'%s' exited with code %s, which doesn't match "
            "the expected exit code %s."
            % (GTestFramework.get_config().test_executable_path, exit_code, 1),
        )
        self.assertFalse(executor.download(remote_xml_path, local_xml_path))

    """
  /** @brief
  *
  * \Author HOL7HC
  * \Status done
  * \Req __________pass
  * \Req SysRS_1236
  * \Reviewer OD81HC
  * \Origin Bosch
  * \hideinitializer
  
  | Testobject  | testShardedTestXmlOutputP |
  | :---------- | :------------------------ |
  | Author      | HOL7HC                    |
  | Last Change | 07.12.2021                |
  | Review      | OD81HC, 13.12.2021        |

  *   Test for the API function "myTestExecutable.exe --gtest_output=xml:path_to_output_file":
  * - <b>Test-Preconditions:</b>
  * 	- The source file 'gtest_output_tests.cpp' must be compiled.
  *   - '_TestXmlOutput()'function must be predefined.
  *   - '_TestXmlOutput()' function will confirm that the XML document generated by running the executable matches the expected sharded for the XML.
  * - <b>Test-Goal:</b>
  * 	- Verify that the --gtest_output flag is working properly: Verifies XML output when run using multiple shards. Runs a test program that executes only one shard and verifies that tests from other shards do not show up in the XML output.
  * - <b>Test-Steps:</b>
  *   - Call '_TestXmlOutput()' function with option --gtest_filter.
  * - <b>Expected Result:</b>
  * 	- OK.
  *   - Manual check: make sure the testShardedTestXmlOutputP is runnable.
  *  \latexonly \newpage \endlatexonly
  */
  """

    @skipIf(
        type(GTestFramework.get_config().machine) is Qnx,
        "QNX target is not supported for this test",
    )
    def testShardedTestXmlOutputP(self):
        self._TestXmlOutput(
            GTEST_PROGRAM_NAME,
            EXPECTED_SHARDED_TEST_XML,
            0,
            extra_env={SHARD_INDEX_ENV_VAR: "0", TOTAL_SHARDS_ENV_VAR: "10"},
        )

    def _GetXmlOutput(self, gtest_prog_name, extra_args, extra_env, expected_exit_code):
        """
        Returns the xml output generated by running the program gtest_prog_name.
        Furthermore, the program's exit code must be expected_exit_code.
        """
        local_xml_path = os.path.join(
            GTestUtils.GetTempDir(), gtest_prog_name + "out.xml"
        )
        remote_xml_path = gtest_prog_name + "out.xml"

        args = ["%s=xml:%s" % (GTEST_OUTPUT_FLAG, remote_xml_path)] + extra_args

        executor = GTestFramework.create_executor()
        (exit_code, _) = executor.execute(args, extra_env)
        self.assertEqual(
            expected_exit_code,
            exit_code,
            "'%s' exited with code %s, which doesn't match "
            "the expected exit code %s."
            % (gtest_prog_name, exit_code, expected_exit_code),
        )
        self.assertEqual(
            True,
            executor.download(remote_xml_path, local_xml_path),
            "Can not get file %s" % remote_xml_path,
        )
        actual = minidom.parse(local_xml_path)
        return actual

    def _TestXmlOutput(
        self,
        gtest_prog_name,
        expected_xml,
        expected_exit_code,
        extra_args=None,
        extra_env=None,
    ):
        """
        Asserts that the XML document generated by running the program
        gtest_prog_name matches expected_xml, a string containing another
        XML document.  Furthermore, the program's exit code must be
        expected_exit_code.
        """
        actual = self._GetXmlOutput(
            gtest_prog_name, extra_args or [], extra_env or {}, expected_exit_code
        )
        expected = minidom.parseString(expected_xml)
        self.NormalizeXml(actual.documentElement)
        self.AssertEquivalentNodes(expected.documentElement, actual.documentElement)
        expected.unlink()
        actual.unlink()


EXPECTED_NON_EMPTY_JSON = {
    "tests": 26,
    "failures": 5,
    "disabled": 2,
    "errors": 0,
    "timestamp": "*",
    "time": "*",
    "ad_hoc_property": "42",
    "name": "AllTests",
    "testsuites": [
        {
            "name": "SuccessfulTest",
            "tests": 1,
            "failures": 0,
            "disabled": 0,
            "errors": 0,
            "time": "*",
            "timestamp": "*",
            "testsuite": [
                {
                    "name": "Succeeds",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "SuccessfulTest",
                }
            ],
        },
        {
            "name": "FailedTest",
            "tests": 1,
            "failures": 1,
            "disabled": 0,
            "errors": 0,
            "time": "*",
            "timestamp": "*",
            "testsuite": [
                {
                    "name": "Fails",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "FailedTest",
                    "failures": [
                        {
                            "failure": "gtest_output_tests.cpp:*\n"
                            "Expected equality of these values:\n"
                            "  1\n  2" + STACK_TRACE_TEMPLATE,
                            "type": "",
                        }
                    ],
                }
            ],
        },
        {
            "name": "DisabledTest",
            "tests": 1,
            "failures": 0,
            "disabled": 1,
            "errors": 0,
            "time": "*",
            "timestamp": "*",
            "testsuite": [
                {
                    "name": "DISABLED_test_not_run",
                    "status": "NOTRUN",
                    "result": "SUPPRESSED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "DisabledTest",
                }
            ],
        },
        {
            "name": "SkippedTest",
            "tests": 3,
            "failures": 1,
            "disabled": 0,
            "errors": 0,
            "time": "*",
            "timestamp": "*",
            "testsuite": [
                {
                    "name": "Skipped",
                    "status": "RUN",
                    "result": "SKIPPED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "SkippedTest",
                },
                {
                    "name": "SkippedWithMessage",
                    "status": "RUN",
                    "result": "SKIPPED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "SkippedTest",
                },
                {
                    "name": "SkippedAfterFailure",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "SkippedTest",
                    "failures": [
                        {
                            "failure": "gtest_output_tests.cpp:*\n"
                            "Expected equality of these values:\n"
                            "  1\n  2" + STACK_TRACE_TEMPLATE,
                            "type": "",
                        }
                    ],
                },
            ],
        },
        {
            "name": "MixedResultTest",
            "tests": 3,
            "failures": 1,
            "disabled": 1,
            "errors": 0,
            "time": "*",
            "timestamp": "*",
            "testsuite": [
                {
                    "name": "Succeeds",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "MixedResultTest",
                },
                {
                    "name": "Fails",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "MixedResultTest",
                    "failures": [
                        {
                            "failure": "gtest_output_tests.cpp:*\n"
                            "Expected equality of these values:\n"
                            "  1\n  2" + STACK_TRACE_TEMPLATE,
                            "type": "",
                        },
                        {
                            "failure": "gtest_output_tests.cpp:*\n"
                            "Expected equality of these values:\n"
                            "  2\n  3" + STACK_TRACE_TEMPLATE,
                            "type": "",
                        },
                    ],
                },
                {
                    "name": "DISABLED_test",
                    "status": "NOTRUN",
                    "result": "SUPPRESSED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "MixedResultTest",
                },
            ],
        },
        {
            "name": "XmlQuotingTest",
            "tests": 1,
            "failures": 1,
            "disabled": 0,
            "errors": 0,
            "time": "*",
            "timestamp": "*",
            "testsuite": [
                {
                    "name": "OutputsCData",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "XmlQuotingTest",
                    "failures": [
                        {
                            "failure": "gtest_output_tests.cpp:*\n"
                            'Failed\nXML output: <?xml encoding="utf-8">'
                            "<top><![CDATA[cdata text]]></top>" + STACK_TRACE_TEMPLATE,
                            "type": "",
                        }
                    ],
                }
            ],
        },
        {
            "name": "InvalidCharactersTest",
            "tests": 1,
            "failures": 1,
            "disabled": 0,
            "errors": 0,
            "time": "*",
            "timestamp": "*",
            "testsuite": [
                {
                    "name": "InvalidCharactersInMessage",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "InvalidCharactersTest",
                    "failures": [
                        {
                            "failure": "gtest_output_tests.cpp:*\n"
                            "Failed\nInvalid characters in brackets"
                            " [\x01\x02]" + STACK_TRACE_TEMPLATE,
                            "type": "",
                        }
                    ],
                }
            ],
        },
        {
            "name": "PropertyRecordingTest",
            "tests": 4,
            "failures": 0,
            "disabled": 0,
            "errors": 0,
            "time": "*",
            "timestamp": "*",
            "SetUpTestSuite": "yes",
            "TearDownTestSuite": "aye",
            "testsuite": [
                {
                    "name": "OneProperty",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "PropertyRecordingTest",
                    "key_1": "1",
                },
                {
                    "name": "IntValuedProperty",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "PropertyRecordingTest",
                    "key_int": "1",
                },
                {
                    "name": "ThreeProperties",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "PropertyRecordingTest",
                    "key_1": "1",
                    "key_2": "2",
                    "key_3": "3",
                },
                {
                    "name": "TwoValuesForOneKeyUsesLastValue",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "PropertyRecordingTest",
                    "key_1": "2",
                },
            ],
        },
        {
            "name": "NoFixtureTest",
            "tests": 3,
            "failures": 0,
            "disabled": 0,
            "errors": 0,
            "time": "*",
            "timestamp": "*",
            "testsuite": [
                {
                    "name": "RecordProperty",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "NoFixtureTest",
                    "key": "1",
                },
                {
                    "name": "ExternalUtilityThatCallsRecordIntValuedProperty",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "NoFixtureTest",
                    "key_for_utility_int": "1",
                },
                {
                    "name": "ExternalUtilityThatCallsRecordStringValuedProperty",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "NoFixtureTest",
                    "key_for_utility_string": "1",
                },
            ],
        },
        {
            "name": "TypedTest/0",
            "tests": 1,
            "failures": 0,
            "disabled": 0,
            "errors": 0,
            "time": "*",
            "timestamp": "*",
            "testsuite": [
                {
                    "name": "HasTypeParamAttribute",
                    "type_param": "*",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "TypedTest/0",
                }
            ],
        },
        {
            "name": "TypedTest/1",
            "tests": 1,
            "failures": 0,
            "disabled": 0,
            "errors": 0,
            "time": "*",
            "timestamp": "*",
            "testsuite": [
                {
                    "name": "HasTypeParamAttribute",
                    "type_param": "*",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "TypedTest/1",
                }
            ],
        },
        {
            "name": "Single/TypeParameterizedTestSuite/0",
            "tests": 1,
            "failures": 0,
            "disabled": 0,
            "errors": 0,
            "time": "*",
            "timestamp": "*",
            "testsuite": [
                {
                    "name": "HasTypeParamAttribute",
                    "type_param": "*",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "Single/TypeParameterizedTestSuite/0",
                }
            ],
        },
        {
            "name": "Single/TypeParameterizedTestSuite/1",
            "tests": 1,
            "failures": 0,
            "disabled": 0,
            "errors": 0,
            "time": "*",
            "timestamp": "*",
            "testsuite": [
                {
                    "name": "HasTypeParamAttribute",
                    "type_param": "*",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "Single/TypeParameterizedTestSuite/1",
                }
            ],
        },
        {
            "name": "Single/ValueParamTest",
            "tests": 4,
            "failures": 0,
            "disabled": 0,
            "errors": 0,
            "time": "*",
            "timestamp": "*",
            "testsuite": [
                {
                    "name": "HasValueParamAttribute/0",
                    "value_param": "33",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "Single/ValueParamTest",
                },
                {
                    "name": "HasValueParamAttribute/1",
                    "value_param": "42",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "Single/ValueParamTest",
                },
                {
                    "name": "AnotherTestThatHasValueParamAttribute/0",
                    "value_param": "33",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "Single/ValueParamTest",
                },
                {
                    "name": "AnotherTestThatHasValueParamAttribute/1",
                    "value_param": "42",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "Single/ValueParamTest",
                },
            ],
        },
    ],
}

EXPECTED_FILTERED = {
    "tests": 1,
    "failures": 0,
    "disabled": 0,
    "errors": 0,
    "time": "*",
    "timestamp": "*",
    "name": "AllTests",
    "ad_hoc_property": "42",
    "testsuites": [
        {
            "name": "SuccessfulTest",
            "tests": 1,
            "failures": 0,
            "disabled": 0,
            "errors": 0,
            "time": "*",
            "timestamp": "*",
            "testsuite": [
                {
                    "name": "Succeeds",
                    "status": "RUN",
                    "result": "COMPLETED",
                    "time": "*",
                    "timestamp": "*",
                    "classname": "SuccessfulTest",
                }
            ],
        }
    ],
}


@skipUnless(
    GTestFramework.get_config().is_options_tests_supported(),
    "Platform doesn't support options tests",
)
class GTestJsonOutputUnitTest(GTestUtils.TestCase):
    """Unit test for Google Test's JSON output functionality."""

    """
  /** @brief
  *
  * \Author HOL7HC
  * \Status done
  * \Req __________pass
  * \Req SysRS_1236
  * \Reviewer OD81HC
  * \Origin Bosch
  * \hideinitializer

  | Testobject  | testNonEmptyJsonOutputP     |
  | :---------- | :-------------------------- |
  | Author      | HOL7HC                      |
  | Last Change | 07.12.2021                  |
  | Review      | OD81HC, 13.12.2021          |

  *   Test for the API function "myTestExecutable.exe --gtest_output=json:path_to_output_file":
  * - <b>Test-Preconditions:</b>
  * 	- The source file 'gtest_output_tests.cpp' must be compiled.
  *   - '_TestJsonOutput()'function must be predefined.
  *   - '_TestJsonOutput()'function will confirm that the JSON document generated by running the executable matches the expected filter for the json.
  * - <b>Test-Goal:</b>
  * 	- Verify that the --gtest_output flag is working properly: Verifies JSON output for a Google Test binary with non-empty output. Runs a test program that generates a non-empty JSON output, and tests that the JSON output is expected.
  * - <b>Test-Steps:</b>
  * 	- EXPECTED_NON_EMPTY_JSON is the expected report from the source file with 26 tests, 5 tests fail, 2 tests disable, 2 tests skip and 17 tests pass.
  *   - Call '_TestJsonOutput' function with the executable file as input and the expected result. If the output is as expected, return the pass, otherwise fail
  * - <b>Expected Result:</b>
  * 	- OK.
  *   - Manual check: make sure the testNonEmptyJsonOutputP is runnable. 
  *  \latexonly \newpage \endlatexonly
  */
  """

    def testNonEmptyJsonOutputP(self):
        self._TestJsonOutput(GTEST_PROGRAM_NAME, EXPECTED_NON_EMPTY_JSON, 1)

    """
  /** @brief
  *
  * \Author HOL7HC
  * \Status done
  * \Req __________pass
  * \Req SysRS_1236
  * \Reviewer OD81HC
  * \Origin Bosch
  * \hideinitializer

  | Testobject  | testFilteredTestJsonOutputP  |
  | :---------- | :--------------------------- |
  | Author      | HOL7HC                       |
  | Last Change | 07.12.2021                   |
  | Review      | OD81HC, 13.12.2021           |

  *   Test for the API function "myTestExecutable.exe --gtest_output=json:path_to_output_file":
  * - <b>Test-Preconditions:</b>
  * 	- The source file 'gtest_output_tests.cpp' must be compiled.
  *   - '_TestJsonOutput()'function must be predefined.
  *   - '_TestJsonOutput()'function will confirm that the JSON document generated by running the executable matches the expected filter for the json.
  * - <b>Test-Goal:</b>
  * 	- Verify that the --gtest_output flag is working properly: Verifies JSON output when a filter is applied. Runs a test program that executes only some tests and verifies that non-selected tests do not show up in the JSON output.
  * - <b>Test-Steps:</b>
  * 	- Call '_TestJsonOutput()' function with option --gtest_filter.
  * - <b>Expected Result:</b>
  * 	- OK.
  *   - Manual check: make sure the testFilteredTestJsonOutputP is runnable.
  *  \latexonly \newpage \endlatexonly
  */
  """

    def testFilteredTestJsonOutputP(self):
        self._TestJsonOutput(
            GTEST_PROGRAM_NAME,
            EXPECTED_FILTERED,
            0,
            extra_args=["%s=SuccessfulTest.*" % GTEST_FILTER_FLAG],
        )

    """
  /** @brief
  *
  * \Author HOL7HC
  * \Status done
  * \Req __________pass
  * \Req SysRS_1236
  * \Reviewer OD81HC
  * \Origin Bosch
  * \hideinitializer
  
  | Testobject  | testDefaultOutputJsonFileP  |
  | :---------- | :-------------------------- |
  | Author      | HOL7HC                      |
  | Last Change | 07.12.2021                  |
  | Review      | OD81HC, 13.12.2021          |
  
  *   Test for the API function "myTestExecutable.exe --gtest_output=json:path_to_output_file":
  * - <b>Test-Preconditions:</b>
  * 	- The source file 'gtest_output_tests.cpp' must be compiled.
  * - <b>Test-Goal:</b>
  * 	- Verify that the --gtest_output flag is working properly: Verifies the default output file name. Confirms that Google Test produces an JSON output file with the expected default name if no name is explicitly specified.
  * - <b>Test-Steps:</b>
  * 	- Default output declaration is 'test_detail.json'.
  * 	- Get the path and run the executable of gtest_output_tests with Subprocess: gtest_output.exe --gtest_output=json.
  *   - Confirm the output filename is the same as expected.
  * - <b>Expected Result:</b>
  * 	- OK.
  *   - Manual check: make sure the testDefaultOutputJsonFileP is runnable. 
  *  \latexonly \newpage \endlatexonly
  */
  """

    def testDefaultOutputJsonFileP(self):
        local_output_file = os.path.join(
            GTestUtils.GetTempDir(), GTEST_DEFAULT_OUTPUT_JSON_FILE
        )
        remote_output_file = GTEST_DEFAULT_OUTPUT_JSON_FILE

        executor = GTestFramework.create_executor()
        (exit_code, _) = executor.execute(["%s=json" % GTEST_OUTPUT_FLAG], {})
        self.assertEqual(1, exit_code)
        self.assertEqual(True, executor.download(remote_output_file, local_output_file))

    """
  /** @brief
  *
  * \Author HOL7HC
  * \Status done
  * \Req __________pass
  * \Req SysRS_1236
  * \Reviewer
  * \Origin Bosch
  * \hideinitializer
  
  | Testobject  | testSuppressedJsonOutputP  |
  | :---------- | :------------------------- |
  | Author      | HOL7HC                     |
  | Last Change | 07.12.2021                 |
  | Review      | OD81HC, 13.12.2021         |
  
  *   Test for the API function "myTestExecutable.exe --gtest_output=json:path_to_output_file":
  * - <b>Test-Preconditions:</b>
  * 	- The source file 'gtest_output_tests.cpp' must be compiled.
  * - <b>Test-Goal:</b>
  * 	- Verify that the --gtest_output flag is working properly: Verifies that no JSON output is generated. Tests that no JSON file is generated if the default JSON listener is shut down before RUN_ALL_TESTS is invoked.
  * - <b>Test-Steps:</b>
  * 	- Run the executable file with option --gtest_output=json:path --shut_down_xml by Subprocess.
  *   - Confirm no JSON file is generated.
  * - <b>Expected Result:</b>
  * 	- OK.
  *   - Manual check: make sure the testSuppressedJsonOutputP is runnable.
  *  \latexonly \newpage \endlatexonly
  */
  """

    def testSuppressedJsonOutputP(self):
        local_json_file = os.path.join(
            GTestUtils.GetTempDir(), GTEST_PROGRAM_NAME + "out.json"
        )
        remote_json_file = GTEST_PROGRAM_NAME + "out.json"

        args = ["%s=json:%s" % (GTEST_OUTPUT_FLAG, remote_json_file), "--shut_down_xml"]

        executor = GTestFramework.create_executor()
        (exit_code, _) = executor.execute(args, {})
        self.assertEqual(1, exit_code)
        self.assertEqual(False, executor.download(remote_json_file, local_json_file))

    def _GetJsonOutput(self, gtest_prog_name, extra_args, expected_exit_code):
        """Returns the JSON output generated by running the program gtest_prog_name.

        Furthermore, the program's exit code must be expected_exit_code.

        Args:
          gtest_prog_name: Google Test binary name.
          extra_args: extra arguments to binary invocation.
          expected_exit_code: program's exit code.
        """
        local_json_path = os.path.join(
            GTestUtils.GetTempDir(), gtest_prog_name + "out.json"
        )
        remote_json_path = gtest_prog_name + "out.json"

        args = ["%s=json:%s" % (GTEST_OUTPUT_FLAG, remote_json_path)] + extra_args
        executor = GTestFramework.create_executor()
        (exit_code, _) = executor.execute(args, {})
        self.assertEqual(
            expected_exit_code,
            exit_code,
            "'%s' exited with code %s, which doesn't match "
            "the expected exit code %s."
            % (gtest_prog_name, exit_code, expected_exit_code),
        )
        self.assertEqual(True, executor.download(remote_json_path, local_json_path))

        with open(local_json_path) as f:
            actual = json.load(f)
        return actual

    def _TestJsonOutput(
        self, gtest_prog_name, expected, expected_exit_code, extra_args=None
    ):
        """Checks the JSON output generated by the Google Test binary.

        Asserts that the JSON document generated by running the program
        gtest_prog_name matches expected_json, a string containing another
        JSON document.  Furthermore, the program's exit code must be
        expected_exit_code.

        Args:
          gtest_prog_name: Google Test binary name.
          expected: expected output.
          expected_exit_code: program's exit code.
          extra_args: extra arguments to binary invocation.
        """

        actual = self._GetJsonOutput(
            gtest_prog_name, extra_args or [], expected_exit_code
        )
        self.assertEqual(expected, GTestJsonTestUtils.normalize(actual))


if __name__ == "__main__":
    GTestUtils.Main()
