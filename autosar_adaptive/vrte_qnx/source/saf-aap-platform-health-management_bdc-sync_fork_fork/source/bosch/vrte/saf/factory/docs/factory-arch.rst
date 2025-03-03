#################################
Factory
#################################

.. sw_comp:: Factory
   :id: SC_BOSCH_VRTE_SAF_FACTORY
   :status: accepted

   The 'factory' Software Component is responsible for creation of products (worker class instances, machine configuration) depending from a
   project defined configuration in flatbuffer format.

   The main design pattern for the 'factory' is the Abstract Factory pattern. The long term intend for
   the 'factory' is to support dynamic loading of project defined Adaptive Autosar versions. If required the pattern
   is even flexible enough to support different Adaptive Autosar version within one executable, by switching the
   concrete factory. The drawback in case of changing products is accepted (affecting all concrete factories).
   In addition the pattern supports switching of the configuration format.

   The Builder pattern is discarded as it is expected that stable products need to be created.
   The Prototype pattern is discarded as the products don't need to be cloned, since every product
   is defined by a configuration file, which is generated from the Adaptive Autosar Manifest config of the project.

   .. uml:: factory.puml

   **Provided Interface**:

   - :cpp:class:`bosch::vrte::saf::factory::IPhmFactory`
   - :cpp:class:`bosch::vrte::saf::factory::FlatCfgFactory`
   - :cpp:class:`bosch::vrte::saf::factory::MachineConfigFactory`

   **Required Interface (Ext.)**:

   - flatcfg::FlatCfg
   - bosch::vrte::PHMFlatBuffer::PHMEcuCfg (generated code)
   - bosch::vrte::PHMFlatBuffer::PHMCOREEcuCfg (generated code)

   **Detailed Design**:

   - :cpp:class:`bosch::vrte::saf::factory::IPhmFactory`
   - :cpp:class:`bosch::vrte::saf::factory::FlatCfgFactory`
   - :cpp:class:`bosch::vrte::saf::factory::StaticConfig`
   - :cpp:class:`bosch::vrte::saf::factory::MachineConfigFactory`

   .. _factory-init-machine-cfg:

   Initialize Machine Config Factory
   """""""""""""""""""""""""""""""""
   .. uml:: machine-config-init-flatcfg.puml

   .. _factory-init-flatcfg:

   Initialize FlatCfg Factory
   """"""""""""""""""""""""""
   .. uml:: factory-init-flatcfg.puml

   .. _seq-construct-workers-process-state:

   Construct ProcessStates
   =======================

   .. uml:: seq-phm-daemon-flatcfg-construct-workers-process-state.puml

   .. _seq-construct-workers-ipc-server:

   Construct IpcServer
   =======================

   .. uml:: seq-phm-daemon-flatcfg-construct-workers-ipc-server.puml

   .. _seq-construct-workers-supervised-entity-if:

   Construct Supervised Entity Interface
   =====================================

   .. uml:: seq-phm-daemon-flatcfg-construct-workers-supervised-entity-if.puml

   .. _seq-construct-workers-checkpoints:

   Construct Supervision Checkpoint
   ================================

   .. uml:: seq-phm-daemon-flatcfg-construct-workers-checkpoints.puml

   .. _seq-construct-workers-alive:

   Construct Alive Supervisions
   ============================

   .. uml:: seq-phm-daemon-flatcfg-construct-workers-alive.puml

   .. _seq-construct-workers-logical:

   Construct Logical Supervisions
   ==============================

   .. uml:: seq-phm-daemon-flatcfg-construct-workers-logical.puml

   .. _seq-construct-workers-deadline:

   Construct Deadline Supervisions
   ===============================

   .. uml:: seq-phm-daemon-flatcfg-construct-workers-deadline.puml

   .. _seq-construct-workers-local:

   Construct Local Supervisions
   ===============================

   .. uml:: seq-phm-daemon-flatcfg-construct-workers-local.puml

   .. _seq-construct-workers-global:

   Construct Global Supervisions
   ===============================

   .. uml:: seq-phm-daemon-flatcfg-construct-workers-global.puml

   .. _seq-construct-workers-recovery-notification:

   Construct Recovery Notification
   ===============================

   .. uml:: seq-phm-daemon-flatcfg-construct-workers-recovery-notification.puml


***************************
Design Decisions
***************************

.. des_dec:: CheckpointsAcrossMultipleSupervisedEntities
   :id: DD_CHECKPOINT_ACROSS_SE
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_FACTORY

   The Factory SwComponent shall support supervision of checkpoints across multiple supervised entities.

   .. note::

      The configuration tooling (Adaptive Studio) currently doesn't support supervisions across supervised entities.

   .. verify:: CheckpointsAcrossMultipleSupervisedEntities VC
      :id: VC_DD_CHECKPOINT_ACROSS_SE
      :status: accepted

      Configure a deadline supervisions with source and target checkpoint from different supervised entity interfaces.
      Expectation: Corresponding deadline supervision can be successfully constructed.

.. des_dec:: DeadlineSupervisionCfgLoading
   :id: DD_DEADLINE_CONFIG_LOAD
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_FACTORY

   Deadline supervision mechanism uses two checkpoints which are reported by the supervised entities - Source
   checkpoint and Target checkpoint. In order to perform deadline supervision on a supervised entity,
   it is required that PHM reads the source and target checkpoint information from the configuration of
   the supervised entity along with the configured maximum/minimum deadline time values. The factory SwComponent
   loads all of these configuration parameters in PHM.

   The configured source and target checkpoint IDs are used by PHM to identify the deadline supervision parameters
   to be used for the evaluation, when a checkpoint is reported by the supervised entity.

   .. verify:: DeadlineSupervisionCfgLoading VC
      :id: VC_DD_DEADLINE_CONFIG_LOAD
      :status: accepted

      Create a configure file (e.g. EcuCfg) with configured deadline supervisions, checkpoints,
      supervised entity interfaces. Call the corresponding create methods of the factory in the required order.
      Expectation: All configured deadline supervisions are constructed as supervision::Deadline class object.

.. des_dec:: FactorySafeState
   :id: DD_FACTORY_SAFE_STATE
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_FACTORY

   During loading of configuration to construct the required worker objects, if a part of the configuration
   or whole configuration is found to be invalid, or if a part of the configuration could not be loaded,
   the corresponding worker objects shall not be constructed by the factory SwComponent.

   Rationale: If a part of the configuration is invalid/could not be loaded, full safety (ASIL) functionality
   can no longer be guaranteed and system impact is unknown. In such a case the caller of the factory methods
   should trigger a transition into a safe state which is project specific. Therefore, it doesn't make sense
   to continue the construction of the workers and all the partly constructed workers will be destroyed.

   .. verify:: FactorySafeState VC
      :id: VC_DD_FACTORY_SAFE_STATE
      :status: accepted

      Manipulate a configuration file (e.g. EcuCfg) and call the factory methods in the required order.
      Expectation: All class objects are created until a faulty element is reached e.g. fault in local supervision.

      - Interfaces (IPC + Interface) can be constructed
      - Checkpoints can be constructed
      - Checkpoint based Supervisions (Alive, Deadline, Logical) can be constructed
      - No local supervision objects (construction abort)

.. des_dec:: OptionalMachineConfiguration
   :id: DD_OPTIONAL_MACHINE_CONFIGURATION
   :status: verified
   :relates_to: SC_BOSCH_VRTE_SAF_FACTORY
   :tags: functional

   The Machine Configuration is optional and factory will use default values for all configuration options if no machine configuration is present.

   Rationale: A configuration with only standardized ARXMLs (no SDG definitions) should be sufficient to use PHM.

   .. verify:: OptionalMachineConfiguration VC
      :id: VC_DD_OPTIONAL_MACHINE_CONFIGURATION
      :status: accepted

      #. Instantiate factory component without a machine configuration
      #. Verify that default values are used for all machine configuration settings (periodicity, buffer sizes, etc.)

.. des_dec:: IPC permissions
   :id: DD_IPC_PERMISSION
   :status: verified
   :relates_to: SC_BOSCH_VRTE_SAF_FACTORY
   :tags: functional

   The factory shall create IPC channels for communication btw. phm daemon and applications with permission 0460 (owner read, group read/write).

   Rationale: Phm daemon needs read permission (phm is the owner of the file), while applications need 
   write permissions (applications will be started in the same group as phm daemon).
   Application requires read permission as well to connect to the shared memory.

   .. verify:: IPC permissions VC
      :id: VC_DD_IPC_PERMISSION
      :status: accepted

      UT:

      #. Verify factory is setting correct permission when calling IpcServer::init method

***************************
Satisfies Requirements
***************************

.. needtable::
   :filter: type == "sw_req" and "SC_BOSCH_VRTE_SAF_FACTORY" in satisfied_by
   :style: table
   :columns: id;content

***************************
Tested by
***************************

.. needtable::
   :filter: type == "test_spec" and "SC_BOSCH_VRTE_SAF_FACTORY" in tests
   :style: table
   :columns: id;status
