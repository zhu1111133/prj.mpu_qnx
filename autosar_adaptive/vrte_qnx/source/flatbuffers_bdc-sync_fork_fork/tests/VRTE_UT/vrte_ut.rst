
##########
Unit Tests
##########

**Test Design:**

GoogleTest Framework is used. There are no external dependencies that require mocking, this test only relies
on the Operating System and C++ library constructs. The tests are used for verification of MOCK EXPECT_CALLS
and API return values. In cases of non-recoverable errors where an exception is expected, the tests verify
that the program aborts using the ASSERT_EXIT GoogleTest macro.

All requirement based testing is done in the Binary and Component tests, therefore no tests are tagged with
the `test_req_based` test tag.

**Expected Result:**

All the individual test-cases defined below must pass successfully, without reporting any errors.


*******
Base_UT
*******

.. doxygenpage:: BaseUnitTests
   :project: FLATBUFFERS-Documentation
.. doxygennamespace:: base_ut
   :project: FLATBUFFERS-Documentation

********
Array_UT
********

.. doxygenpage:: ArrayUnitTests
   :project: FLATBUFFERS-Documentation
.. doxygennamespace:: array_ut
   :project: FLATBUFFERS-Documentation

************
BufferRef_UT
************

.. doxygenpage:: BufferRefUnitTests
   :project: FLATBUFFERS-Documentation
.. doxygennamespace:: buffer_ref_ut
   :project: FLATBUFFERS-Documentation

*****************
IndirectHelper_UT
*****************

.. doxygenpage:: IndirectHelperUnitTests
   :project: FLATBUFFERS-Documentation
.. doxygennamespace:: indirect_helper_ut
   :project: FLATBUFFERS-Documentation

*******
Misc_UT
*******

.. doxygenpage:: MiscUnitTests
   :project: FLATBUFFERS-Documentation
.. doxygennamespace:: misc_ut
   :project: FLATBUFFERS-Documentation

***********
FbOffset_UT
***********

.. doxygenpage:: FlatbuffersOffsetUnitTests
   :project: FLATBUFFERS-Documentation
.. doxygennamespace:: fboffset_ut
   :project: FLATBUFFERS-Documentation

***********
FbString_UT
***********

.. doxygenpage:: FlatbuffersStringUnitTests
   :project: FLATBUFFERS-Documentation
.. doxygennamespace:: fbstring_ut
   :project: FLATBUFFERS-Documentation

***********
FbStruct_UT
***********

.. doxygenpage:: FlatbuffersStructUnitTests
   :project: FLATBUFFERS-Documentation
.. doxygennamespace:: fbstruct_ut
   :project: FLATBUFFERS-Documentation

**********
FbTable_UT
**********

.. doxygenpage:: FlatbuffersTableUnitTests
   :project: FLATBUFFERS-Documentation
.. doxygennamespace:: fbtable_ut
   :project: FLATBUFFERS-Documentation

***********
FbVector_UT
***********

.. doxygenpage:: FlatbuffersVectorUnitTests
   :project: FLATBUFFERS-Documentation
.. doxygennamespace:: fbvector_ut
   :project: FLATBUFFERS-Documentation

**************
FbVerifiers_UT
**************

.. doxygenpage:: FlatbuffersVerifierUnitTests
   :project: FLATBUFFERS-Documentation
.. doxygennamespace:: fbverifier_ut
   :project: FLATBUFFERS-Documentation

*******
VRTE_Ut
*******

.. doxygenpage:: FlatbuffersVRTEUnitTests
   :project: FLATBUFFERS-Documentation
.. doxygennamespace:: vrte_ut
   :project: FLATBUFFERS-Documentation
