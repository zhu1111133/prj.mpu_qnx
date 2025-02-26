Safe Logging Design Decision
============================

Getting rid of OSS code from a safety critical application context
------------------------------------------------------------------

DLT currently has a shared library and Daemon module, but for ASIL scenarios – it would be forbidden to have OSS code running inside a safety critical application context via the libDLT.
We completely remove the dependency on libDLT by re-engineering the ara-log library (which the Consortium intended to be a thin façade around libDLT exposing standard ARA APIs)

Design until R22-01
-------------------
.. uml:: dd_internal_safe_ipc_current.puml

libdlt and dlt-daemon uses UNIX socket (or FIFO) for communication

Design from R22-04
------------------

.. uml:: dd_internal_safe_ipc_target.puml

The Final Design consists of:
-----------------------------
  - **Remote Sink**: Remote Sink class in Consumer thread takes care of all communication to dlt daemon from ara-log library
  - **Receiver Thread**: Receiver thread class is responsible for communication from dlt daemon to ara-log library
  - **Two named FIFOs**: Two unidirectional FIFOs are established between ara-log and dlt daemon:
    - **Log Message FIFO**: To send the log message that the application wants to log
    - **App Control FIFO**: To receive any request from the DLT client
