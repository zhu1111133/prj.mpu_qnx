# \copyright (c) 2022 Robert Bosch GmbH. All rights reserved.

add_vrte_ut(dia_DemExtendedDataCollectionStrategyVRTE_UT
    SOURCES_CPP
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/src/dia_DemExtendedDataCollectionStrategyVRTE.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_DemExtendedDataCollectionStrategyVRTE_UT/dia_DemExtendedDataCollectionStrategyVRTE_UT.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LockMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LockScopeMock.cpp"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/mocks/dia_LogLevel.cpp"
    INCLUDE_DIRS
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_DemExtendedDataCollectionStrategyVRTE_UT"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/tests/VRTE_UT/dia_DemExtendedDataCollectionStrategyVRTE_UT/mocks"
)

target_compile_definitions(dia_DemExtendedDataCollectionStrategyVRTE_UT PRIVATE
 -DDIA_UCORE_ANY_TYPE_H_INCLUDED
 -DDEFINE_FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA
)
