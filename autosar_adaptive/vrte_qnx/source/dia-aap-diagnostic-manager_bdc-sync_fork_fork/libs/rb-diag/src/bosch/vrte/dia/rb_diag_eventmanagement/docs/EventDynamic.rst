..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

ara::diag::Event Dynamic View
=============================

Initialization
--------------
.. uml:: SEQ_Event_Initialization.plantuml

GetDTCNumber
------------
.. uml:: SEQ_Event_GetDTCNumber.plantuml

GetFaultDetectionCounter
------------------------
.. uml:: SEQ_Event_GetFaultDetectionCounter.plantuml

GetTestComplete
---------------
.. uml:: SEQ_Event_GetTestComplete.plantuml

Polling Mode Dynamic Views
--------------------------

GetEventStatus
~~~~~~~~~~~~~~
.. uml:: SEQ_Event_GetEventStatus.plantuml

GetDebouncingStatus
~~~~~~~~~~~~~~~~~~~
.. uml:: SEQ_Event_GetDebouncingStatus.plantuml


Event Driven Mode Dynamic Views
-------------------------------

SetEventStatusChangedNotifier
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
.. uml:: SEQ_Event_SetEventStatusChangedNotifier.plantuml

EventStatus Update
~~~~~~~~~~~~~~~~~~
.. uml:: SEQ_Event_StatusUpdate.plantuml
