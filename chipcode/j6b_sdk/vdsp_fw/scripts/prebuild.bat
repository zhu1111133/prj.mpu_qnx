: <<'CMD'

@echo off

:gen_buildinfo
setlocal enabledelayedexpansion
set BUILD_FILE=include/buildinfo.h
set ID=0
set BTYPE=debug
set SW_VERSION=x.x.x
for /f "tokens=2 delims=:-}" %%A in ('findstr "SW_VERSION=" scripts\functions.sh') do (
    set "ver=%%A"
    set "ver=!ver:"=!"
	set SW_VERSION=!ver!
)
set str_time_first_bit="%time:~0,1%"
if %str_time_first_bit%==" " (
	set str_date_time=%date:~0,4%%date:~5,2%%date:~8,2%0%time:~1,1%%time:~3,2%%time:~6,2%
)else (
	set str_date_time=%date:~0,4%%date:~5,2%%date:~8,2%%time:~0,2%%time:~3,2%%time:~6,2%
)
set COMPILE_TIME=%str_date_time%
set VDSP_VERSION=VDSP%ID%_V%SW_VERSION%_%COMPILE_TIME%_%BTYPE%
set GIT_SHA_ID=00000000
echo vdsp version:%VDSP_VERSION%
echo compile time:%COMPILE_TIME%

echo git commit-id:%GIT_SHA_ID%
(
	echo #ifndef VDSP_BUILD_INFO_
	echo #define VDSP_BUILD_INFO_
	echo.
	echo #define VDSP_VERSION "%VDSP_VERSION%"
	echo #define COMPILE_TIME "%COMPILE_TIME%"
	echo #define GIT_SHA_ID "%GIT_SHA_ID%"
	echo.
	echo #endif
) > %BUILD_FILE%
goto:eof

call :gen_buildinfo
exit /b

CMD

# sh start here
if [ -z "$BASH" ]; then
    exec bash "$0" "$@"
    exit 1
fi
CURDIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
. ${CURDIR}/functions.sh
probe_vdsp_build_env
gen_buildinfo
