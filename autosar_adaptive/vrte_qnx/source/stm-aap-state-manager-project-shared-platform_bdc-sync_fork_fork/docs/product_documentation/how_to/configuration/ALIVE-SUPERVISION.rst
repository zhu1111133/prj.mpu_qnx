-------------------
<ALIVE-SUPERVISION>
-------------------

The configuration element belongs to the :need:`CFG_STM_`.

.. list-table::
   :widths: auto
   :header-rows: 1

   * - ARXML element
     - DSL node
     - JSON container
     - Load method
   * - `<ALIVE-SUPERVISION> <https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/configuration-generator?path=/configuration/class1_qemu_qnx_ar-21-11/saf-aap-platform-health-management/PlatformHealthManagementContribution_demoApps.arxml&version=GT4.2.6&line=95&lineEnd=95&lineStartColumn=15&lineEndColumn=35&lineStyle=plain&_a=contents>`_
     - `AliveSupervision <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/studioartifacts/dsls/ar-21-11/STM.ecucfgdsl&version=GT11.3.0&line=219&lineEnd=219&lineStartColumn=7&lineEndColumn=23&lineStyle=plain&_a=contents>`_
     - "AliveSupervision" in `stm__prp_class1_SWCL_flatcfg.json <https://platformara.jfrog.io/ui/repos/tree/ViewSource/vrte-rbdn-conan-snapshots-local/vrte-ci/flatcfg-configuration/4.2.4/stable/20a2daf1148cdda6e58aae25844d7507/package/1ccb9a670d6ef5d3d387421fe37ee4d21846680b/d1dc50d2bab007fa08d90a120080e11c/conan_package.tgz/_gen/prp_class1_swcl/stm__prp_class1_SWCL_flatcfg.json>`_
     - `loadAliveSupervision <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/src/bosch/vrte/stm/ecucfg/configmanagerproject.cpp&version=GT11.3.0&line=588&lineEnd=588&lineStartColumn=29&lineEndColumn=49&lineStyle=plain&_a=contents>`_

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

ARXML file = **PlatformHealthManagementContribution_demoApps.arxml**

.. code::

    <ALIVE-SUPERVISIONS>
      <ALIVE-SUPERVISION>
        <SHORT-NAME>AliveSupervision_se0_stm_main_Prototype0</SHORT-NAME>
        <ALIVE-REFERENCE-CYCLE>0.5</ALIVE-REFERENCE-CYCLE>
        <CHECKPOINT-REF DEST="SUPERVISION-CHECKPOINT">/PlatformHealthManagementContribution_demoApps/PlatformHealthManagementContribution/SupervisionCheckpoint_se0_stm_main_alive</CHECKPOINT-REF>
        <EXPECTED-ALIVE-INDICATIONS>2</EXPECTED-ALIVE-INDICATIONS>
        <FAILED-REFERENCE-CYCLES-TOLERANCE>2</FAILED-REFERENCE-CYCLES-TOLERANCE>
        <MAX-MARGIN>0</MAX-MARGIN>
        <MIN-MARGIN>1</MIN-MARGIN>
      </ALIVE-SUPERVISION>
    </ALIVE-SUPERVISIONS>

.. list-table::
   :widths: auto
   :header-rows: 1

   * - Value
     - Configuration item
     - Measuring unit
     - Safety relevant
     - Description
   * - 0.5
     - Alive Reference Cycle
     - seconds
     - yes
     - Alive Reference Cycle
   * - 2
     - Expected Alive Indications
     - integer value non-dimensional
     - yes
     - Expected Alive Indications
   * - 2
     - Failed Reference Cycles Tolerance
     - integer value non-dimensional
     - yes
     - Failed Reference Cycles Tolerance
   * - 0
     - Min-Margin
     - 
     - yes
     - Min-Margin
   * - 1
     - Max-Margin
     - 
     - yes
     - Max-Margin
   * - 
     - 
     - 
     - 
     - | With this configuration the STM must report 1 or 2 "alive" checkpoints
       | to the PHM each 500 ms and is allowed to miss to report an "alive"
       | checkpoint over 2 cycles (up to 1499 ms) before the PHM detects a failure.
