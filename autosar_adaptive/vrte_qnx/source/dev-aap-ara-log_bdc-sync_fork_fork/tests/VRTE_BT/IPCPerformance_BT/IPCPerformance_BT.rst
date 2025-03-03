LOG IPC Performance Binary-Test
===============================

- Tests the performance of the RemoteSink created inside :need:`SB_LOG-FRAMEWORK-CORE` for IPC communication with
  :need:`SB_LOG-DLT-DAEMON` using named pipes/OS ``FIFO`` files.

Setup
-----

.. uml::

   () fifo_control
   () fifo_data
   package "process" {
    [BT] - [librb-aralog-if.so] : uses
    [librb-aralog-if.so] - [librb-aralog-core.so] : uses
    fifo_control --> [librb-aralog-core.so]
    [librb-aralog-core.so] <<under test>>
    [librb-aralog-core.so] --> fifo_data
   }

Test Specification
------------------

.. test_spec:: VRTE_BT.IPCPerformance_BT.test_ipc_performance
   :id: TS_BT_IPCPERFORMANCE
   :status: accepted
   :tests: SWS_LOG_00123, SWS_AUTOSAR_LOGANDTRACE_EXT_181109, SWS_AUTOSAR_LOGANDTRACE_EXT_183621, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, PUB_ARA_LOG_LOGGING
   :satisfied_by: BT_TESTFILE_IPCPERFORMANCE
   :tags: test_operational, test_req_based, test_interface, no_test_equi_class, no_test_boundary, no_test_fault_inj

   Test Environment
   """"""""""""""""

   - A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures) is used,
     onto which this test binary to be executed and dependencies (in this case, the :need:`SB_LOG-FRAMEWORK-CORE` together with
     :need:`SB_LOG-FRAMEWORK-IF`) are copied.
   - Test configuration flatbuffers binary files such as :need:`CFG_LOG_DAEMON`, :need:`CFG_LOG_PROCESS`, and :need:`CFG_LOG_MACHINE` are also copied.
   - The test is then executed remotely using the pytatoo test framework, post which the resulting test report and log files are copied
     back to the host machine and generated into the HTML documentation.

   Test Design
   """""""""""

   - Tests the performace of Remote DltLogSink.
   - The test application is designed to log messages repeatedly to a ``LogStream`` object
     and call ``ara::log::Sync()`` before the log library internal `RingBuffer` is full.

   Test Preparation
   """"""""""""""""

   1. Requirement based testing is adopted as there are dedicated requirements to be tested for respective methods.
   2. Interface test strategy is adopted to verify the correctness and usability of the LOG public APIs.

   Test Steps
   """"""""""

   - The application should execute successfully, without any errors reported.

   Test Cases
   ==========

   **Test Case: IPC communication interface performance measurement**

   ========= ===================================================================== ==============================================================
   Test Step         Description                                                   Expected Result
   ========= ===================================================================== ==============================================================
      1      Pytest framework is used for test verification.                       All test-cases must pass successfully, without any errors
             Run command "pytest -s tests/VRTE_BT/IPCPerformance_BT/"              reported.

      2      To generate performace reports, enable GENERATE_PERFORMACE_REPORT     Performace graph comparing real, user, system mode execution
             flag and Run command "pytest -s tests/VRTE_BT/IPCPerformance_BT/"     time is generated under tests/VRTE_BT/IPCPerformance_BT/files/
   ========= ===================================================================== ==============================================================

   Justification for unused test strategies
   """"""""""""""""""""""""""""""""""""""""

   1. No inherent grouping of inputs into equivalence classes is required here since all permutations of valid configuration inputs are tested, so there is no need for equivalence class test strategy.
   2. None of the LOG APIs being tested accept a range of input parameters so we do not use boundary value test strategy here.
   3. The test does not introduce any faults as we are simply calling the LOG public APIs and measuring the throughput of the IPC channel. As such, we do not use fault injection test strategy.


Test Results
------------

.. test-file:: IPCPerformance_BT test-results
   :file: _test_reports/_bt_reports/pytest_execution_report.xml
   :id: BT_TESTFILE_IPCPERFORMANCE
   :tags: BT
   :auto_suites:
   :auto_cases:


Performance data-plot
---------------------

.. code-block:: bash
   :linenos:

   scp IPCPerformance_BT target:/root
   scp performance_test.sh target:/root
   ssh target /root/performance_test.sh | tee performance_output.txt
   scp target:/performance_output.txt files/
   pip3 install matplotlib
   python3 generate_performace_reports.py

.. image:: files/IPCPerformance_BT.png
   :width: 400
   :alt: IPC Performance Plot for VRTEonQNX
