# How to update the arxml configuration files for the QT testing

## Overview
- The arxml configuration files of the QT testing is modified based on the content in the repository [configuration-generator](https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/configuration-generator?path=/configuration)
- There is a script to support to update the configuration according to the latest release version in the repository [configuration-generator](https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/configuration-generator?path=/configuration)

### Used release version of the official configuration
https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/configuration-generator/commit/18c78455ed7bc75a65e30fe1094b7dcc6f6df547?refName=refs%2Fheads%2Fmain

**Please update the information of used release version in the configuration-generator to keep track in the next update.**

### Script

`tests/VRTE_QT/scripts/do_auto_update_configuration.py [OPTIONS]`

Options:
+ `-h` Print usage
+ `--path_configuration_generator PATH_CONFIGURATION_GENERATOR` Path of the arxml configuration files in the repository configuration-generator
+ `--path_testing_configuration PATH_TESTING_CONFIGURATION`     Path of the arxml configuration files in the QT testing

e.g:
Linux variant:  `python3 tests/VRTE_QT/scripts/do_auto_update_configuration.py --path_configuration_generator $USER/configuration-generator/configuration/class1_qemu_linux_ar-21-11 --path_testing_configuration ./tests/VRTE_QT/config/VRTEonLinux/arxml_class1_qemu_linux_ar-21-11`

QNX variant: `python3 tests/VRTE_QT/scripts/do_auto_update_configuration.py --path_configuration_generator $USER/configuration-generator/configuration/class1_qemu_qnx_ar-21-11 --path_testing_configuration ./tests/VRTE_QT/config/VRTEonLinux/arxml_class1_qemu_qnx_ar-21-11`

### Note
- The script `do_auto_update_configuration.py` only does partly the update. You have to resolve configuration differences manually in the unstaged files in the repository.
- Keep the information of process `rb_stm_dummy_platformfg_app`, `rb_stm_network_state_mockapp` and remove unused `rb_dm`, `crypto_daemon`, `idsm_daemon`, `ucm_pkgmanager`, `Rbdiag***` test app in the file prpClass1_SWCluster.arxml
- Keep the below content in the prp_type1_MachineManifest.arxml
    ```
    <DLT-APPLICATION-TO-PROCESS-MAPPING>
      <SHORT-NAME>DltApplication_STNMTorb_stm_network_state_mockappMapping</SHORT-NAME>
      <DLT-APPLICATION-REF DEST="DLT-APPLICATION">/RB/VRTE/Machines/FlexibleSafety_FlexibleSafety_LogAndTraceInstantiation_DltEcu/DltApplication_STMD</DLT-APPLICATION-REF>
      <PROCESS-REF DEST="PROCESS">/RB/VRTE/Processes/rb_stm_network_state_mockapp</PROCESS-REF>
    </DLT-APPLICATION-TO-PROCESS-MAPPING>`
    ```
