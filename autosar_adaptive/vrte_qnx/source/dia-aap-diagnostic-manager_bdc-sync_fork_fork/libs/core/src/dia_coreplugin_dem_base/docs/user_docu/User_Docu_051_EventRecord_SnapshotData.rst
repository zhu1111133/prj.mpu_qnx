..
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Snapshot Data
=============

In this Section we want to give an overview of our Snapshot Data (sometimes referred to as freeze frames)
implementation. The implementation is based on the :term:`ISO` 14229-1.

A :code:`SnapshotDataRecord` is a set of measurement values stored in the :code:`EventMemory` at a certain
point of time during fault detection.
It is used to gain environmental data information for defined triggers.

A Snapshot including various input/output data and trouble codes and thus,
our :code:`SnapshotDataRecord` class contains a number for identification and :code:`SnapshotData` which
includes a :term:`DID` and the corresponding data values. In case of an error, for example a timeout or a
connection failure, we fill the complete data vector with the padding value :code:`0xFF`.


.. _Dem_SnapshotDataClassOverview:

.. uml:: ../model/static_structure_snapshotdata.plantuml
   :caption: Snapshot Data Class Overview

The image :ref:`Dem_SnapshotDataClassOverview` provides a component overview and shows how it embeds
in :code:`EventRecord`.


As default we will use the calculated function to compute a numeration for :code:`SnapshotDataRecord`. This
can be changed for each :code:`EventRecord`.


Configured vs. Calculated Numeration
------------------------------------

In the case of calculated numeration the Diagnostic Manager shall store SnapshotData numbered consecutively
starting with 1 in their chronological order.
If the parameter is set to configured, the Diagnostic Manager shall store the records based on the
:code:`SnapshotDataRecord` configuration parameters.

Snapshot Data Sequence Diagrams
-------------------------------

.. uml:: ../model/sequence_snapshotdata_create_record.plantuml
   :caption: Creation of Snapshot Data

.. uml:: ../model/sequence_snapshotdata_update_record_calculated_numeration_type.plantuml
   :caption: Update of Snapshot Data (calculated numeration type)


Snapshot Data Collection Strategy
---------------------------------

For the collection of the data for a Snapshot we define a so called :code:`SnapshotDataCollectionStrategy`. This strategy
shall be implemented by the project.

.. doxygenclass:: dia::dem::SnapshotDataCollectionStrategy
   :protected-members:
   :private-members:
   :members:
   :undoc-members: