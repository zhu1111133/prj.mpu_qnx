..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Feature Toggles
===============

For this plugin we have several feature toggles defined. The default value for all the toggles is false if
they are not activated via cmake build command or configuration file.

.. list-table:: Feature Toggle Variables
   :widths: 10 45 40
   :header-rows: 1

   * - MAPNAME
     - KEY
     - Description
   * - DEFINES
     - :code:`DEFINE_FEATURE_DEM_EVENT_MEMORY_DISABLE_CLEAR_DTC_BY_MASK`
     -
   * - DEFINES
     - :code:`DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG`
     -
   * - DEFINES
     - :code:`DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1`
     -
   * - DEFINES
     - :code:`DEFINE_FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA`
     - If set to "1" our :term:`DEM` will collect for a :code:`EventRecord` the connected snapshot data.
   * - DEFINES
     - :code:`DEFINE_FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA`
     - If set to "1" our :term:`DEM` will collect for a :code:`EventRecord` the connected extended data.
   * - DEFINES
     - :code:`DEFINE_FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD`
     - If set to "1" our :term:`DEM` will store all :term:`DTC` related information into persistent memory.
   * - DEFINES
     - :code:`DEFINE_FEATURE_DEM_EVENT_RECORD_IMMEDIATE_STORAGE`
     - If set to "1" our :term:`DEM` will immediately store all :term:`DTC` related information into persistent memory at its first occurrennce.

