.. 
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. warning::
   This document is still under development and therefore serious changes are to be expected. 
   If you have any questions, please contact the diagnostics team.

Plugin Configuration
====================

To adjust this plugin to your needs, you have to use our Configuration Manager. 

Therefore, we have to add a :code:`ConfigurationItem` (tree based configuration structure) to 
the :code:`ConfigurationManager` provided by :code:`uKernel`. 

This Section clarifies which parameters are supported by this plugin during setup step.


High-Level Configuration Tree
-----------------------------

Here you can see a high-level view of the configuration tree for this plugin. 

The identifier **name** used in normal tip brackets (`<name>`) **must** be used within the configuration.

The identifier **name** used in special tip brackets (`<!name!>`) can be freely selected.


.. code-block:: none

   <UDS>
     |-- CHILDREN: <EventMemoryConfigurationData>[0...1]
        |-- CHILDREN: <! Memory !>[0...N]
           |-- CHILDREN: <! EventRecordData !>[0...N]
              |-- CHILDREN: <! Events !>[0...N]


This configuration tree is used by the :code:`ServiceHandler`, :code:`Conversation`, 
:code:`ConversationManager`, :code:`EngineManager`. 
The configuration tree is retrieved from the 
:code:`ConfigurationManager` and information provided by the configuration tree is used 
during :code:`dia_coreplugin_engine` creation and setup process.


Node < *DCM* >
~~~~~~~~~~~~~~

.. code-block:: none

   Node < DCM >
    Attributes: None

    Children:
     < DiagnosticCommonProps >[0...1]
     < SessionParams >[0...1]

*******************************************************************************


Node < *DiagnosticCommonProps* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < DiagnosticCommonProps >
    Attributes:
     Name: "maxNumberOfResponsePending" // rename to fit our naming convention MaxNumberOfResponsePending
      Description: Maximum number of response pending
      Type: uint16_t

    Children: None

*******************************************************************************


Node < *SessionParams* >
~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < SessionParams >
    Attributes:
     Name: "maxNumberOfResponsePending" // rename to fit our naming convention MaxNumberOfResponsePending
      Description: Maximum number of response pending
      Type: uint16_t

    Children:
     < !Session! >[0...N]

*******************************************************************************


Node < *Session* >
~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < !Session! >
    Attributes:
     Name: "SessionId"
      Description: Identifier of this session.
      Type: uint8_t
     Name: "P2ServerMax"
      Description: If the Diagnostic Server instance is able to perform a diagnostic service, 
        but needs additional time to finish the task and prepare the response, then the 
        Diagnostic Server instance shall send a negative response with :term:`NRC` 0x78 
        (requestCorrectlyReceived - responsePending). This :term:`NRC` 0x78 is sent after 
        :code:`P2ServerMax` milliseconds for the first time. If the result is still not 
        available after further :code:`P2StarServerMax` milliseconds, then the :term:`NRC` 
        0x78 is repeated. This repetition is performed until a positive response can be 
        calculated or a timeout occurred. Each further repetition needs to be sent after 
        at most :code:`P2StarServerMax` milliseconds.
      Type: uint16_t
     Name: "P2StarServerMax"
      Description: If the Diagnostic Server instance is able to perform a diagnostic service, 
        but needs additional time to finish the task and prepare the response, then the 
        Diagnostic Server instance shall send a negative response with :term:`NRC` 0x78 
        (requestCorrectlyReceived - responsePending). This :term:`NRC` 0x78 is sent after 
        :code:`P2ServerMax` milliseconds for the first time. If the result is still not 
        available after further :code:`P2StarServerMax` milliseconds, then the :term:`NRC` 
        0x78 is repeated. This repetition is performed until a positive response can be 
        calculated or a timeout occurred. Each further repetition needs to be sent after 
        at most :code:`P2StarServerMax` milliseconds.
      Type: uint32_t
     Name: "P2ServerMaxThreshold"
      Description: :code:`P2ServerMax` will be reduced by this value (Thus we have a time window).
      Type: uint16_t
     Name: "P2StarServerMaxThreshold"
      Description: :code:`P2StarServerMax` will be reduced by this value (Thus we have a time window).
      Type: uint32_t

    Children: None

*******************************************************************************


Node < *UDS* >
~~~~~~~~~~~~~~

.. code-block:: none

   Node < UDS >
    Attributes: None

    Children:
     < ConversationManager >[0...1]
     < Engine >[0...1]

*******************************************************************************


Node < *ConversationManager* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < ConversationManager >
    Attributes: None

    Children:
     < Thread >[0...1]

*******************************************************************************


Node < *Engine* >
~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < Engine >
    Attributes:
     Name: "MaxTimeValidationAndConfirmation"
      Description: Specific timeout for validation and confirmation handling (if not defined we will use 600ms).
      Type: uint32_t
     Name: "MaxTimeWaitConfAndQuit"
      Description: Specific timeout for wait confirmation and quit (if not defined we will use 600ms).
      Type: uint32_t

    Children:
     < Thread >[0...1]

*******************************************************************************


Node < *Thread* >
~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < Thread >
    Attributes:
     Name: "Priority"
      Description: Priority of the thread
      Type: int32_t
     Name: "Scheduler"
      Description: Scheduler for this thread
      Type: int32_t

    Children: None
