Unit Tests
==========

.. toctree::
   :caption: LOGCFG Adaptor tests

   ar-21-11/LogCfgAdaptor_UT/LogCfgAdaptor_UT.rst

###############
UT Test Results
###############

**Statistics**

| Test suites: :need_count:`'UT' in tags and type=='testsuite'`
| Test cases: :need_count:`'UT' in tags and type=='testcase'`
| Failed test cases: :need_count:`'UT' in tags and 'failure' == result and type=='testcase'`
| Skipped test cases: :need_count:`'UT' in tags and 'skipped' == result and type=='testcase'`

Test Files:

.. needtable::
   :filter: "UT" in tags
   :types: testfile
   :style: table
   :columns: id;title

Test Cases:

.. needtable::
   :filter: "UT" in tags
   :types: testcase
   :style: table
   :columns: result;id;title
   :style_row: needs_[[copy("result")]]

Failing test cases:

.. needtable::
   :filter: "UT" in tags and result == 'failure'
   :types: testcase
   :style: table
   :columns: id;title
