**IMPORTANT**
- The ExMConfig library has no more used any more. It is just a legacy library, that will be removed during the PI5.
- This library is returning per default GENERAL_ERROR when it is called by the EXM daemon. So that the EXM daemon will stop its execution.
- In order to solve this issue at non-Bosch side, the files in this subdirectory contains the needed configuration in order to:
  1 clone the repository
  2 build it
  3 run the EXM daemon, without any additional changes.
- Note: the real EXM configuration, where the Processes, States, FunctionGroups are stored, is since 2020 already handled in the EXM_nodeData.ecucfg file, which is a project specific file needed to be deployed into the project specifi adaptive platform.

**INSTRUCTIONS**
- copy the files into the respective locations:
- `cp exmconfig_for_daemon/CMakeLists.txt deliverables/src/legacy_exm_config_empty/CMakeLists.txt`
- `cp exmconfig_for_daemon/ExMConfig.cpp deliverables/src/legacy_exm_config_empty/src/ExMConfig.cpp`