-----------
<NM-CONFIG>
-----------

.. list-table::
   :widths: auto
   :header-rows: 1

   * - ARXML element
     - DSL node
     - JSON container
     - Load method
   * - `<NM-CONFIG> <https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/configuration-generator?path=/configuration/class1_qemu_qnx_ar-21-11/MachineManifest/prp_type1_MachineManifest.arxml&version=GT4.2.6&line=1602&lineEnd=1602&lineStartColumn=17&lineEndColumn=36&lineStyle=plain&_a=contents>`_
     - `NmConfig <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/studioartifacts/dsls/ar-21-11/STM.ecucfgdsl&version=GT11.3.0&line=206&lineEnd=206&lineStartColumn=7&lineEndColumn=15&lineStyle=plain&_a=contents>`_
     - "NmConfig" in `stm__prp_class1_SWCL_flatcfg.json <https://platformara.jfrog.io/ui/repos/tree/ViewSource/vrte-rbdn-conan-snapshots-local/vrte-ci/flatcfg-configuration/4.2.4/stable/20a2daf1148cdda6e58aae25844d7507/package/1ccb9a670d6ef5d3d387421fe37ee4d21846680b/d1dc50d2bab007fa08d90a120080e11c/conan_package.tgz/_gen/prp_class1_swcl/stm__prp_class1_SWCL_flatcfg.json>`_
     - Not related load method found in `CConfigManagerProject <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/src/bosch/vrte/stm/ecucfg/configmanagerproject.cpp&version=GT11.3.0&line=36&lineEnd=36&lineStartColumn=1&lineEndColumn=45&lineStyle=plain&_a=contents>`_ class.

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

    <NM-CONFIG UUID="">
      <SHORT-NAME>NM_config_MA1</SHORT-NAME>
      <NM-CLUSTERS>
        <UDP-NM-CLUSTER>
          <SHORT-NAME>UDP_NmCluster_MA1</SHORT-NAME>
          <NM-NODES>
            <UDP-NM-NODE S="">
              <SHORT-NAME>UDP_MN_Node1</SHORT-NAME>
              <CATEGORY></CATEGORY>
              <MACHINE-REF DEST="MACHINE-DESIGN">/RB/VRTE/MachineDesign/FlexibleSafety_MD</MACHINE-REF>
              <NM-COORDINATOR-ROLE>ACTIVE</NM-COORDINATOR-ROLE>
              <COMMUNICATION-CONNECTOR-REF DEST="ETHERNET-COMMUNICATION-CONNECTOR">/RB/VRTE/MachineDesign/FlexibleSafety_MD/FlexibleSafety_ECC</COMMUNICATION-CONNECTOR-REF>
            </UDP-NM-NODE>
          </NM-NODES>
          <NETWORK-CONFIGURATION S="">
            <IPV-4-MULTICAST-IP-ADDRESS></IPV-4-MULTICAST-IP-ADDRESS>
            <IPV-6-MULTICAST-IP-ADDRESS></IPV-6-MULTICAST-IP-ADDRESS>
          </NETWORK-CONFIGURATION>
        </UDP-NM-CLUSTER>
      </NM-CLUSTERS>
    </NM-CONFIG>

.. list-table::
   :widths: auto
   :header-rows: 1

   * - Value
     - Configuration item
     - Measuring unit
     - Safety relevant
     - Description
   * - 
     - <NM-NODES>: Contains information about NM nodes within the cluster.
     - 
     - no
     - <NETWORK-CONFIGURATION S="">: Contains network configuration details.
