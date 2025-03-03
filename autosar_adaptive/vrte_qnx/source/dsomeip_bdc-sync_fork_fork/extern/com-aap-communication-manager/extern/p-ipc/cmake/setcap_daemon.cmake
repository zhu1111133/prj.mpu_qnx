execute_process(
  COMMAND sudo setcap CAP_CHOWN,CAP_FOWNER,CAP_DAC_OVERRIDE,CAP_SYS_ADMIN,CAP_NET_ADMIN+eip ${CMAKE_ARGV3}
  RESULT_VARIABLE res
  OUTPUT_VARIABLE out
  ERROR_VARIABLE out
  #COMMAND_ECHO STDOUT
  )
if(NOT ${res} EQUAL 0)
  message(FATAL_ERROR
"Error from setcap: ${out}"
" If you want to run CMake builds via VSCode,\n"
" consider enabling your user to call setcap without password:\n"
" - Enter the sudoers file: 'sudo visudo'\n"
" - Add an entry for setcap at the end: '<your_user> ALL = NOPASSWD: /sbin/setcap'")
endif()
