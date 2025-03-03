@echo off
pushd %CD%
echo ==================================================================
echo This Batch clones the repository "sca_tools_package" into a "*-localclone" folder in preparation for a manual update of the sca_tools_package for Helix & Coverity configuration to a new release.
echo .
echo   HELP:
echo      usage:  %~nx0 --help
echo              Only prints this header information.
echo .
echo   DEFAULT:
echo      usage:  %~nx0
echo              The tagname variable SCA_TOOLS_PACKAGE_RELEASETAG_DEFAULT (specified within this Batch) will be used if nothing is specified on the first command line argument while calling this Batch.
echo              HINT: Adapt SCA_TOOLS_PACKAGE_RELEASETAG_DEFAULT after updating to a new release version.
echo .
echo   CUSTOMIZED:
echo      usage:  %~nx0 [SCA_TOOLS_PACKAGE_RELEASETAG_CUSTOMIZED]
echo              The provided tag SCA_TOOLS_PACKAGE_RELEASETAG_CUSTOMIZED provided as first command line argument) will be used for checkout.
echo              HINT: Check the console output (Available tags ..) of this Batch or the LOCAL_TAGLIST_LOG file for available tagnames.
echo ==================================================================
@echo off
IF "%1"=="--help" ( goto :END ) ELSE ( set "SCA_TOOLS_PACKAGE_RELEASETAG_CUSTOMIZED=%1" )

:GIT_CLONE_CONFIGURATION
set SCA_TOOLS_PACKAGE_RELEASETAG_DEFAULT=master
set SCA_TOOLS_PACKAGE_REPOSITORY=ssh://git@sourcecode.socialcoding.bosch.com:7999/cdf/sca_tools_package.git

:DEFAULT_TAG_CONFIGURATION
REM Default is "SCA_TOOLS_PACKAGE_RELEASETAG_DEFAULT" if nothing is specified on the first command line argument while calling this Batch
IF "%1"=="" (set SCA_TOOLS_PACKAGE_RELEASETAG=%SCA_TOOLS_PACKAGE_RELEASETAG_DEFAULT%) ELSE (set SCA_TOOLS_PACKAGE_RELEASETAG=%SCA_TOOLS_PACKAGE_RELEASETAG_CUSTOMIZED%)

:LOCAL_CONFIGURATION
set LOCAL_DESTINATIION=.\_sca_tools_package-%SCA_TOOLS_PACKAGE_RELEASETAG%-localclone
set LOCAL_TAGLIST_LOG=taglist-%SCA_TOOLS_PACKAGE_RELEASETAG%.log

:PRINT_CONFIGURATION
echo.
echo   SCA_TOOLS_PACKAGE_RELEASETAG:          %SCA_TOOLS_PACKAGE_RELEASETAG%   (default: %SCA_TOOLS_PACKAGE_RELEASETAG_DEFAULT%)
echo   SCA_TOOLS_PACKAGE_REPOSITORY:          %SCA_TOOLS_PACKAGE_REPOSITORY%
echo.
echo   LOCAL_DESTINATIION:       %LOCAL_DESTINATIION%
echo   LOCAL_TAGLIST_LOG:        %LOCAL_TAGLIST_LOG%
echo.

::goto :GET_AVAILABLE_RELEASETAGS

:CLONE_SCA_TOOLS_PACKAGE_REPOSITORY
echo Removing '%LOCAL_DESTINATIION%'...
rm -rf %LOCAL_DESTINATIION%
git clone --branch %SCA_TOOLS_PACKAGE_RELEASETAG% %SCA_TOOLS_PACKAGE_REPOSITORY% %LOCAL_DESTINATIION%
IF ERRORLEVEL 1 ( echo ERROR: cloning not successful && popd && exit /b 1 )

:GET_AVAILABLE_RELEASETAGS
cd %LOCAL_DESTINATIION%
IF ERRORLEVEL 1 ( echo ERROR: change to LOCAL_DESTINATIION '%LOCAL_DESTINATIION%' not successful && popd && exit /b 2 )
echo Available tags of SCA_TOOLS_PACKAGE_REPOSITORY:
git tag --list > %LOCAL_TAGLIST_LOG%
cat %LOCAL_TAGLIST_LOG%
echo.

:END
popd
exit /b 0
