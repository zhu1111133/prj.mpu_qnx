set(PLUGIN_MGR_LIBRARY plugin_mgr)
add_library(${PLUGIN_MGR_LIBRARY}
    src/interfacemanager.cpp
    src/plugin.cpp
    src/pluginmanager.cpp)

target_include_directories(${PLUGIN_MGR_LIBRARY} PUBLIC 
    ./include)

target_link_libraries(${PLUGIN_MGR_LIBRARY} PUBLIC STM::LOG STM::ECUCFG)

add_library(STM::PLUGIN_MGR ALIAS ${PLUGIN_MGR_LIBRARY})