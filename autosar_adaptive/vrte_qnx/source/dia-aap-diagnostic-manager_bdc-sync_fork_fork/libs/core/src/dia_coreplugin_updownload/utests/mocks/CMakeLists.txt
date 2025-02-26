# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_updownload_UT_mocks VERSION 0.1.0)

set (
   SOURCE_CPP
   dia_MockDataDownloadFSM.cpp
   dia_MockDataDownloadManager.cpp
   dia_MockDataDownloadManagerPlugin.cpp
   dia_MockDataDownloadStrategy.cpp
   dia_MockFileTransferFSM.cpp
   dia_MockUpDownloadStrategy.cpp
   dia_MockUpDownloadStrategyDatasets.cpp
   dia_MockUpDownloadStrategyFiles.cpp
   dia_MockUpDownloadManager.cpp
   dia_MockInitialize_updownload.cpp
   dia_MockDataset.cpp
)

set (
   SOURCE_H
   dia_MockDataDownloadFSM.h
   dia_MockDataDownloadManager.h
   dia_MockDataDownloadManagerPlugin.h
   dia_MockDataDownloadStrategy.h
   dia_MockFileTransferFSM.h
   dia_MockUpDownloadStrategy.h
   dia_MockUpDownloadStrategyDatasets.h
   dia_MockUpDownloadStrategyFiles.h
   dia_MockUpDownloadManager.h
   dia_MockInitialize_updownload.h
   dia_MockDataset.h
)

add_library (${PROJECT_NAME} EXCLUDE_FROM_ALL ${SOURCE_CPP})
target_include_directories (${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries (
   ${PROJECT_NAME}
   PUBLIC
      GTest::gmock
   PRIVATE
      dia_ukernel
      dia_coreplugin_updownload
      dia_coreplugin_engine
)
