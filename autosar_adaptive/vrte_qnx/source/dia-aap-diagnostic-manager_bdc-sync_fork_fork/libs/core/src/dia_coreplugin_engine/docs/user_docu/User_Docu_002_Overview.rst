..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. warning::
   This document is still under development and therefore serious changes are to be expected.
   If you have any questions, please contact the diagnostics team.


Software Architecture Overview
==============================

This Plugin provides the functionality for UDS request handling and processing or forwarding to the
correct :code:`ServiceHandler`. The class diagram :ref:`uml-MultiClient-static_structure_MultiClient`
depicts interaction of :code:`ConversationManager`, :code:`Conversation`, :code:`ServiceHandler` and
:code:`Validator` classes.


Static View
--------------------------

.. _uml-MultiClient-static_structure_MultiClient:

.. uml:: ../model/MultiClient/static_structure_MultiClient.plantuml
   :caption: Engine Class Diagram


State Diagram
--------------------------

.. uml:: ../model/EngineUdsFSM/statechart-engine-uds.plantuml
   :caption: Engine uds State Diagram

.. uml:: ../model/MultiClient/statechart-Conversation.plantuml
   :caption: Engine Conversation State Diagram

.. uml:: ../model/MultiClient/statechart-ConversationManager.plantuml
   :caption: Engine ConversationManager State Diagram

.. uml:: ../model/MultiClient/statechart-MultipleRead.plantuml
   :caption: Engine MultipleRead State Diagram


Dynamic View
--------------------------


Initialization/Destruction
~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_engine_plugin_startup.plantuml
   :caption: Engine Initialization/Destruction


Factory method "makeEngines"
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_protofactory_makeEngines.plantuml
   :caption: Factory method "makeEngines"


Request validation
~~~~~~~~~~~~~~~~~~

When a diagnostic request is received, it will undergo a request validation with several checks before its processing starts.
If all the checks are passed successfully, the request is accepted and its processing starts. If one validation check fails,
the request will be rejected without processing. For the purpose of request validation as per ISO14229-1 (2020-02), the engine
plugin provides the following elements:

   - an abstract class :code:`Validator` for implementation of all kind of validators, that has to be derived to implement the following types of concrete validators
      * :code:`ValidatorGeneric` to perform a single synchronous validation check
      * :code:`ValidatorComposite` to perform multiple validation checks using a collection of sub-validators and a validator function which can be used e.g. to bypass messages with certain attributes
      * :code:`ValidatorPermissionCheckManufacturer` and  :code:`ValidatorPermissionCheckSupplier` for asynchronous validation by using listener and callback functions
   - a validator repository filled with the validators to be checked at request reception
   - the execution of the validator checks present in the validator repository at each request reception to accept or reject the incoming request

The abstract class :code:`Validator` provides a pure virtual method :code:`validateMessage()` that has
to be implemented by concrete handlers to validate incoming messages. It also holds static variables for
the information needed to perform the validation (current active session, current active security level, ...)
as well as helper functions to get this information.

In projects using Adaptive Autosar, the :code:`ValidatorPermissionCheckManufacturer` and
:code:`ValidatorPermissionCheckSupplier` classes can be used to call the Manufacturer/Supplier Permission
Checks validation interface (asynchronous validation). For more details regarding the usage and configuration
of the Manufacturer/Supplier Permission Checks with Application interaction according to Adaptive Autosar.


Validator repository loading
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The validator repository is filled once during initialization with composite validators (other validators
could also be used) that perform the different request validation checks in the sequence order specified
in the figures 5, 6, 20, 26 and 30 of the ISO14229-1 (2020-02) specification, as shown in the below
sequence diagram:

.. uml:: ../model/RequestValidation/sequence_validators_repo_loading_during_startup.plantuml
   :caption: Loading of validators repo during initialization


Validator checks implemented in the Engine plugin
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The next 5 figures extracted from the ISO14229-1_2020-02 show which validation checks are implemented in
the Engine plugin and which validation checks are not in the scope of the Engine plugin. The validation
checks highlighted in colors are not implemented in the Engine plugin. Refer to the notes after each
figure for more details:

.. figure:: ../images/ISO14229-1_2020-02_Figure_5.png
   :alt: ISO14229-1_2020-02 Figure_5
   :name: ISO14229-1_2020-02_Figure_5

   ISO14229-1_2020-02 Figure_5

Note on ISO14229-1_2020-02 Figure_5:
   - the two checks related to SecuredDataTransmission are not implemented because UDS 0x84 is not specified in Adaptive Autosar.

.. figure:: ../images/ISO14229-1_2020-02_Figure_6.png
   :alt: ISO14229-1_2020-02 Figure_6
   :name: ISO14229-1_2020-02_Figure_6

   ISO14229-1_2020-02 Figure_6

Notes on ISO14229-1_2020-02 Figure_6:
   - request sequence check (NRC 0x24) highlighted in blue is not implemented in the Engine plugin but in the according diagnostic service.
   - manufacturer-/supplier specific check highlighted in orange in this figure 6 will be excluded from AR22-11 with a known limitation, thus it is not implemented.

.. figure:: ../images/ISO14229-1_2020-02_Figure_20.png
   :alt: ISO14229-1_2020-02 Figure_20
   :name: ISO14229-1_2020-02_Figure_20

   ISO14229-1_2020-02 Figure_20

Note on ISO14229-1_2020-02 Figure_20:
   - the loop for multiple DIDs and the checks highlighted in blue are implemented outside of the Engine plugin validators
   - the condition check highlighted in blue will be implemented later (refer to feature #998).

.. figure:: ../images/ISO14229-1_2020-02_Figure_26.png
   :alt: ISO14229-1_2020-02 Figure_26
   :name: ISO14229-1_2020-02_Figure_26

   ISO14229-1_2020-02 Figure_26

Notes on ISO14229-1_2020-02 Figure_26:
   - the condition check highlighted in blue will be implemented later (refer to feature #998).
   - the checks highlighted in orange have to be implemented by the Application.

.. figure:: ../images/ISO14229-1_2020-02_Figure_30.png
   :alt: ISO14229-1_2020-02 Figure_30
   :name: ISO14229-1_2020-02_Figure_30

   ISO14229-1_2020-02 Figure_30

Notes on ISO14229-1_2020-02 Figure_30:
   - the condition check highlighted in blue will be implemented later (refer to feature #998).
   - the checks highlighted in orange have to be implemented by the Application.
   - additionally to the checks specified in this figure, a check if the subfunction is supported in active session is also implemented (this check seems to be missing in the ISO14229-1 specification)


Request validation procedure
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The request validation itself is performed for each incoming request by looping over all validators
contained in the validator repository, as shown in the below sequence diagram. At reception of a request,
the information needed for the validation (e.g. current active session, current active security level, ...)
are collected by the UdsEngine and stored in static variables of the class Validator, thus the validators
do not need to collect these information on their own. To perform the validation the incoming request message
is passed to each validate function in the validator repository, which then performs the relevant checks for
the received request.

.. uml:: ../model/RequestValidation/sequence_request_validation.plantuml
   :caption: Request validation


UDS Processing
~~~~~~~~~~~~~~

.. uml:: ../model/MultiClient/sequence_uds_handling.plantuml
   :caption: Engine UDS Processing

.. uml:: ../model/MultiClient/sequence_conversations_prioritization.plantuml
   :caption: Conversations Prioritization


case) non default session S3 Timer timeout
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: ../model/MultiClient/sequence_uds_non_default_session.plantuml
   :caption: Engine UDS Processing (S3 Timer timeout)


case) Incoming request has lower priority than processing one
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: ../model/MultiClient/sequence_refusal.plantuml
   :caption: Engine UDS Processing (Incoming request has lower priority than processing one)


case) Incoming request has higher priority than processing one
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: ../model/MultiClient/sequence_cancellation.plantuml
   :caption: Engine UDS Processing (Incoming request has higher priority than processing one)


case) Internal Cancellation Sequence
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: ../model/MultiClient/sequence_internal_cancellation.plantuml
   :caption: Engine UDS Processing (Internal Cancellation Sequence)


case) UDS response larger than available DoIP TxBuffer
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: ../model/MultiClient/sequence_uds_response_too_long.plantuml
   :caption: Engine UDS Processing (UDS response larger than available DoIP TxBuffer)


case) Maximum number of busy responses is reached
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: ../model/MultiClient/sequence_cancellation_max_NRC0x78.plantuml
   :caption: Engine UDS Processing (Maximum number of busy responses is reached)


ECU Reset
~~~~~~~~~

.. uml:: ../model/sequence_ecu_reset.plantuml
   :caption: Engine EcuReset


Tester Present
~~~~~~~~~~~~~~

- Keep Alive request(functionalAddress/subFunction=0x80) handle with engine::Conversation
  because of bypass the prioritization of Conversation
- The other request without Keep Alive handle with engine::ServiceHandlerTesterPresent

.. uml:: ../model/MultiClient/sequence_tester_present.plantuml
   :caption: Engine TesterPresent

Session Change
~~~~~~~~~~~~~~

The following sequence chart shows a session change from non default to default session. While the post process all listeners are informed about the
session change.

In this example one of the listener is the RoutineCtrlManager. Therefore after the response on the session change was sent to the tester,
the sequence chart continues with processing the event evTerminateAllRoutines of the RoutineCtrlManager FSM.

The following sequence charts show how the processing continues with processing in the RoutineCtrlManager:

- :ref:`stop_routine_internally_by_session_change`
- :ref:`stop_routine_internally_and_start_same_routine_immediately`
- :ref:`stop_routine_internally_and_timeout_occurs`

.. uml:: ../model/sequence_session_change.plantuml
   :caption: Engine SessionChange

