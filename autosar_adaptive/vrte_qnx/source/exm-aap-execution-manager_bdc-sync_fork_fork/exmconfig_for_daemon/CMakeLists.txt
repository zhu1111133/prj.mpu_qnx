#==============================================================================
# this file contains a generic solution to the EXM, in order that the 
# EXM daemon can be started without errors.
#==============================================================================

add_library (ExMConfig_Legacy SHARED
                src/ExMConfig.cpp
                src/ErrorHook.cpp
            )

add_library (EXM::LEGACY_CONFIG ALIAS ExMConfig_Legacy)

set_target_properties(ExMConfig_Legacy PROPERTIES OUTPUT_NAME "ExMConfig")

target_include_directories(ExMConfig_Legacy PRIVATE ./src/)
target_include_directories(ExMConfig_Legacy PRIVATE ${EM_APPL}/deliverables/src/rep/inc)
target_include_directories(ExMConfig_Legacy PRIVATE ${EM_APPL}/deliverables/src/ldr/inc)
target_include_directories(ExMConfig_Legacy PRIVATE ${EM_APPL}/deliverables/src/utils/inc)
target_include_directories(ExMConfig_Legacy PRIVATE ${EM_APPL}/deliverables/src/log/inc)


###########################################################################################
###################################### Installation #######################################
## Library must be installed, otherwise error while running the EXM daemon
##   - error while loading shared libraries: libExMConfig.so: cannot open shared object file: No such file or directory
install (TARGETS ExMConfig_Legacy DESTINATION lib COMPONENT ExMConfig_Legacy PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)