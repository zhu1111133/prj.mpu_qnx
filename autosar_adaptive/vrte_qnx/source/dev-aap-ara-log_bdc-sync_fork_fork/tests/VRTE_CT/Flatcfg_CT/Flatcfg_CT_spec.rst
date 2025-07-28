LOG Library <-> Flatcfg-Lib Component Test
==========================================

- Tests the retrieval of the cluster name and loading the flatcfg configuration using ``flatcfg-lib`` APIs.
- This functionality is part of :need:`SB_LOG-FRAMEWORK-CORE`, and performed by the combined interactions of
  :need:`SC_LOG_CONFIG` together with :need:`SC_LOG_CORE`.

Test Specification
------------------

.. test_spec:: VRTE_CT.Flatcfg_CT.test_flatcfg
   :id: TS_CT_FLATCFG
   :status: accepted
   :tests: SC_LOG_CORE, SC_LOG_CONFIG, DD_CONFIGURATION_MODULE, TPS_MANI_03284, TPS_MANI_03162, TPS_MANI_03282,
           TPS_MANI_03274, TPS_MANI_02388, TPS_MANI_03286
   :tags: test_interface, test_req_based, no_test_boundary, no_test_fault_inj, no_test_equi_class
   :satisfied_by: CT_TC_FLATCFG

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

   - The goal is to validate the behavior of the flatcfg-lib APIs encapsulated by :need:`SC_LOG_CONFIG`.
   - The test-configuration contains a valid Software-Cluster element, which is used to load the LOG configuration
     of all users linked to the Cluster.
   - A test ``FlatCfg`` object is created and used to verify:
   
     - The major and minor semantic versions of the LOG configuration, to prevent mismatched SW <-> configuration
     - Loading the configured Software-Cluster that contains applications using the LOG service

   - The test is also instrumented using the Heap-Tracer library to verify that no heap allocations occur when any of
     the Logger APIs-under-test are invoked, which contributes to the product-level Freedom-From-Interference requirement
     for shared objects according to the Safety Concept.

   Test Preparation
   """"""""""""""""

   - This component test requires the following dependencies:

      - ``flatcfg-lib`` shared object
      - Generated flatbuffers header file

   - The Test-Preparation steps are similar to the outlined description under Test-Environment above.
   - Requirement based testing is adopted as there are dedicated TPS Manifest configuration requirements to be tested.
   - Interface test strategy is used to verify the correctness and usability of the ``flatcfg-lib`` APIs.

   Test Steps
   """"""""""

   - Post compilation, the test binary is executed remotely on the test image via the pytatoo/pytest framework.
   - All test-steps described below must pass successfully, without any errors reported.
   - In case any of the test-expectations/assertions don't hold, the test exits with an error-code and an error log message
     which is also reflected in the test-execution log and test-result file.

   ========= ============================================================================ ==============================================================
   Test Step Description                                                                  Expected Result
   ========= ============================================================================ ==============================================================
      1      Create a test LOG configuration file with valid input values and generate    Since the test LOG configuration file contains valid values,
             the LOG configuration file and the generated accessor APIs via the header.   the correct semantic version of the schema used to generate
             Create a test ``FlatCfg`` instance and validate the major and minor versions the test LOG configuration must be returned.
             of the generated LOG configuration.
      2      Use the test ``FlatCfg`` instance and call the ``flatcfg-lib`` API to try    Since the test LOG configuration file contains valid values,
             loading the available list of SW Cluster elements in the test configuration. a list item containing all SW Cluster elements must be 
                                                                                          returned by the API.
   ========= ============================================================================ ==============================================================


Test Configuration File
-----------------------

.. literalinclude:: arxml/ar-21-11/config.arxml
   :language: none


Test Results
------------

.. test-file:: Flatcfg_CT Component-Test results
   :id: CT_TC_FLATCFG
   :file: _test_reports/_ct_reports/pytest_execution_report.xml
   :tags: CT
   :auto_suites:
   :auto_cases:
