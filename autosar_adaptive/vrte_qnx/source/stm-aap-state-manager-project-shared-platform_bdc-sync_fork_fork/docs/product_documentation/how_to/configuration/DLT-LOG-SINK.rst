--------------
<DLT-LOG-SINK>
--------------

.. list-table::
   :widths: auto
   :header-rows: 1

   * - ARXML element
     - DSL node
     - JSON container
     - Load method
   * - `<LOG-SINK-SINK> <https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/configuration-generator?path=/configuration/class1_qemu_qnx_ar-21-11/prpClass1_SWCluster.arxml&version=GT4.2.6&line=65&lineEnd=71&lineStartColumn=17&lineEndColumn=31&lineStyle=plain&_a=contents>`_
     - `DltLogSink <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/studioartifacts/dsls/ar-21-11/STM.ecucfgdsl&version=GT11.3.0&line=225&lineEnd=225&lineStartColumn=7&lineEndColumn=17&lineStyle=plain&_a=contents>`_
     - "DltLogSink" in `stm__prp_class1_SWCL_flatcfg.json <https://platformara.jfrog.io/ui/repos/tree/ViewSource/vrte-rbdn-conan-snapshots-local/vrte-ci/flatcfg-configuration/4.2.4/stable/20a2daf1148cdda6e58aae25844d7507/package/1ccb9a670d6ef5d3d387421fe37ee4d21846680b/d1dc50d2bab007fa08d90a120080e11c/conan_package.tgz/_gen/prp_class1_swcl/stm__prp_class1_SWCL_flatcfg.json>`_
     - `getStmLogLevel <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/src/bosch/vrte/stm/ecucfg/configmanagerproject.cpp&version=GT11.3.0&line=87&lineEnd=87&lineStartColumn=29&lineEndColumn=43&lineStyle=plain&_a=contents>`_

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

    <DLT-LOG-SINK>
      <SHORT-NAME>FlexibleSafety_LogAndTraceInstantiation_rb_stm_DLTLogChannel< /SHORT-NAME>
      <CATEGORY>DLT_LOGSINK_REMOTE</CATEGORY>
      <DEFAULT-LOG-THRESHOLD>INFO</DEFAULT-LOG-THRESHOLD>
      <NON-VERBOSE-MODE>false</NON-VERBOSE-MODE>
    </DLT-LOG-SINK>

.. list-table::
   :widths: auto
   :header-rows: 1

   * - Value
     - Configuration item
     - Measuring unit
     - Safety relevant
     - Description
   * - 4 = INFO
     - integer
     - 
     - no
     - Default DLT log level for STM
