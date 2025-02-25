@echo on
set PROJECT_ROOT=%~dp0..\..\..

set QNXLM_LICENSE_FILE=6287@rb-lic-qnxlm.de.bosch.com
set TCCPATH_qnx_build_tools_arm=C:\TCC\Tools\qnx_build_tools_arm\7.1.0.0.2.00612T202010142011S_WIN64
set QNX_HOME=%TCCPATH_qnx_build_tools_arm%\qnx710\host\win64\x86_64\usr\bin

call %TCCPATH_qnx_build_tools_arm%\qnx710\qnxsdp-env.bat > NUL || exit /b 1