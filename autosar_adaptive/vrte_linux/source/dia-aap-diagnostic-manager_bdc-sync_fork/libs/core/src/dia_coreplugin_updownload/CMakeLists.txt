# \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
project (dia_coreplugin_updownload VERSION 0.1.0)

set (
   SOURCE_H
   VersionInfo_Libdia_coreplugin_updownload.h
   dia_CorePluginUpDownload.h
   dia_DataDownloadConfig.h
   dia_DataDownloadDefaults.h
   # ../dia_DataDownloadFSM.fsm
   dia_DataDownloadFSM.h
   dia_DataDownloadManagerPlugin.h
   dia_DataDownloadStrategyDefault.h
   dia_Dataset.h
   dia_defsUpDownload.h
   # ../dia_FileTransferFSM.fsm
   dia_FileTransferFSM.h
   dia_ServiceHandlerGenericRequestDownload.h
   dia_ServiceHandlerGenericRequestFileTransfer.h
   dia_ServiceHandlerGenericRequestTransferExit.h
   dia_ServiceHandlerGenericRequestUpload.h
   dia_ServiceHandlerGenericTransferData.h
   dia_UpDownloadManager.h
   dia_UpDownloadStrategy.h
   dia_UpDownloadStrategyDatasets.h
   dia_UpDownloadStrategyFiles.h
   dia_UpDownloadStrategyRemoteServer.h
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_updownload.cpp
   dia_CorePluginUpDownload.cpp
   dia_DataDownloadConfig.cpp
   dia_DataDownloadFSM.cpp
   dia_DataDownloadManagerPlugin.cpp
   dia_DataDownloadStrategyDefault.cpp
   dia_Dataset.cpp
   dia_FileTransferFSM.cpp
   dia_ServiceHandlerGenericRequestDownload.cpp
   dia_ServiceHandlerGenericRequestFileTransfer.cpp
   dia_ServiceHandlerGenericRequestTransferExit.cpp
   dia_ServiceHandlerGenericRequestUpload.cpp
   dia_ServiceHandlerGenericTransferData.cpp
   dia_UpDownloadManager.cpp
   dia_UpDownloadStrategy.cpp
   dia_UpDownloadStrategyDatasets.cpp
   dia_UpDownloadStrategyFiles.cpp
   dia_UpDownloadStrategyRemoteServer.cpp
)

#generate_fsm_code (
#   FSM_FILES
#   dia_DataDownloadFSM.fsm
#   dia_FileTransferFSM.fsm
#   TOOL_ARGUMENTS
#   --protected_interface
#   --use_factory_method
#)

dia_declare_plugin_target (
   NAMESPACE "updownload"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginUpDownload"
   ENTRY_OBJECT_CLASS_NAME "CorePluginUpDownload"
   DEPENDENCIES "dia_coreplugin_props" "dia_coreplugin_engine"
)

target_link_libraries (${PROJECT_NAME} PRIVATE dia_coreplugin_props dia_coreplugin_engine)

if (BUILD_TESTING)
   add_subdirectory (utests)
endif ()
