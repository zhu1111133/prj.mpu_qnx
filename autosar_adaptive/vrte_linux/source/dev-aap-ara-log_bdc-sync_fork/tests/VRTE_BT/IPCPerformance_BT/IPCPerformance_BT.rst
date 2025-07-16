IPCPerformance_BT Tests
=======================

Tests the performance of the network sink of :need:`SB_LOG-FRAMEWORK-CORE`.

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


.. test_spec:: VRTE_BT.IPCPerformance_BT.test_ipc_performance
   :id: TS_BINARY_IPCPERFORMANCE
   :status: accepted
   :tests: SWS_LOG_00123, SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, PUB_LOG_LOGGING_INTERFACE_R21-11

   **Test Scope**

   | Tests the performace of RemoteSink.

   **Test Design**

   | The test application is designed to log messages repeatedly to a `LogStream`
   | and call ` ara::log::Sync()` before the `RingBuffer` is full.

   **Expected Result**

   | The application should execute successfully, without any errors reported.


   Test cases
   ==========

   **Test case: IPCPerformance_BT**

   ========= ===================================================================== ==============================================================
   Test Step         Description                                                   Expected Result
   ========= ===================================================================== ==============================================================
      1      Pytest framework is used for test verification.                       All test-cases must pass successfully, without any errors
             Run command "pytest -s tests/VRTE_BT/IPCPerformance_BT/"              reported.

      2      To generate performace reports, enable GENERATE_PERFORMACE_REPORT     Performace graph comparing real, user, system mode execution
             flag and Run command "pytest -s tests/VRTE_BT/IPCPerformance_BT/"     time is generated under tests/VRTE_BT/IPCPerformance_BT/files/
   ========= ===================================================================== ==============================================================

Gathering data
--------------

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
