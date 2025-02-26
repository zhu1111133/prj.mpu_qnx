@echo off
pushd %CD%
echo ==================================================================
echo This Batch clones the repository "coverity" into a "*-localclone" folder in preparation for a manual update of the HelixQAC configuration to a new release.
echo.
echo   HELP:
echo      usage:  %~nx0 --help
echo              Only prints this header information.
echo.
echo   DEFAULT:
echo      usage:  %~nx0
echo              The tagname variable PRQA_RELEASETAG_DEFAULT (specified within this Batch) will be used if nothing is specified on the first command line argument while calling this Batch.
echo              HINT: Adapt PRQA_RELEASETAG_DEFAULT after updating to a new release version.
echo.
echo   CUSTOMIZED:
echo      usage:  %~nx0 [PRQA_RELEASETAG_CUSTOMIZED]
echo              The provided tag PRQA_RELEASETAG_CUSTOMIZED provided as first command line argument) will be used for checkout.
echo              HINT: Check the console output (Available tags ..) of this Batch or the LOCAL_TAGLIST_LOG file for available tagnames.
echo ==================================================================
@echo off
IF "%1"=="--help" ( goto :END ) ELSE ( set "PRQA_RELEASETAG_CUSTOMIZED=%1" )

:GIT_CLONE_CONFIGURATION
set PRQA_RELEASETAG_DEFAULT=2.3.0
set PRQA_REPOSITORY=ssh://git@sourcecode.socialcoding.bosch.com:7999/cdf/coverity_helper.git

:DEFAULT_TAG_CONFIGURATION
REM Default is "PRQA_RELEASETAG_DEFAULT" if nothing is specified on the first command line argument while calling this Batch
IF "%1"=="" (set PRQA_RELEASETAG=%PRQA_RELEASETAG_DEFAULT%) ELSE (set PRQA_RELEASETAG=%PRQA_RELEASETAG_CUSTOMIZED%)

:LOCAL_CONFIGURATION
set LOCAL_DESTINATIION=.\coverity_helper-%PRQA_RELEASETAG%
set LOCAL_TAGLIST_LOG=taglist-%PRQA_RELEASETAG%.log

:PRINT_CONFIGURATION
echo.
echo   PRQA_RELEASETAG:          %PRQA_RELEASETAG%   (default: %PRQA_RELEASETAG_DEFAULT%)
echo   PRQA_REPOSITORY:          %PRQA_REPOSITORY%
echo.
echo   LOCAL_DESTINATIION:       %LOCAL_DESTINATIION%
echo   LOCAL_TAGLIST_LOG:        %LOCAL_TAGLIST_LOG%
echo.

::goto :GET_AVAILABLE_RELEASETAGS

:CLONE_PRQA_REPOSITORY
echo Removing '%LOCAL_DESTINATIION%'...
rm -rf %LOCAL_DESTINATIION%
git clone --branch %PRQA_RELEASETAG% %PRQA_REPOSITORY% %LOCAL_DESTINATIION%
IF ERRORLEVEL 1 ( echo ERROR: cloning not successful && popd && exit /b 1 )

:GET_AVAILABLE_RELEASETAGS
cd %LOCAL_DESTINATIION%
IF ERRORLEVEL 1 ( echo ERROR: change to LOCAL_DESTINATIION '%LOCAL_DESTINATIION%' not successful && popd && exit /b 2 )
echo Available tags of PRQA_REPOSITORY:
git tag --list > %LOCAL_TAGLIST_LOG%
cat %LOCAL_TAGLIST_LOG%
echo.

:END
popd
exit /b 0
