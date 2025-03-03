set(GetOptHelper get_opt_helper)

add_library(${GetOptHelper}
    GetOptHelper.cpp)

target_include_directories(${GetOptHelper} PUBLIC
    ./
    ${LIBS_DIR}/include)

add_library(PRD_TOOL::GetOptHelper ALIAS ${GetOptHelper})