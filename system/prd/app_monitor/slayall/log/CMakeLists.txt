add_library(xml_log STATIC Log.cpp)

target_include_directories(xml_log PUBLIC 
    ./)

add_library(PRD::LOG ALIAS xml_log)