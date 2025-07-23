..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Event Record
============

.. toctree::
   :name: Event Record
   :maxdepth: 1

   Status   <User_Docu_051_EventRecord_Status.rst>
   Snapshot <User_Docu_051_EventRecord_SnapshotData.rst>
   ExtendedData <User_Docu_051_EventRecord_ExtendedData.rst>
   Aging <User_Docu_051_EventRecord_Aging.rst>
   Event Occurrence <User_Docu_051_EventRecord_OccurrenceCounter.rst>

If enabled (via :code:`FeatureToggle`) a :code:`EventRecord` can contain a :code:`SnapshotData` element (see :doc:`User_Docu_051_EventRecord_SnapshotData`) and :code:`ExtendedData` element (see :doc:`User_Docu_051_EventRecord_ExtendedData`)

.. uml:: ../model/static_structure_event_record.plantuml
   :caption: Event Record Class Overview


Debounce Strategies
-------------------

Default
~~~~~~~

Counter Based
~~~~~~~~~~~~~

Timer Based
~~~~~~~~~~~
