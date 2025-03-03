.. _generic_module_instantiation_config:

------------------------------
<GENERIC-MODULE-INSTANTIATION>
------------------------------

.. list-table::
   :widths: auto
   :header-rows: 1

   * - ARXML element
     - DSL node
     - JSON container
     - Load method
   * - `<MACHINE><MODULE-INSTANTIATIONS><GENERIC-MODULE-INSTANTIATION> <https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/configuration-generator?path=/configuration/class1_qemu_qnx_ar-21-11/MachineManifest/prp_type1_MachineManifest.arxml&version=GT4.2.6&line=1040&lineEnd=1040&lineStartColumn=21&lineEndColumn=51&lineStyle=plain&_a=contents>`_
     - `GenericModuleInstantiation <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/studioartifacts/dsls/ar-21-11/STM.ecucfgdsl&version=GT11.3.0&line=92&lineEnd=92&lineStartColumn=7&lineEndColumn=33&lineStyle=plain&_a=contents>`_
     - "Machine":"stmConfigManagement" in `stm__prp_class1_SWCL_flatcfg.json <https://platformara.jfrog.io/ui/repos/tree/ViewSource/vrte-rbdn-conan-snapshots-local/vrte-ci/flatcfg-configuration/4.2.4/stable/20a2daf1148cdda6e58aae25844d7507/package/1ccb9a670d6ef5d3d387421fe37ee4d21846680b/d1dc50d2bab007fa08d90a120080e11c/conan_package.tgz/_gen/prp_class1_swcl/stm__prp_class1_SWCL_flatcfg.json>`_
     - `loadConfigurationList <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/src/bosch/vrte/stm/ecucfg/configmanagerproject.cpp&version=GT11.3.0&line=186&lineEnd=186&lineStartColumn=29&lineEndColumn=50&lineStyle=plain&_a=contents>`_

.. list-table:: Package versions for above used links
   :widths: auto
   :header-rows: 1

   * - Package
     - Version
   * - MachineManifest
     - 4.2.6 (to be updated)
   * - flatcfg-configuration
     - 4.2.4 (to be updated)
   * - stm-project-daemon
     - 12.*

ARXML file = **prp_type1_MachineManifest.arxml**

.. code::

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation_PrpClass1</SHORT-NAME>
        <ADMIN-DATA>
            <SDGS>
              <SDG GID="STM">
                  <SD GID="shutdownPreventionTimeout">21600</SD>
                  <SD GID="afterRunTimer">600</SD>
                  <SD GID="fgmResponseTimeoutDuration">60</SD>
                  <SD GID="cmResponseTimeoutDuration">130</SD>
                  <SD GID="prepareshutdownToShutdownTimeoutDuration">60</SD>
                  <SD GID="ecuresetResponseTimeoutDuration">10</SD>
                  <SD GID="eventLoopTimeout">10</SD>
                  <SD GID="rejectUpdateFGList">MachineFG;PlatformFG</SD>
                  <SD GID="startupTimeout">30</SD>
                  <SD GID="safeMemoryInMB">256</SD>
                  <SD GID="actionListTimeout">300</SD>
              </SDG>
            </SDGS>
        </ADMIN-DATA>
    </GENERIC-MODULE-INSTANTIATION>

.. list-table::
   :widths: auto
   :header-rows: 1

   * - Value
     - Configuration item
     - Measuring unit
     - Safety relevant
     - Description
   * - 21600
     - shutdownPreventionTimeout
     - seconds
     - yes
     - Maximum time to prevent a shutdown after an update has started.
   * - 600
     - afterRunTimer
     - seconds
     - no
     - Timeout for the transition from state RUN to PREPARE_SHUTDOWN.
   * - 60
     - fgmResponseTimeoutDuration
     - seconds
     - yes
     - Timeout for Function Group state change requests.
   * - 130
     - cmResponseTimeoutDuration
     - seconds
     - no
     - Timeout for component state change requests (legacy - as component manager is deactivated).
   * - 60
     - prepareshutdownToShutdownTimeoutDuration
     - seconds
     - no
     - Timeout for the transition from state PREPARE_SHUTDOWN to SHUTDOWN.
   * - 10
     - ecuresetResponseTimeoutDuration
     - seconds
     - yes
     - Timeout for EcuReset request sent by the DIAG.
   * - 10
     - eventLoopTimeout
     - seconds
     - yes
     - Maximum amount of time to try/retry to push an event into the queue of an event-loop until the event is dropped (loss of information).
   * - MachineFG;PlatformFG
     - rejectUpdateFGList
     - string
     - yes
     - List of FGs separated by a ";" character which are prevented from an update. 
   * - 30
     - startupTimeout
     - seconds
     - no
     - Duration to wait for responses EV_SMM_SM_STARTUP_FINISHED in case a persisted update state was read at startup.
   * - 256
     - safeMemoryInMB
     - megabytes
     - yes
     - Size of available pre-allocated memory that must be used instead of normal heap allocations after "kRunning" is reported to the ExM
   * - 300
     - actionListTimeout
     - seconds
     - yes
     - Timeout for an ActionList processed during a StateMachineState transition.
