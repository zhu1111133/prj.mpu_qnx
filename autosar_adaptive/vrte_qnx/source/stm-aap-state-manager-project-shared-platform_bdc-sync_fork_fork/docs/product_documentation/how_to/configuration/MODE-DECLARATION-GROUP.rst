------------------------
<MODE-DECLARATION-GROUP>
------------------------

.. list-table::
   :widths: auto
   :header-rows: 1

   * - ARXML element
     - DSL node
     - JSON container
     - Load method
   * - `<MODE-DECLARATION-GROUP> <https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/configuration-generator?path=/configuration/class1_qemu_qnx_ar-21-11/MachineStates.arxml&version=GT4.2.6&line=13&lineEnd=13&lineStartColumn=17&lineEndColumn=41&lineStyle=plain&_a=contents>`_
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

ARXML file = **MachineStates.arxml**

.. code::

    <MODE-DECLARATION-GROUP>
      <SHORT-NAME>DefaultFG</SHORT-NAME>
      <INITIAL-MODE-REF DEST="MODE-DECLARATION">/RB/VRTE/Mode_Declaration_Groups/DefaultFG/Off</INITIAL-MODE-REF>
      <MODE-DECLARATIONS>
        <MODE-DECLARATION>
          <SHORT-NAME>Off</SHORT-NAME>
        </MODE-DECLARATION>
        <MODE-DECLARATION>
          <SHORT-NAME>On</SHORT-NAME>
        </MODE-DECLARATION>
        <MODE-DECLARATION>
          <SHORT-NAME>Calibrate</SHORT-NAME>
        </MODE-DECLARATION>
        <MODE-DECLARATION>
          <SHORT-NAME>Verify</SHORT-NAME>
        </MODE-DECLARATION>
      </MODE-DECLARATIONS>
    </MODE-DECLARATION-GROUP>
    <MODE-DECLARATION-GROUP>
      <SHORT-NAME>MachineFG</SHORT-NAME>
      <INITIAL-MODE-REF DEST="MODE-DECLARATION">/RB/VRTE/Mode_Declaration_Groups/MachineFG/Startup</INITIAL-MODE-REF>
      <MODE-DECLARATIONS>
        <MODE-DECLARATION>
          <SHORT-NAME>Off</SHORT-NAME>
        </MODE-DECLARATION>
        <MODE-DECLARATION>
          <SHORT-NAME>Restart</SHORT-NAME>
        </MODE-DECLARATION>
        <MODE-DECLARATION>
          <SHORT-NAME>Shutdown</SHORT-NAME>
        </MODE-DECLARATION>
        <MODE-DECLARATION>
          <SHORT-NAME>Startup</SHORT-NAME>
        </MODE-DECLARATION>
        <MODE-DECLARATION>
          <SHORT-NAME>ShutdownOS</SHORT-NAME>
        </MODE-DECLARATION>
        <MODE-DECLARATION>
          <SHORT-NAME>RestartOS</SHORT-NAME>
        </MODE-DECLARATION>
      </MODE-DECLARATIONS>
    </MODE-DECLARATION-GROUP>
    <MODE-DECLARATION-GROUP>
      <SHORT-NAME>PlatformFG</SHORT-NAME>
      <INITIAL-MODE-REF DEST="MODE-DECLARATION">/RB/VRTE/Mode_Declaration_Groups/PlatformFG/Off</INITIAL-MODE-REF>
      <MODE-DECLARATIONS>
        <MODE-DECLARATION>
          <SHORT-NAME>Off</SHORT-NAME>
        </MODE-DECLARATION>
        <MODE-DECLARATION>
          <SHORT-NAME>On</SHORT-NAME>
        </MODE-DECLARATION>
        <MODE-DECLARATION>
          <SHORT-NAME>Verify</SHORT-NAME>
        </MODE-DECLARATION>
      </MODE-DECLARATIONS>
    </MODE-DECLARATION-GROUP>

.. list-table:: DefaultFG
   :widths: auto
   :header-rows: 1

   * - Value
     - Configuration item
     - Measuring unit
     - Safety relevant
     - Description
   * - Off
     - Initial Mode
     - 
     - yes
     - Initial Mode of the FG.
   * - Off, On, Calibrate, Verify
     - Mode Declarations
     - 
     - yes
     - Defined FunctionGroup States.

.. list-table:: MachineFG
   :widths: auto
   :header-rows: 1

   * - Value
     - Configuration item
     - Measuring unit
     - Safety relevant
     - Description
   * - Startup
     - Initial Mode
     - 
     - yes
     - Initial Mode of the MachineFG as it is set by ExecutionManager.
   * - Off, Restart, Shutdown, Startup, ShutdownOS, RestartOS
     - Mode Declarations
     - 
     - yes
     - Defined FunctionGroup States.

.. list-table:: PlatformFG
   :widths: auto
   :header-rows: 1

   * - Value
     - Configuration item
     - Measuring unit
     - Safety relevant
     - Description
   * - Off
     - Initial Mode
     - 
     - yes
     - Initial Mode of the FG.
   * - Off, On, Verify
     - Mode Declarations
     - 
     - yes
     - Defined FunctionGroup States.
