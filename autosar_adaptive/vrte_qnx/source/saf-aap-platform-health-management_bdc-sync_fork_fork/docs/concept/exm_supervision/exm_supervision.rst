###############
EXM Supervision
###############

****
Goal
****

Enable the user to configure a PHM supervision of the EXM process in a similar way as any other process (e.g. STM, application).
All elementary supervision types shall be supported for EXM process (Alive-, Deadline- and Logical supervision).
Omit configurations elements that are not required for the EXM process.

Keep the functional impact on the EXM-PHM interface (exm-processstate-client-lib) and PHM process (rb-phmd) to a minimum.

***********
Assumptions
***********

#. System is booting with a initial watchdog timeout enabled.
#. EXM and PHM are two separate processes.
#. EXM process is starting the PHM process.
#. EXM process is never restarted/terminated while PHM process is running.
#. EXM process is using the :need:`PUB_ARA_PHM_SUPERVISEDENTITY` as any other process/application.
#. Adaptive Autosar TPS Manifest version R21-11 or R22-11 is used.
#. Adaptive Autosar Platform Health Management R21-11 or R22-11 is used.
#. Based upon Platform Health Management version 10.2.2.
#. TPS_MANI_01330 - Definition of machine Function Group (``MachineFG``).
#. All ``ModeDeclaration`` of the ``MachineFG`` (mandatory Function Group for PLATFORM_CORE) need to be configured for
   STM supervision.

    - Meaning the relevant ``SupervisionMode(s)`` are mandatory to be configured.
    - ``MachineFG.Startup`` is the Function Group State in which the EXM and STM configuration must be present
      (this mode will always be started by EXM process on initialization).

#. Adaptive Autosar TPS Manifest - Constraint for supervision mode based configuration

    .. code:: rst

        "If a Process survives a Function Group State change running (because the Process is defined
        to be running in two consecutive Function Group States), then it is important that the 
        configuration of the activeSupervision for the Supervised Entity Instances corresponding to 
        the Process is identical for the SupervisionModes that corresponds to the affected Function 
        Group States. This relations can not be formally expressed (because the possible Function 
        Group State transitions are not formalized) and therefore this restriction can not be defined
        as a constraint.
        A possible mitigation strategy is to define different Process arguments and therefore
        force a re-start of the Process, even if the Function Group States have been switched 
        consecutively."

        - Specification of Manifest AUTOSAR AP R22-11 - page 417-418

#. Supervision Mode dependent debouncing for Global Supervision (expired supervision tolerance) shall
   be supported

    - Debouncing feature is questionable as limited to OS, EXM, STM supervision in future Autosar versions.
      Sole purpose appears to be storing error cause for watchdog reaction which could be simplified in Autosar via a
      dedicated requirement. Current decision is to continue support it as functionality is already available and
      debouncing might be useful for other use-cases.

********
Approach
********

Configuration - Design
======================

The following design related configuration elements are required to define instanceSpecifier(s) to be used by the EXM executable.

.. uml:: config_design.puml

With this configuration the SupervisedEnity support .h and .cpp file can be generated using ``ARA Generators/Generate ara::phm API``, containing the
resulting instanceSpecifier.

- :download:`../../../tests/studioartifacts/testproject/Design/Executable_exm.arxml`
- :download:`../../../tests/studioartifacts/testproject/Design/InterfaceSupervisedEntity_exm.arxml`

Configuration - Deployment
==========================

The following deployment configuration elements are required to have a functional PHM supervision for the EXM process.

.. uml:: config_deployment.puml

Software Cluster configuration:

- :download:`../../../tests/studioartifacts/testproject/SoftwareClusterExmSupervisionExample/SoftwareClusterExmSupervisionExample.arxml`
- :download:`../../../tests/studioartifacts/testproject/SoftwareClusterExmSupervisionExample/ModeDeclaration0.arxml`
- :download:`../../../tests/studioartifacts/testproject/SoftwareClusterExmSupervisionExample/Process_exm.arxml`

PHM configuration:

- :download:`../../../tests/studioartifacts/testproject/SoftwareClusterExmSupervisionExample/PhmContribution0.arxml`

Implementation - Factory
========================

Construct all objects as usual:

- :cpp:class:`bosch::vrte::saf::ipc::IpcServer`
- :cpp:class:`bosch::vrte::saf::ifappl::SupervisedEntityIfDaemon`
- :cpp:class:`bosch::vrte::saf::ifappl::CheckpointObserver`
- :cpp:class:`bosch::vrte::saf::supervision::Alive`
- :cpp:class:`bosch::vrte::saf::supervision::Deadline`
- :cpp:class:`bosch::vrte::saf::supervision::Logical`
- :cpp:class:`bosch::vrte::saf::supervision::Local`
- :cpp:class:`bosch::vrte::saf::supervision::Global`
- :cpp:class:`bosch::vrte::saf::recovery::Notification`

Only exception is:

- :cpp:class:`bosch::vrte::saf::ifexm::ProcessState`

Construction does not need to acquire the EXM ID for the EXM process from ``ProcessDataBaseClient``, only the EXM ID
for ``MachineFG.Startup`` state is necessary. 
It is required to signal the GlobalSupervision a valid ModeDeclaration ID, in order to select the correct debouncing 
value configured for the ``MachineFG.Startup`` state, which is dependent on the ``SupervisionMode`` referencing it.

This specialized ``ProcessState`` class should still be connected to the ``ProcessStateReader``, since it is the
easiest way to distribute the information to the ``SoftwareClusterHandler`` of PLATFORM_CORE.
This way the ``SoftwareClusterHandler`` can be kept category (PLATFORM_CORE, PLATFORM or APPLICATION) agnostic and also
don't require tracking of the EXM specific ``ProcessState`` instance.

The EXM specific ``ProcessState`` instance can either be altered in the constructor to not use a EXM ID or provide a 
dummy value (e.g. -1 invalid EXM ID). The EXM ID is only required to forward information from the
``ProcessStateClient`` EXM library, which is not true for the EXM specific ``ProcessState`` instance.

.. note::
    The configuration is flexible and might have various different debouncing value for every mode of ``MachineFG``.

Implementation - Daemon / IfExm
===============================

The :cpp:class:`bosch::vrte::saf::ifexm::ProcessStateReader` should be extended to be aware of EXM specific ``ProcessState``
instances. In a second initialization method a timestamp can be forwarded to the EXM specific ``ProcessState`` instance,
which is then callable within the :cpp:class:`bosch::vrte::saf::daemon::PhmDaemon` startCyclicExec method in which kRunning is reported.

This way forwarding of ``ProcessState`` information is not altered, it only receives a second source in the 
``ProcessStateReader`` class. The default source is the EXM library ``ProcessStateClient``, only for the EXM specific ``ProcessState`` 
instance a second source is added, to enable the ``PhmDaemon`` to select the timestamp for activation.

Implementation - Configuration
==============================

#. Warn if there is NO Elementary Supervision of EXM / STM process for ModeDeclaration ``MachineFG.Startup``.
#. Warn if there is NO Elementary Supervision of EXM process in all ModeDeclarations of ``MachineFG``, except ``MachineFG.Off`` state.
#. ``TPS_MANI_01012 - Formal modeling of application startup behavior`` should be omitted for a EXM process.
   - vrte_fs ``VRTE_AS_161`` is currently demanding ``stateDependentStartupConfigs`` for the EXM process.
   - PHM EcuCfgDsl should not expect ``stateDependentStartupConfigs`` for the EXM process.

***********************
Resource considerations
***********************

#. EXM specific ``ProcessState`` is still connected to ``ProcessStateReader``.
    - Avoid tracking of EXM specific ``ProcessState`` instance in ``SoftwareClusterHandler``, which is generic for all
      categories.

***********************
Alternatives considered
***********************

#. Configuration of a dedicated EXM supervision disconnected from the TPS Manifest was discarded.
    - Not helpful for the user configuration is already complex enough.
    - Increased complexity in PHM process implementation, which local / global supervision to use?

***********
Limitations
***********

#. The EXM process need to wait for the kRunning signal from PHM process before constructing the :need:`PUB_ARA_PHM_SUPERVISEDENTITY`.
    - Note: This will cause heap allocation, typically :need:`PUB_ARA_PHM_SUPERVISEDENTITY` must be constructed during initialization of the process.
