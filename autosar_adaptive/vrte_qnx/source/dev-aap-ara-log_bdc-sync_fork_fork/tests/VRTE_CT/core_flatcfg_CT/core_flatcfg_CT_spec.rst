LOG Library <-> Flatbuffers Component Test
==========================================

- Tests the retrieval of the manifest values using the generated flatbuffers accessor APIs.
- This functionality is part of :need:`SB_LOG-FRAMEWORK-CORE`, and the interactions between :need:`SC_LOG_CORE` and
  :need:`SC_LOG_CONFIG` are validated as part of this test.

Test Specification
------------------

.. test_spec:: VRTE_CT.core_flatcfg_CT.test_core_flatcfg
   :id: TS_CT_CORE_FLATCFG
   :status: accepted
   :tests: SC_LOG_CORE, SC_LOG_CONFIG, DD_CONFIGURATION_MODULE, CFG_LOG_PROCESS, TPS_MANI_03284, TPS_MANI_03162,
           TPS_MANI_03282, TPS_MANI_03274, TPS_MANI_02388, TPS_MANI_03286
   :tags: test_interface, test_req_based, test_boundary, no_test_fault_inj, no_test_equi_class
   :satisfied_by: CT_TC_CORE_FLATCFG

   Test Environment
   """"""""""""""""

   - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
     onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together
     with :need:`SB_LOG-FRAMEWORK-IF`) are copied.
   - The test configuration flatbuffers binary file :need:`CFG_LOG_PROCESS` is also copied.
   - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log
     files are copied back to the host machine and generated into the HTML documentation.

   Test Design
   """""""""""

   - The GoogleTest Framework is used, to validate the behavior of the generated flatbuffers APIs encapsulated by
     :need:`SC_LOG_CONFIG`.
   - A test ``LogConfigFlatcfg`` object is created and associated with the corresponding test configuration.
   - 2 types of test-configuration are used:

      - An empty configuration with no values configured
      - A dummy configuration with all LOG configuration values set

   - The retrieval of the LOG configuration values via the generated flatbuffers APIs is tested and validated against
     the expected results.
   - The test is also instrumented using the Heap-Tracer library to verify that no heap allocations occur when any of
     the Logger APIs-under-test are invoked, which contributes to the product-level Freedom-From-Interference requirement
     for shared objects according to the Safety Concept.

   Test Preparation
   """"""""""""""""

   1. This component test requires the ara-log and GoogleTest libraries as dependencies.
   2. The Test-Preparation steps are similar to the outlined description under Test-Environment above.
   3. Requirement based testing is adopted as there are dedicated TPS Manifest configuration requirements to be tested.
   4. Interface test strategy is used to verify the correctness and usability of the generated flatbuffers APIs.
   5. Boundary value testing is also adopted to verify the default values returned by the configuration when an empty
      LOG configuration file is used as the test configuration.

   Test Steps
   """"""""""

   - Post compilation, the test binary is executed remotely on the test image via the pytatoo/pytest framework.
   - All test-steps described below must pass successfully, without any errors reported.
   - In case any of the test-expectations/assertions don't hold, the GoogleTest runtime framework will automatically
     indicate a failure in the test-execution - this is also reflected in the test-execution log and test-results file.

   ========= ============================================================================ ==============================================================
   Test Step Description                                                                  Expected Result
   ========= ============================================================================ ==============================================================
      1      Create an empty LOG configuration file and generate the flatbuffers binary   Since the test LOG configuration file is empty, the default
             configuration file together with the generated accessor APIs via the header. values as specified in the ecucfgdsl file will be returned
             Compile the header into the test-binary and try accessing the LOG config.    by the flatbuffers getter APIs.
      2      Create a dummy LOG configuration file with valid input values and generate   Since the test LOG configuration file contains valid values,
             the LOG configuration file and the generated accessor APIs via the header.   the user-supplied test values are expected to be returned by
             Compile the header into the test-binary and try accessing the LOG config.    the flatbuffers getter APIs and used by the logging library.
   ========= ============================================================================ ==============================================================

   Justification for unused test strategies
   """"""""""""""""""""""""""""""""""""""""

   - Fault Injection strategy is not used here since illegal configuration values are prevented from being entered by the
     ISOLAR VRTE Tooling used to generate the input test configuration for both cases.      


Test Results
------------

.. test-file:: core_flatcfg_CT Component-Test results
   :id: CT_TC_CORE_FLATCFG
   :file: _test_reports/_ct_reports/pytest_execution_report.xml
   :tags: CT
   :auto_suites:
   :auto_cases:
