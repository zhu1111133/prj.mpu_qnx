Components Tests
================

.. toctree::
   :caption: LOGCFG Adaptor tests

   LogCfgAdaptor_SCT/LogCfgAdaptor_SCT.rst

################
SCT Test Results
################

**Statistics**

| Test suites: :need_count:`'CT' in tags and type=='testsuite'`
| Test cases: :need_count:`'CT' in tags and type=='testcase'`
| Failed test cases: :need_count:`'CT' in tags and 'failure' == result and type=='testcase'`
| Skipped test cases: :need_count:`'CT' in tags and 'skipped' == result and type=='testcase'`

Test Files:

.. needtable::
   :filter: "CT" in tags
   :types: testfile
   :style: table
   :columns: id;title

Test Cases:

.. needtable::
   :filter: "CT" in tags
   :types: testcase
   :style: table
   :columns: result;id;title
   :style_row: needs_[[copy("result")]]

Failing test cases:

.. needtable::
   :filter: "CT" in tags and result == 'failure'
   :types: testcase
   :style: table
   :columns: id;title
