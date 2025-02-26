------------------
<NM-INSTANTIATION>
------------------

.. list-table::
   :widths: auto
   :header-rows: 1

   * - ARXML element
     - DSL node
     - JSON container
     - Load method
   * - `<MACHINE><MODULE-INSTANTIATIONS><NM-INSTANTIATION> <https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/configuration-generator?path=/configuration/class1_qemu_qnx_ar-21-11/MachineManifest/prp_type1_MachineManifest.arxml&version=GT4.2.6&line=36&lineEnd=36&lineStartColumn=21&lineEndColumn=39&lineStyle=plain&_a=contents>`_
     - `NmInstantiation <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/studioartifacts/dsls/ar-21-11/STM.ecucfgdsl&version=GT11.3.0&line=87&lineEnd=87&lineStartColumn=13&lineEndColumn=28&lineStyle=plain&_a=contents>`_
     - "Machine":"networkManagement" in `stm__prp_class1_SWCL_flatcfg.json <https://platformara.jfrog.io/ui/repos/tree/ViewSource/vrte-rbdn-conan-snapshots-local/vrte-ci/flatcfg-configuration/4.2.4/stable/20a2daf1148cdda6e58aae25844d7507/package/1ccb9a670d6ef5d3d387421fe37ee4d21846680b/d1dc50d2bab007fa08d90a120080e11c/conan_package.tgz/_gen/prp_class1_swcl/stm__prp_class1_SWCL_flatcfg.json>`_
     - `loadMachineInfo <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/src/bosch/vrte/stm/ecucfg/configmanagerproject.cpp&version=GT11.3.0&line=487&lineEnd=487&lineStartColumn=29&lineEndColumn=44&lineStyle=plain&_a=contents>`_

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

    <NM-INSTANTIATION>
      <SHORT-NAME>NM_Instantiation_PN1</SHORT-NAME>
      <ADMIN-DATA>
        <SDGS>
          <SDG GID="NM-Config">
            <SDG GID="SERVICE-INSTANCE-ID-TO-NM-NETWORK-HANDLE-MAPPING">
              <SD GID="InstanceID">60000</SD>
              <SDX-REF DEST="NM-NETWORK-HANDLE">/RB/VRTE/Machines/FlexibleSafety/NM_Instantiation_PN1/NM_NetworkHandle_PN1</SDX-REF>
            </SDG>
          </SDG>
        </SDGS>
      </ADMIN-DATA>
      <NETWORK-HANDLES>
        <NM-NETWORK-HANDLE>
          <SHORT-NAME>NM_NetworkHandle_PN1</SHORT-NAME>
          <VLAN-REFS>
            <VLAN-REF DEST="ETHERNET-COMMUNICATION-CONNECTOR">/RB/VRTE/MachineDesign/FlexibleSafety_MD/FlexibleSafety_ECC</VLAN-REF>
          </VLAN-REFS>
        </NM-NETWORK-HANDLE>
      </NETWORK-HANDLES>
    </NM-INSTANTIATION>

.. list-table::
   :widths: auto
   :header-rows: 1

   * - Value
     - Configuration item
     - Measuring unit
     - Safety relevant
     - Description
   * - 60000
     - InstanceID
     - 
     - no
     - Unique instance identifier
   * - /RB/VRTE/Machines/FlexibleSafety/NM_Instantiation_PN1/NM_NetworkHandle_PN1
     - Network handle
     - 
     - no
     - Reference to a specific NM communication channel.
   * - FlexibleSafety_ECC
     - VLans
     - 
     - no
     - Associating a VLAN reference with a specific Ethernet communication connector where the reference itself is identified by the path.
