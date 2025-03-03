..
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Clear of Event Memory
=====================

To clear the data of Event Memory we are using the :code:`EventMemoryManager`. The manager will clear on
each :code:`EventRecord` the following DTC information:

- DTC status byte
- captured DTC snapshot data
- captured DTC extended data
- other DTC related data such as first/most recent DTC, flags, counters, timers, etc. specific to DTCs.


Sequence of Clear
-----------------

.. uml:: ../model/sequence_event_memory_clear.plantuml
   :caption: Clear all Event Memories via EventMemoryManager

.. uml:: ../model/sequence_event_user_def_memory_clear.plantuml
   :caption: Clear User Defined Memory incl. ServiceHandler layer
