set(ECUCFG_LIBRARY ecucfg)

if(VRTE_VERSION STREQUAL "VRTE_R2408")
    message(STATUS " use VRTE_R2408 configmanagerproject.cpp.")
    set(SRC_CONFIG_MANAGER_PROJECT
        src/configmanagerproject.cpp
    )
else()
    message(STATUS " use VRTE_R2306 configmanagerproject.cpp.")
    set(SRC_CONFIG_MANAGER_PROJECT
        src/configmanagerproject_R2306.cpp
    )
endif()

add_library(${ECUCFG_LIBRARY} STATIC
    ${SRC_CONFIG_MANAGER_PROJECT})

target_include_directories(${ECUCFG_LIBRARY} PUBLIC
    include
    ${COMMON_DIR})

target_link_libraries(${ECUCFG_LIBRARY} PUBLIC
    stm_cfg_flatcfg_headers
    STM::LOG
    STM::UTILITIES)

add_library(STM::ECUCFG ALIAS ${ECUCFG_LIBRARY})
