##############################
Interface Application (IfAppl)
##############################

.. sw_comp:: Interface Application
   :id: SC_BOSCH_VRTE_SAF_IFAPPL
   :status: accepted

   The software component 'interface application' manages the Supervised Entity Interfaces of the Adaptive Autosar Module
   Platform Health Management. It provides basic data structures for writing checkpoints to an IPC channel, as
   well as the reader class for the daemon interface side. The writing to IPC from application interface is handled in :need:`SC_ARA_PHM_LIB`.

   .. uml:: ifappl.puml

   **Provided Interface**:

   - :cpp:class:`bosch::vrte::saf::ifappl::CheckpointObserver`
   - :cpp:class:`bosch::vrte::saf::ifappl::SupervisedEntityIfDaemon`
   - :ref:`bosch::vrte::saf::ifappl::"DataStructures"<ifappl-detail-design-data-structures>`

   **Detailed Design**:

   - :cpp:class:`bosch::vrte::saf::ifappl::CheckpointObserver`
   - :cpp:class:`bosch::vrte::saf::ifappl::SupervisedEntityIfDaemon`
   - :ref:`bosch::vrte::saf::ifappl::"DataStructures"<ifappl-detail-design-data-structures>`

   **Details**:

   **Dynamic View**:

   .. _seq-construct-supervised-entity-interface:

   Construct Supervised Entity Interface
   =====================================

   .. uml:: seq-construct-supervised-entity.puml

   .. _seq-activate-supervised-entity-interface:

   Activate Supervised Entity Interface
   ====================================

   .. uml:: seq-activate-supervised-entity.puml

   .. _seq-read-supervised-entity-interface:

   Read Supervised Entity Interface
   ================================

   .. uml:: seq-read-supervised-entity.puml

   .. uml:: states-read-supervised-entity.puml

   - :ref:`Update Checkpoint Data<seq-supervisions-checkpoint-update>`.

***************************
Design Decisions
***************************

.. des_dec:: CheckpointTimestamps
   :id: DD_CHECKPOINT_TIMESTAMPS
   :status: verified
   :relates_to: SC_BOSCH_VRTE_SAF_IFAPPL

   In order to determine if a checkpoint is relevant for the alive reference cycle of a alive supervision
   a timestamp is acquired and transferred to the PHM daemon, when reporting a checkpoint. This way the alive
   supervision is able to decide if the checkpoint need to be counted in for the expected Min / Max Margin check.

   In order to determine if a checkpoint is inside the Min/MaxDeadline of a deadline supervision
   a timestamp is acquired and transferred to the PHM daemon, when reporting a checkpoint.

   In order to determine the order of checkpoints across supervised entities (deadline and logical supervision)
   a timestamp is acquired and transferred to the PHM daemon, when reporting a checkpoint.

   .. verify:: CheckpointTimestamps VC
      :id: VC_DD_CHECKPOINT_TIMESTAMPS
      :status: accepted

      For every reported checkpoint by the application a timestamp value shall be available in the daemon.


.. des_dec:: ObserverPatternChain
   :id: DD_OBSERVER_PATTERN_CHAIN
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_IFAPPL, SC_BOSCH_VRTE_SAF_SUPERVISION

   For the supervised entity interface a small chain of the observer pattern is used to forward
   the information to a Supervision (e.g. Deadline, Alive, Logical).
   The SupervisedEntityIfDaemon is forwarding new data (checkpoints) to the relevant CheckpointObserver
   (each checkpoint ID will lead to a CheckpointObserver object).

   This is the first part where some principles of the observer pattern is applied.

   - Observable: Supervised Entity Interface
   - Observer: Checkpoint
   - Pattern deviation: Not all observers are informed the filtering is happening on Supervised Entity Interface side (checkpoint ID based).

   The second part of the chain is from CheckpointObserver to Supervision:

   - Observable: CheckpointObserver
   - Observer: Supervision (e.g. Deadline, Alive, Logical)

   The CheckpointObserver acts as a information distributor, it only temporarily holds information (timestamp)
   and updates every supervision which was attached to the checkpoint.

   .. verify:: ObserverPatternChain VC
      :id: VC_DD_OBSERVER_PATTERN_CHAIN
      :status: accepted

      If new data was received for a checkpoint all attached observers (Supervisions) shall be informed about and update via updateData() method.
      The Supervisions are able to query the following information:

      - Timestamp value
      - Data loss occurred

.. des_dec:: SupervisedEntityBuffers
   :id: DD_SUPERVISED_ENTITY_BUFFERS
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_IFAPPL

   An application process is allowed to run faster than the PHM daemon process.
   A process may have multiple Supervised Entities containing multiple checkpoints.
   These checkpoints can be used in different supervisions types, which can have different calculation cycles (e.g. alive supervision).

   In order to ease the handling of the checkpoints the following things are done:

   - Collect checkpoints per supervised entity instance in an ipc buffer.

   This shall simplify:

   - 'Clearing' of supervised entity instance buffer per phm daemon cycle (i.e. reading and removing checkpoints from the buffer).

   .. warning::
      Currently the calculation for scaling the ringbuffer sizes is not available and a fixed sizes are used!

   .. verify:: Buffers SupervisedEntity VC
      :id: VC_DD_SUPERVISED_ENTITY_BUFFERS
      :status: accepted

      #. Construct a SupervisedEntity interface with a given ring buffer size (e.g. 100)
      #. Report a few checkpoints to fill parts of the buffer (e.g. 10)
      #. Fetch reported checkpoints on Daemon side
      #. Report so many checkpoints that the buffer overflows (e.g. 101)

      Expectation is that all checkpoints can be received if <= size checkpoints are reported.

.. des_dec:: SynchronisationTimestamp
   :id: DD_SYNC_TIMESTAMP
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_IFAPPL

   A PHM daemon synchronization timestamp is used to synchronize all interface instances to one common point.
   Otherwise the interfaces which are not actively worked on might still receive updates from the applications
   in a multicore scenario, this would lead to desynchronization which can e.g. get critical for logical supervisions.

   .. verify:: SynchronisationTimestamp VC
      :id: VC_DD_SYNC_TIMESTAMP
      :status: accepted

      #. Report checkpoints (first set e.g. 10 checkpoints)
      #. sleep(100ms)
      #. Report checkpoints (second set e.g. 10 checkpoints)
      #. Fetch reported checkpoints on Daemon side with manipulated sync timestamp -100ms
      #. Expectation: only the first set of checkpoints is received
      #. Fetch reported checkpoints on Daemon side (no sync timestamp manipulation)
      #. Expectation: second set of checkpoints are received

.. des_dec:: Reading of interface depending on Process state
   :id: DD_INTERFACE_APPLICATON_READ_ON_PROCESS_STATE
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_IFAPPL

   Reading of Supervised Entity Interfaces depending on the process state allows for simplification within the
   Supervisions, since checkpoints will only be forwarded if a process is in initialization or running state.
   This means the Supervisions will already be in the correct in/active state depending on the configured Supervision
   Mode. When the respective process reached exit state the interface buffer will be cleared once.

.. des_dec:: Supervisions move to expired state after ring buffer overflow.
   :id: DD_RING_BUFFER_OVERFLOW
   :status: verified
   :relates_to: SC_BOSCH_VRTE_SAF_IFAPPL

   If the number of checkpoints reported within a single deamon cycle is more than the ring buffer size, supervisions
   shall move to the expired state and remains in the same state even after the application process restart.

   .. verify:: Supervisions move to expired state after ring buffer overflow
      :id: VC_DD_RING_BUFFER_OVERFLOW

      Binary test:

      #. Ensure that at least one supervision is configured.
      #. Ensure PHM is running without any supervision failures.
      #. Verify if supervision moved to Expired after the ring buffer overflow.
      #. Validate the supervision is in the expired state after the process restart.

.. des_dec:: Errors reading from IPC shall be treated the same as ring buffer overflow
   :id: DD_ERROR_READING_IPC
   :status: verified
   :relates_to: SC_BOSCH_VRTE_SAF_IFAPPL

   If ifappl fails to read from (a successfully opened) IPC channel or fails to remove a consumed element from ipc,
   ifappl shall push data loss event to affected supervisions (same error reaction as for ring buffer overflow).

   .. verify:: Errors reading from IPC shall be treated the same as ring buffer overflow
      :id: VC_DD_ERROR_READING_IPC

      Unit test:

      #. Ensure that at least one observer is configured.
      #. Make ipc connection corrupt such that reading/writing fails.
      #. Verify that data loss event is pushed to observers.

      Note: This IPC error can only be achieved with mocking the IPC connection

*****************
Improvement Ideas
*****************

#. One shared memory per process

   Create only 1 shared memory per process and add a mapping table to find the ringbuffer for a dedicated Supervised
   Entity Interface. This would eliminate PHM configuration loading on application side. Shared memory can be found
   simply via process identifier.

   .. uml::

      start
      partition "SupervisedEntity Constructor" {
         :Get process identifier.;
         :Connect to process specific shared memory.;
         :Find matching instance specifier
         (mapping information stored
         within shared memory).;
      }
      partition "SupervisedEntity" {
         :Direct checkpoints to instance specifier
         specific ring buffer.;
      }
      partition "SupervisedEntity Destructor" {
         :Unregister SupervisedEntity instance.;
         if (last instance?) then (yes)
            :Unmap and disconnect shared memory.;
         else (no)
         endif
      }
      stop

   It may require usage of ara::core::initialize / deinitialize, depending on mmap behaviour. Shared memory only
   need to be mapped once.

***************************
Satisfies Requirements
***************************

.. needtable::
   :filter: type == "sw_req" and "SC_BOSCH_VRTE_SAF_IFAPPL" in satisfied_by
   :style: table
   :columns: id;content

***************************
Tested by
***************************

.. needtable::
   :filter: type == "test_spec" and "SC_BOSCH_VRTE_SAF_IFAPPL" in tests
   :style: table
   :columns: id;status
