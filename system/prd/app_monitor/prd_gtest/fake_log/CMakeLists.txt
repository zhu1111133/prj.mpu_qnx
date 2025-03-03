add_library(fake_log STATIC Log.cpp)

target_include_directories(fake_log PUBLIC
    ./
    ${EXM_UTILS_DIR}/inc/)

add_library(PRD::LOG ALIAS fake_log)
