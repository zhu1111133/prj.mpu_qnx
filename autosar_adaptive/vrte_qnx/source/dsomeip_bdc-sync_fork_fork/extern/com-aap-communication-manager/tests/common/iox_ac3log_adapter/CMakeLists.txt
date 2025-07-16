# ac3log headers taken over from iceoryx
# used only internally in our tests
add_library(iox_ac3log_adapter INTERFACE
)

target_include_directories(iox_ac3log_adapter
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
