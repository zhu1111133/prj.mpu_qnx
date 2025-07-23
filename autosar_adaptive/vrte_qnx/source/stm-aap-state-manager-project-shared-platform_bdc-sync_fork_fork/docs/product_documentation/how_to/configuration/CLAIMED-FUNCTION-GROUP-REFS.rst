-----------------------------
<CLAIMED-FUNCTION-GROUP-REFS>
-----------------------------

.. list-table::
   :widths: auto
   :header-rows: 1

   * - ARXML element
     - DSL node
     - JSON container
     - Load method
   * - `<CLAIMED-FUNCTION-GROUP-REFS> <https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/configuration-generator?path=/configuration/class1_qemu_qnx_ar-21-11/prpClass1_SWCluster.arxml&version=GT4.2.6&line=16&lineEnd=16&lineStartColumn=19&lineEndColumn=48&lineStyle=plain&_a=contents>`_
     - `FunctionGroup <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/studioartifacts/dsls/ar-21-11/STM.ecucfgdsl&version=GT11.3.0&line=27&lineEnd=27&lineStartColumn=7&lineEndColumn=20&lineStyle=plain&_a=contents>`_
     - "FunctionGroup" in `stm__prp_class1_SWCL_flatcfg.json <https://platformara.jfrog.io/ui/repos/tree/ViewSource/vrte-rbdn-conan-snapshots-local/vrte-ci/flatcfg-configuration/4.2.4/stable/20a2daf1148cdda6e58aae25844d7507/package/1ccb9a670d6ef5d3d387421fe37ee4d21846680b/d1dc50d2bab007fa08d90a120080e11c/conan_package.tgz/_gen/prp_class1_swcl/stm__prp_class1_SWCL_flatcfg.json>`_
     - `loadFGListInfo <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/src/bosch/vrte/stm/ecucfg/configmanagerproject.cpp&version=GT11.3.0&line=315&lineEnd=315&lineStartColumn=29&lineEndColumn=43&lineStyle=plain&_a=contents>`_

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

ARXML file = **prpClass1_SWCluster.arxml**

.. code::

    <CLAIMED-FUNCTION-GROUP-REFS>
      <CLAIMED-FUNCTION-GROUP-REF DEST="MODE-DECLARATION-GROUP-PROTOTYPE">/RB/VRTE/Machines/FlexibleSafetyFunctionGroupSet/MachineFG</CLAIMED-FUNCTION-GROUP-REF>
      <CLAIMED-FUNCTION-GROUP-REF DEST="MODE-DECLARATION-GROUP-PROTOTYPE">/RB/VRTE/Machines/FlexibleSafetyFunctionGroupSet/DefaultFG</CLAIMED-FUNCTION-GROUP-REF>
      <CLAIMED-FUNCTION-GROUP-REF DEST="MODE-DECLARATION-GROUP-PROTOTYPE">/RB/VRTE/Machines/FlexibleSafetyFunctionGroupSet/PlatformFG</CLAIMED-FUNCTION-GROUP-REF>
    </CLAIMED-FUNCTION-GROUP-REFS>

.. list-table::
   :widths: auto
   :header-rows: 1

   * - Value
     - Configuration item
     - Measuring unit
     - Safety relevant
     - Description
   * - MachineFG, DefaultFG, PlatformFG
     - Claimed Function Groups
     - 
     - yes
     - Function groups belonging to a software cluster - (currently XaaP has only one SWCL defined).
