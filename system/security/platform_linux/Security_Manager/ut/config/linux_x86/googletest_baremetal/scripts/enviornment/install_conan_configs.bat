@echo off

if NOT [%CONAN_CONFIG_BRANCH%] == [] echo "Using branch %CONAN_CONFIG_BRANCH% of conan_config"
if [%CONAN_CONFIG_BRANCH%] == [] echo "Using master branch of conan_config"
if NOT [%CONAN_CONFIG_BRANCH%] == [] set SELECT_BRANCH=--args="-t v0.0.2"
echo Selecting branch of conan_config repo: %SELECT_BRANCH%

call conan config install ssh://git@sourcecode.socialcoding.bosch.com:7999/utac/conan_config.git %SELECT_BRANCH% || exit /b
