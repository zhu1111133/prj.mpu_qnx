..
   (c) 2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. warning::
   This document is still under development and therefore serious changes are to be expected.
   If you have any questions, please contact the diagnostics team.

Software Architecture Overview
==============================


Static View
-----------

.. uml:: ../model/static_ResponseOnEventPlugin.plantuml
   :caption: :term:`ROE` Class Diagram

.. uml:: ../model/static_ServiceHandlerResponseOnEvent.plantuml
   :caption: :term:`ROE` ServiceHandlerResponseOnEvent Class Diagram


State Diagram
-------------
.. uml:: ../model/state_ResponseOnEventSchedulerFSM.plantuml
   :caption: :term:`ROE` State transition diagram for ResponseOnEventSchedulerFSM


Dynamic View
------------

Lifecycle Sequence
~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_ResponseOnEventPluginLifecycle.plantuml
   :caption: :term:`ROE` Lifecycle Sequence Diagram


DID Scheduler setup() and tearDown() Sequence diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_ResponseOnEventDIDScheduler_setupAndtearDown.plantuml
   :caption: :term:`ROE` Scheduler :code:`setup` and :code:`tearDown` Sequence Diagram


Load ResponseOnEvent configuration Sequence diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_ResponseOnEvent_loadConfiguration.plantuml
   :caption: :term:`ROE` Sequence Diagram for loading the plugin configuration

Load persisted events Sequence diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_ResponseOnEvent_loadPersistedEvents.plantuml
   :caption: :term:`ROE` Sequence Diagram for loading the events stored in Persistency


Save :term:`ROE` events in persistency Sequence diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_ResponseOnEvent_savePersistedEvents.plantuml
   :caption: :term:`ROE` Sequence Diagram for storing the events in Persistency


Service handler subfunction `clearResponseOnEvent` sequence diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_ServiceHandlerResponseOnEvent_clearResponseOnEvent.plantuml
   :caption: :term:`ROE` clearResponseOnEvent Sequence Diagram

Service handler subfunction `startResponseOnEvent` sequence diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_ServiceHandlerResponseOnEvent_startResponseOnEvent.plantuml
   :caption: :term:`ROE` startResponseOnEvent Sequence Diagram

Service handler subfunction `stopResponseOnEvent` sequence diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_ServiceHandlerResponseOnEvent_stopResponseOnEvent.plantuml
   :caption: :term:`ROE` stopResponseOnEvent Sequence Diagram

Service handler subfunction `onChangeOfDataIdentifierResponseOnEvent` sequence diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_ServiceHandlerResponseOnEvent_onChangeOfDataIdentifier.plantuml
   :caption: :term:`ROE` onChangeOfDataIdentifierResponseOnEvent Sequence Diagram


Validate ResponseOnEvent requests Sequence diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_ServiceHandlerResponseOnEvent_validateRequest.plantuml
   :caption: :term:`ROE` Sequence Diagram for request validation

Validate storage state Sequence diagram
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: ../model/sequence_ServiceHandlerResponseOnEvent_validateStorageState.plantuml
   :caption: :term:`ROE` Sequence Diagram for storage state validation

Validate event window time Sequence diagram
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: ../model/sequence_ServiceHandlerResponseOnEvent_validateEventTimeWindow.plantuml
   :caption: :term:`ROE` Sequence Diagram for event window time validation

Validate DataIdentifier (DID) Sequence diagram
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: ../model/sequence_ServiceHandlerResponseOnEvent_validateDID.plantuml
   :caption: :term:`ROE` Sequence Diagram for DID validation

Validate ServiceToRespondToRecord (STRT) Sequence diagram
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: ../model/sequence_ServiceHandlerResponseOnEvent_validateSTRT.plantuml
   :caption: :term:`ROE` Sequence Diagram for STRT validation


DID Scheduler Timer Tick Sequence diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_ResponseOnEventDIDScheduler_vOnTimerElapsed.plantuml
   :caption: :term:`ROE` Sequence Diagram for the timer callback


Process ServiceToRespondTo Sequence diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_ResponseOnEventScheduler_processSTRT.plantuml
   :caption: :term:`ROE` Sequence Diagram for STRT processing


Handle postponed events Sequence diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_ResponseOnEventDIDScheduler_handlePostponedEvents.plantuml
   :caption: :term:`ROE` Sequence Diagram for handling postponed events


:term:`ROE` Manager On Session Changed sequence diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_ResponseOnEventManager_vOnSessionChanged.plantuml
   :caption: :term:`ROE` Manager On Session Changed Sequence Diagram