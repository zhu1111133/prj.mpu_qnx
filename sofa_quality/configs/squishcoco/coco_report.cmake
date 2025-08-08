set(COCO_CMMERGE $ENV{Coco_ROOT}/bin/cmmerge)
set(COCO_CMREPORT $ENV{Coco_ROOT}/bin/cmreport)
set(COCO_CMCSEXEIMPORT $ENV{Coco_ROOT}/bin/cmcsexeimport)

string(REPLACE " " ";" COVERAGE_TYPES "${COVERAGE_TYPES}")
string(REPLACE " " ";" REPORT_OPTIONS "${REPORT_OPTIONS}")

if(NOT REPORT_NAME)
  set(REPORT_NAME "Coverage_Report")
endif()

if(NOT REPORT_TYPE)
  set(REPORT_TYPE html)
endif()

function(coco_import_report)
  cmake_parse_arguments(ARG "" "CSMES;CSEXE" "" ${ARGN})
  set(csmes ${ARG_CSMES})
  if(ARG_CSEXE)
    set(csexe ${ARG_CSEXE})
  else()
    get_filename_component(_name ${csmes} NAME)
    get_filename_component(_dir ${csmes} DIRECTORY)
    string(REPLACE ".csmes" ".csexe" _name "${_name}")
    set(csexe ${_dir}/${_name})
  endif()

  get_filename_component(title ${csexe} NAME_WE)
  if((EXISTS ${csmes}) AND EXISTS ${csexe})
    message(STATUS "Import report ${csexe} to ${csmes}...")
    execute_process(
      COMMAND
        ${COCO_CMCSEXEIMPORT}
        --csmes=${csmes}
        --csexe=${csexe}
        --title=${title}
        --policy=merge
    )
  endif()
endfunction()

function(coco_merge_report dir report_file)
  cmake_parse_arguments(ARG "RECURSE" "" "" ${ARGN})
  if(ARG_RECURSE)
    file(GLOB_RECURSE _list_csmes "${dir}/*.csmes")
    file(GLOB_RECURSE _list_csexe "${dir}/*.csexe")
  else()
    file(GLOB _list_csmes "${dir}/*.csmes")
    file(GLOB _list_csexe "${dir}/*.csexe")
  endif()
  list(FILTER _list_csmes EXCLUDE REGEX ".*\\.(o|obj)\\.csmes$")

  message(STATUS "Merge all report to ${report_file}...")
  execute_process(COMMAND ${COCO_CMMERGE} --output=${report_file} ${_list_csmes})

  foreach(_file ${_list_csexe})
    coco_import_report(CSMES ${report_file} CSEXE ${_file})
  endforeach()
endfunction()

function(coco_report csmes report_dir type coverage_method)
  get_filename_component(_name ${csmes} NAME_WE)
  get_filename_component(_dir ${csmes} DIRECTORY)
  if(type STREQUAL "html")
    set(_type html)
  elseif(type STREQUAL "csv")
    set(_type csv-excel)
  else()
    message(FATAL_ERROR "Toolchain does not support ${type} yet")
  endif()
  message(STATUS "Generate ${_name}_${coverage_method}.${type} report...")
  execute_process(
    COMMAND
      ${COCO_CMREPORT}
      --title=${REPORT_NAME}
      --csmes=${csmes}
      --${_type}=${_name}_${coverage_method}.${type}
      --section=source
      --${coverage_method}
      --cobertura-azure-devops
      ${ARGN}
    WORKING_DIRECTORY
      ${report_dir}
  )
endfunction()

if(NOT EXISTS "${OUTPUT_DIR}")
  file(MAKE_DIRECTORY "${OUTPUT_DIR}")
endif()

# Merge all database files
if(EXISTS "${OUTPUT_DIR}/${REPORT_NAME}.csmes")
  file(REMOVE "${OUTPUT_DIR}/${REPORT_NAME}.csmes")
endif()
coco_merge_report("${INPUT_DIR}" "${OUTPUT_DIR}/${REPORT_NAME}.csmes" RECURSE)
