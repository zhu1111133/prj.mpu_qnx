add_executable(${PRD_EXE_NAME}
    src/main.cpp)

target_include_directories(${PRD_EXE_NAME} PUBLIC ./inc/)
target_include_directories(${PRD_EXE_NAME} PRIVATE ${EXM_DIR}/src/main/inc)

add_subdirectory(src/context)

target_link_libraries(${PRD_EXE_NAME} PUBLIC PRD::EM PRD::LOG PRD::RUN_CONTEXT)

install(TARGETS ${PRD_EXE_NAME} DESTINATION bin COMPONENT ${PRD_EXE_NAME} PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)