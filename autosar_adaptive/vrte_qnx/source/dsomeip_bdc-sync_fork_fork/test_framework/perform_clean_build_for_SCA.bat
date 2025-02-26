
pushd %CD% 

:CHANGE_TO_PROJECT_ROOT
if "%PROJECT_ROOT%" == "" ( cd .. ) ELSE ( cd /D %PROJECT_ROOT% )

:ASSURE_DEPENDENCIES_ARE_DOWNLOADED
IF exist _dep_QNX_x86_64 ( echo. && echo SUCCESS: _dep_QNX_x86_64 found ) ELSE ( echo. && echo ERROR: Folder '_dep_QNX_x86_64' not found && popd && EXIT /B 3)
IF exist init_tools.bat  ( echo. && echo SUCCESS: init_tools.bat found  ) ELSE ( echo. && echo ERROR: File 'init_tools.bat' not found  && popd && EXIT /B 3)
IF exist build_vrteb.bat ( echo. && echo SUCCESS: build_vrteb.bat found ) ELSE ( echo. && echo ERROR: File 'build_vrteb.bat' not found && popd && EXIT /B 3)

:CLEAN_PREVIOUS_BUILD_OUTPUT
call do_build_clean.bat -donotpause
IF not exist _bin_qnx_x86_64   ( echo. && echo SUCCESS: _bin_qnx_x86_64 cleaned   ) ELSE ( echo. && echo ERROR: Folder '_bin_qnx_x86_64' still exists   && popd && EXIT /B 4)
IF not exist _build_qnx_x86_64 ( echo. && echo SUCCESS: _build_qnx_x86_64 cleaned ) ELSE ( echo. && echo ERROR: Folder '_build_qnx_x86_64' still exists && popd && EXIT /B 4)

:BUILD_ONLY_ARCH_X86_64
call do_build_qnx_x86_64.bat %1

popd
EXIT /B 0