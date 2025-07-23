..
   (c) 2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Extended Data
=============

In this Section we want to give an overview of our Extended Data
implementation. The implementation is based on the :term:`ISO` 14229-1.

A :code:`ExtendedDataRecord` is a set of measurement values stored in the :code:`EventMemory` at a certain
point of time during fault detection.
It is used to gain environmental data information for defined triggers.

A Extended data including various input/output data and trouble codes and thus,
our :code:`ExtendedDataRecord` class contains :code:`ExtendedData` which
includes data values. In case of an error, for example a timeout or a
connection failure, we fill the data vector with the padding value :code:`0xFF`.


.. _Dem_ExtendedDataClassOverview:

.. uml:: ../model/static_structure_extendeddata.plantuml
   :caption: Extended Data Class Overview

The image :ref:`Dem_ExtendedDataClassOverview` provides a component overview and shows how it embeds
in :code:`EventRecord`.


Extended Data Sequence Diagrams
-------------------------------

.. uml:: ../model/sequence_extendeddata_create_record.plantuml
   :caption: Creation of Extended Data


Extended Data Collection Strategy
---------------------------------

For the collection of the data for a Extended we define a so called :code:`ExtendedDataCollectionStrategy`. This strategy
shall be implemented by the project.

.. doxygenclass:: dia::dem::ExtendedDataCollectionStrategy
   :protected-members:
   :private-members:
   :members:
   :undoc-members: