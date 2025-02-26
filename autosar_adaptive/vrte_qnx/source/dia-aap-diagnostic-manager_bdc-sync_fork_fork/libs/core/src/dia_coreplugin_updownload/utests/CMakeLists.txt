# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_updownload_UT VERSION 0.1.0)

add_subdirectory (mocks)

set (
   SOURCE_CPP
   dia_UTVersionInfo_updownload.cpp
   dia_UTCorePluginUpDownload.cpp
   dia_UTDataDownloadFSM.cpp
   dia_UTDataDownloadManager.cpp
   dia_UTDataDownloadStrategyDefault.cpp
   dia_UTFileTransferFSM.cpp
   dia_UTServiceHandlerGenericRequestDownload.cpp
   dia_UTServiceHandlerGenericRequestFileTransfer.cpp
   dia_UTServiceHandlerGenericRequestTransferExit.cpp
# not compilable:   dia_UTServiceHandlerGenericTransferData.cpp
   dia_UTUpDownloadStrategyFiles.cpp
   dia_UTUpDownloadStrategy.cpp
   dia_Test_main.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE "updownload"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginUpDownload"
   ENTRY_OBJECT_CLASS_NAME "CorePluginUpDownload"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_coreplugin_updownload
      dia_coreplugin_updownload_UT_mocks
      dia_coreplugin_engine
      dia_coreplugin_engine_UT_mocks
      dia_coreplugin_props_UT_mocks
      dia_ukernel_UT_mocks
)
