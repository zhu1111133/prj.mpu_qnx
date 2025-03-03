..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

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

   <DEM>
     |-- CHILDREN: <EventMemoryConfigurationData>[0...1]
        |-- CHILDREN: <! Memory !>[0...N]
           |-- CHILDREN: <! EventRecordData !>[0...N]
              |-- CHILDREN: <! Events !>[0...N]


This configuration tree is used by the :code:`EventMemoryManager`. The configuration tree is retrieved from the
:code:`ConfigurationManager` and information provided by the configuration tree is used during :code:`EventMemory`
generation process.

.. uml:: ../model/sequence_event_memory_manager.plantuml
   :caption: EventMemoryManager Sequence Diagram -- Initialization via ConfigurationManager


Detailed Configuration Tree Nodes
---------------------------------

Node < *DEM* >
~~~~~~~~~~~~~~

.. code-block:: none

   Node < DEM >
    Attributes: None

    Children:
     < EventMemoryConfigurationData >[0...1]

************************************************************************************************************


Node < *EventMemoryConfigurationData* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < EventMemoryConfigurationData >
    Attributes:
     Name: "GeneralDemInformationFilename"
      Description: Name of the file to store general DEM information in
      Type: std::string

    Children:
     <! Memory !>[0...N]

************************************************************************************************************


Node <! *Memory* !>
~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node <! Memory !>
    Attributes:
     Name: "MemoryId"
      Description: Name of the Event Memory (e.g. PrimaryMemory)
      Type: std::string
     Name: "MemoryKind"
      Description: DiagnosticMemoryDestinationPrimary or DiagnosticMemoryDestinationUserDefined
      Type: std::string
     Name: "UdsMemoryId"
      Description: Unique Memory ID for Read/Clear Request
      Type: uint8_t
     Name: "ProtocolId"
      Description: Report Protocol ID
      Type: uint8_t
     Name: "StatusAvailabilityMask"
      Description: Status Flags which have to be supported
      Type: uint8_t
     Name: "FileName"
      Description: File destination + name for storing
      Type: std::string
     Name: "MaxNumberOfSnapshotsPerRecord"
      Description: Maximum number of Snapshot Data per EventRecord (number of maximum Snapshot Data can be reduced for each EventRecord but cannot be higher than this value.)
      Type: uint8_t

    Children:
     <! EventRecordData !>[0...N]

************************************************************************************************************


Node <! *EventRecordData* !>
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node <! EventRecordData !>
    Attributes: None

    Children:
     <! Events !>[0...N]

************************************************************************************************************


Node <! *Events* !>
~~~~~~~~~~~~~~~~~~~

The name of this node can be any string e.g. :code:`ITC_0`, :code:`ITC_11`, ...

.. code-block:: none

   Node <! Events !>
    Attributes:
     Name: "EventName"
      Description: Name of the Event
      Type: std::string
     Name: "ITC"
      Description: ITC
      Type: dia::dem::ITC
     Name: "DTC"
      Description: DTC
      Type: dia::dem::DTC
     Name: "TripCounterAlgorithm"
      Description: Algorithm for Trip Counter
      Type: dia::dem::TripCounterAlgorithm
     Name: "TripCounterThreshold"
      Description: Trip Counter threshold
      Type: uint8_t
     Name: "OccurrenceCounterProcessing"
      Description: Increment strategy for Occurrence Counter
      Type: uint8_t
     Name: "AgingAllowed"
      Description: Is aging allowed for this ITC
      Type: bool
     Name: "AgingRequiresTestedCycle"
      Description: Says if the aging counter shall only be changed if a cycle has been tested
      Type: bool
     Name: "AgingThreshold"
      Description: Threshold for aging
      Type: uint8_t
     Name: "AgingCycle"
      Description: Name of the operation cycle used for aging
      Type: std::string
     Name: "AgingStrategy"
      Description: Strategy for aging. Currently not used.
      Type: std::shared_ptr<AgingStrategy>
     Name: "StatusBitHandlingTestFailedSinceLastClear"
      Description: Says if status bit TestFailedSinceLastClear shall be reset if the counter threshold is reached
      Type: eDiagnosticStatusBitHandlingTestFailedSinceLastClear
     Name: "Severity"
      Description: Severity of this ITC
      Type: uint8_t
     Name: "Significance"
      Description: Significance of this ITC
      Type: uint8_t
     Name: "ImmediateNvDataStorageOnFirstOccurrence"
      Description: Immediate Nv Data Storage on first occurrence and shutdown of this DTC
      Type: bool
     Name: "SnapshotDataName"
      Description: Name of the SnapshotData element
      Type: std::string
     Name: "SnapshotDataTypeOfRecordNumeration"
      Description: Type of SnapshotData recording (Calculated or Configured)
      Type: eTypeOfSnapshotDataRecordNumeration
     Name: "SnapshotDataMaxNumberOfRecords"
      Description: Maximum of SnapshotData records stored for this ITC
      Type: uint16_t
     Name: "SnapshotDataFreezeFrameIDs"
      Description: Which DID should be take into account within SnapshotData collection for this ITC
      Type: std::vector<uint16_t>
     Name: "SnapshotDataCollectionStrategy"
      Description: Strategy which will be used for collection SnapshotData
      Type: std::shared_ptr<SnapshotDataCollectionStrategy>
     Name: "SnapshotDataConfigured"
      Description: Configurations of configured snapshots
      Type: std::vector<std::shared_ptr<SnapshotDataConfiguration>>
     Name: "ExtendedDataName"
      Description: Name of the ExtendedData element
      Type: std::string
     Name: "ExtendedDataCollectionStrategy"
      Description: Strategy which will be used for collection ExtendedData
      Type: std::shared_ptr<ExtendedDataCollectionStrategy>	 
     Name: "OperationCycle"
      Description: Name of Operation Cycle
      Type: std::string
     Name: "DebounceStrategy"
      Description: Pointer to Debounce Strategy (default strategy will be used if *no* Debounce Strategy is given)
      Type: std::shared_ptr<DebounceStrategy>

    Children:
     < SnapshotDataConfiguredGroup >[0...1]
     < ExtendedDataConfiguredGroup >[0...1]

************************************************************************************************************


Node < *SnapshotDataConfiguredGroup* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < SnapshotDataConfiguredGroup >
    Attributes: None

    Children:
     <! SnapshotDataConfigured !>[0...N]

************************************************************************************************************


Node <! *SnapshotDataConfigured* !>
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. code-block:: none

   Node < SnapshotDataConfigured >
    Attributes:
     Name: "RecordNumber"
      Description: Number of the SnapshotData
      Type: uint8_t
     Name: "Update"
      Description: SnapshotData can be updated
      Type: bool
     Name: "Trigger"
      Description: Trigger for SnapshotData recording
      Type: uint8_t

    Children: None

************************************************************************************************************


Node < *ExtendedDataConfiguredGroup* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < ExtendedDataConfigured >
    Attributes: None

    Children:
     <! ExtendedDataConfigured !>[0...N]

************************************************************************************************************


Node <! *ExtendedDataConfigured* !>
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. code-block:: none

   Node < ExtendedDataConfigured >
    Attributes:
     Name: "RecordNumber"
      Description: Number of the ExtendedData
      Type: uint8_t
     Name: "Update"
      Description: ExtendedData can be updated
      Type: bool
     Name: "Trigger"
      Description: Trigger for ExtendedData recording
      Type: uint8_t
     Name: "RecordElement"
      Description: DataElement in the ExtendedData
      Type: std::vector<DiagnosticParameter>
     Name: "IsDataElementPortMappingAvailable"
      Description: Port mapping for DataElement is available
      Type: bool
     Name: "DataElementProcessProxyList"
      Description: Map of process and instance specifier for DataElement
      Type: std::vector<std::pair<std::string, std::string>> 

    Children: None

************************************************************************************************************


Node < *OperationCycleGroup* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < OperationCycleGroup >
    Attributes: None

    Children:
     <! OperationCycle !>[0...N]


OperationCycleGroup -- OperationCycle
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. code-block:: none

   Node <! OperationCycle !>
    Attributes:
     Name: "AutoStart"
      Description: Should be started automatically
      Type: bool
     Name: "AutoEnd"
      Description: Should be ended automatically
      Type: bool
     Name: "CycleStatusStorage"
      Description:
      Type: bool

    Children: None

************************************************************************************************************


Node < *DebounceStrategy* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~

When an error occurs, a debounce counter is started first. If the error does not disappear before a defined
criterion is fulfilled, the entry in the error memory is made. We support different types of Debounce Strategies
(CounterBased and TimerBased), which are distinguished by their ``Type``.


DebounceStrategy -- CounterBased
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. code-block:: none

   Node < DebounceStrategy >
    Attributes:
     Name: "Type"
      Value: "CounterBased"
      Description: Counter based Debounce Strategy
      Type: std::string
     Name: "Counter"
      Description: Initialized debounce counter
      Type: int32_t
     Name: "CounterFailedThreshold"
      Description: This value defines the event-specific limit that indicates the "failed" counter status.
      Type: int8_t
     Name: "CounterIncrementStepSize"
      Description: This value shall be taken to increment the internal debounce counter, if a PREFAILED is reported.
      Type: uint8_t
     Name: "CounterPassedThreshold"
      Description: This value defines the event-specific limit that indicates the "passed" counter status.
      Type: int8_t
     Name: "CounterDecrementStepSize"
      Description: This value shall be taken to decrement the internal debounce counter, if a PREPASSED is reported.
      Type: uint8_t
     Name: "CounterJumpDown"
      Description: This value activates or deactivates the counter jump-down behavior.
      Type: bool
     Name: "CounterJumpDownValue"
      Description: This value represents the initial value of the internal debounce counter if the counting direction changes from incrementing to decrementing.
      Type: int8_t
     Name: "CounterJumpUp"
      Description: This value activates or deactivates the counter jump-up behavior.
      Type: bool
     Name: "CounterJumpUpValue"
      Description: This value represents the initial value of the internal debounce counter if the counting direction changes from decrementing to incrementing.
      Type: int8_t

    Children: None


DebounceStrategy -- TimerBased
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. code-block:: none

   Node < DebounceStrategy >
    Attributes:
     Name: "Type"
      Value: "TimerBased"
      Description: Counter based Debounce Strategy
      Type: std::string

   Children: None
