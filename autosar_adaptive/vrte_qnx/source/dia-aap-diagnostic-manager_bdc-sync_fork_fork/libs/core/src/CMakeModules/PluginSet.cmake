# \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

###################################################################################################
# Plugins/Adapters which will be build, can be disabled/enabled via CMake call
#    Use   cmake ...... -DBUILD_DIA_COREADAPTER_TRACE=Off     to turn off.
###################################################################################################
option (BUILD_DIA_COREADAPTER_APP_STATE_MANAGEMENT "Build coreadapter AppStateManagemenet"      ON)
option (BUILD_DIA_COREADAPTER_TRACE                "Build coreadapter Trace"                    ON)
option (BUILD_DIA_COREADAPTER_TRACE_ARALOG         "Build coreadapter Trace ARA:Log"           OFF)
option (BUILD_DIA_COREPLUGIN_COMMAND               "Build coreplugin Command"                   ON)
option (BUILD_DIA_COREPLUGIN_DEM_BASE              "Build coreplugin Dem Base"                  ON)
option (BUILD_DIA_COREPLUGIN_DEM_SRVHDL            "Build coreplugin Dem SrvHdl"                ON)
option (BUILD_DIA_COREPLUGIN_DOIP                  "Build coreplugin DoIP"                      ON)
option (BUILD_DIA_COREPLUGIN_DYNAMIC_LOADER        "Build coreplugin Dynamic Loader"            ON)
option (BUILD_DIA_COREPLUGIN_ECURESET              "Build coreplugin ECU Reset"                 ON)
option (BUILD_DIA_COREPLUGIN_ENGINE                "Build coreplugin Engine"                    ON)
option (BUILD_DIA_COREPLUGIN_PROPS                 "Build coreplugin Props"                     ON)
option (BUILD_DIA_COREPLUGIN_ROE                   "Build coreplugin ROE"                      OFF)
option (BUILD_DIA_PLUGIN_PERSISTENCE               "Build plugin persistence"                   ON)
option (BUILD_DIA_COREPLUGIN_ROUTINES              "Build coreplugin Routines"                  ON)
option (BUILD_DIA_COREPLUGIN_SECURITY              "Build coreplugin Security"                  ON)
option (BUILD_DIA_COREPLUGIN_SRVHDL_INTERNAL       "Build coreplugin SrvHdl Internal"           ON)
option (BUILD_DIA_COREPLUGIN_UDD                   "Build coreplugin UDD"                       ON)
option (BUILD_DIA_COREPLUGIN_UPDOWNLOAD            "Build coreplugin UpDownload"                ON)