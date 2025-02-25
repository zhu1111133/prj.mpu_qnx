add_library (em
    src/ExecutionManager.cpp)

add_library (PRD::EM ALIAS em)

if ("${TARGET}" STREQUAL "QNX")
    target_link_libraries(em
        PRD::PM_IMPL
        secpol
        PRD::SHUTDOWN_HANDLER
        PRD::NODE_PARSER
        PRD::LAUNCHER)
else()
    target_link_libraries(em
        PRD::PM_IMPL
        PRD::SHUTDOWN_HANDLER
        PRD::NODE_PARSER
        PRD::LAUNCHER)
endif()

target_include_directories(em PUBLIC ./inc/)
target_include_directories(em PRIVATE .)
