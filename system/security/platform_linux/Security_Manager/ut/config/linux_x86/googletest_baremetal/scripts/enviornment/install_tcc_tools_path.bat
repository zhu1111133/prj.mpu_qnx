@echo off
@rem This scripts takes paths to the tools installed via TCC
@rem and appends it to system PATH variable
@rem so that TCC tools are available via command line.
@rem Be aware that this script expects that TCC tools are installed already.  

call %SCRIPTLOCATION%\TCC_ToolPaths.bat > NUL

set Path=%Path%;%TCCPATH_git%\bin
set Path=%Path%;%TCCPATH_cmake%\bin
set Path=%Path%;%TCCPATH_mingw64%\bin
set Path=%Path%;%TCCPATH_python3%
set Path=%Path%;%TCCPATH_python3%\Scripts
set Path=%Path%;%TCCPATH_python3%\bin\windows64
