###########
SCT Results
###########

**Statistics**

| Test suites: :need_count:`'SCT' in tags and type=='testsuite'`
| Test cases: :need_count:`'SCT' in tags and type=='testcase'`
| Failed test cases: :need_count:`'SCT' in tags and 'failure' == result and type=='testcase'`
| Skipped test cases: :need_count:`'SCT' in tags and 'skipped' == result and type=='testcase'`

Test Files:

.. needtable::
   :filter: "SCT" in tags
   :types: testfile
   :style: table
   :columns: id;title

Test Cases:

.. needtable::
   :filter: "SCT" in tags
   :types: testcase
   :style: table
   :columns: result;id;title
   :style_row: needs_[[copy('result')]]

Failing test cases:

.. needtable::
   :filter: "SCT" in tags and result == 'failure'
   :types: testcase
   :style: table
   :columns: id;title
