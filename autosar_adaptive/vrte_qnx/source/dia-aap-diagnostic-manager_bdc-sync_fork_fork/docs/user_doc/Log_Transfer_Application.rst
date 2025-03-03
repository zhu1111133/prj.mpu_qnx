..
   @copyright 2024 ETAS GmbH. All rights reserved.

LogTransfer Application
=======================

 This application implements the RequestFileTransfer, TransferData and TransferExit services to upload the log files to a diagnostic client.

Application Manifest files
^^^^^^^^^^^^^^^^^^^^^^^^^^

* Diagnostic Port definition:

  The current implementation of xAAP diagnostic manager supports the RequestFileTransfer, TransferData and TransferExit services using the ``DiagnosticGenericUdsInterface``.

  The instantiation of GenericUds interface (``DiagnosticGenericUdsInterface``) is shown in the ``LogTransferApp.hadl`` file:

     .. literalinclude:: ../../example/LogTransferApp/arxml/LogTransferApp.hadl
      :encoding: utf-8

* Execution Manifest:
  An executable named ``LogTransfer`` and a process design ``LogTransferApp_PD`` defined in the execution manifest.

C++ code where the APIs are implemented
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

In this example a class ``LogTransfer`` using the GenericUDSService API from :ref:`sect:diag_api_list` is implemented.

An overview of the implemented class is given here:

   .. doxygennamespace:: etas::vrte::dia::example::logtransferapp
       :project: VRTE
       :members:

* main.cpp

   .. literalinclude:: ../../example/LogTransferApp/src/main.cpp
      :language: c++
      :lines: 10-

The description of manifest files and the structure of the code is explained in detail in :ref:`diagnostic_sensor_example_application`.

Implementation of Diagnostic interfaces
---------------------------------------

Data Transfer Unit (RequestFileTransfer, TransferData and TransferExit)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The UDS services RequestFileTransfer (0x38), TransferData (0x36) and TransferExit (0x37) uses the ``DiagnosticGenericUdsInterface`` to process the service request.
The application implements the ``ara::diag::GenericUDSService::HandleMessage`` method of the ``ara::diag::GenericUDSService`` interface.

Depending on ``SID`` value of the UDS request message the ``HandleMessage`` method of :cpp:class:`etas::vrte::dia::example::logtransferapp::LogTransferApp` handles the following UDS service:

* RequestFileTransfer(0x38): the message is parsed according  to ISO14229, and depending on the ModeOfOperation, the file is read or deleted.

* TransferData(0x36): if a previous RequestFileTransfer has been received, the upload of the file to the client starts. Due to the COM limitation, this TransferData UDS services may have to be requested multiple times depending on the file size as it is possible to transmit only 8000 byte in a single request.

* TransferExit(0x37): if a previous TransferData has been received the transfer is closed.
