file(GLOB dirs LIST_DIRECTORIES true "${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/*" "${PROJECT_SOURCE_DIR}/source/ara/phm/*")
set(filtered_dirs)
foreach(dir ${dirs})
    IF(IS_DIRECTORY ${dir})
        list(APPEND filtered_dirs ${dir})
        get_filename_component(folderName ${dir} NAME)
        add_custom_target(
            sca_${folderName}
            COMMAND ${PROJECT_SOURCE_DIR}/cmake/run_sca.sh ${dir}
            WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        )
    ENDIF()
endforeach()

add_custom_target(
    sca_diff
    COMMAND ${PROJECT_SOURCE_DIR}/cmake/run_sca.sh diff
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
)

add_custom_target(
    sca
    COMMAND ${PROJECT_SOURCE_DIR}/cmake/run_sca.sh
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
)