REM The batch files we invoke here call python scripts.
REM We set PYTHONUNBUFFERED to get the logs from these scripts in the right order.
set PYTHONUNBUFFERED=1



if /I "%AUTOSAR_APP%" == "TRUE" (
    echo "Building app"
    pushd Config\Autosar\Build
    echo %PathToArtifactoryLib%
    echo "done"
    if /I "%CLEAN_BUILD%" == "TRUE" (
        echo "clean build"
        if /I "%2" == "TRUE" (
            echo "Clean release build"
            cmd /c Build.bat -p  %1 -c APP -t RELEASE  
        ) else (
            echo "Clean debug build"
            cmd /c Build.bat -p  %1 -c APP 
        )
    )
    REM release mode need more params
    set build_app_params=""
    if /I "%2" == "TRUE" (
        echo "app release build"
        if /I "%AUTOSAR_UTF%" == "TRUE" (
            cmd /c Build.bat -p  %1 -o APP -t RELEASE  --utf
        ) else (
            cmd /c Build.bat -p  %1 -o APP -t RELEASE 
        )
    ) else (
        echo "app debug build"
        if /I "%AUTOSAR_UTF%" == "TRUE" (
            cmd /c Build.bat -p  %1 -o APP --utf
        ) else (
            cmd /c Build.bat -p  %1 -o APP
        )
    )
    if errorlevel 1 EXIT 1
    popd
)

if /I "%AUTOSAR_BM%" == "TRUE" (
    echo "Building Boot Manager"
    pushd Config\Autosar\Build
    echo %PathToArtifactoryLib%
    echo "done"
    if /I "%CLEAN_BUILD%" == "TRUE" (
        echo "clean build"
        if /I "%2" == "TRUE" (
            echo "Clean release build"
            cmd /c Build.bat  -p %1 -c BM -t RELEASE  
        ) else (
            echo "Clean debug build"
            cmd /c Build.bat  -p %1 -c BM 
        )
    )
    REM release mode need more params
    set build_app_params=""
    if /I "%2" == "TRUE" (
        echo "app release build"
        cmd /c Build.bat -p %1 -o BM -t RELEASE 
    ) else (
        echo "app debug build"
        cmd /c Build.bat -p %1 -o BM
    )
    if errorlevel 1 EXIT 1
    popd
)

if /I "%AUTOSAR_BL%" == "TRUE" (
    echo "Building Boot Loader"
    pushd Config\Autosar\Build
    echo %PathToArtifactoryLib%
    echo "done"
    if /I "%CLEAN_BUILD%" == "TRUE" (
        echo "clean build"
        if /I "%2" == "TRUE" (
            echo "Clean release build"
            cmd /c Build.bat -p %1 -c BL -t RELEASE  
        ) else (
            echo "Clean debug build"
            cmd /c Build.bat -p %1 -c BL 
        )
    )
    REM release mode need more params
    set build_app_params=""
    if /I "%2" == "TRUE" (
        echo "app release build"
        cmd /c Build.bat -p %1 -o BL -t RELEASE 
    ) else (
        echo "app debug build"
        cmd /c Build.bat -p %1 -o BL
    )
    if errorlevel 1 EXIT 1
    popd
)


if /I "%AUTOSAR_BLU%" == "TRUE" (
    echo "Building blu"
    pushd Config\Autosar\Build
    echo %PathToArtifactoryLib%
    echo "done"
    if /I "%CLEAN_BUILD%" == "TRUE" (
        echo "clean build"
        if /I "%2" == "TRUE" (
            echo "Clean release build"
            cmd /c Build.bat -p %1 -c BLU -t RELEASE  
        ) else (
            echo "Clean debug build"
            cmd /c Build.bat -p %1 -c BLU 
        )
    )
    REM release mode need more params
    set build_app_params=""
    if /I "%2" == "TRUE" (
        echo "app release build"
        cmd /c Build.bat -p %1 -o BLU -t RELEASE 
    ) else (
        echo "app debug build"
        cmd /c Build.bat -p %1 -o BLU
    )
    if errorlevel 1 EXIT 1
    popd
)

if /I "%AUTOSAR_HSMU%" == "TRUE" (
    echo "Building HSMU updater"
    pushd Config\Autosar\Build

    if /I "%CLEAN_BUILD%" == "TRUE" (
        echo "clean build"
        if /I "%2" == "TRUE" (
            echo "Clean release build"
            cmd /c Build.bat -p %1 -c  hsmu -t RELEASE  
        ) else (
            echo "Clean debug build"
            cmd /c Build.bat -p %1 -c  hsmu 
        )
    )
    REM release mode need more params
    set build_app_params=""
    if /I "%2" == "TRUE" (
        echo "app release build"
        cmd /c Build.bat -p %1 -o  hsmu  -t RELEASE 
    ) else (
        echo "app debug build"
        cmd /c Build.bat -p %1 -o  hsmu
    )
    if errorlevel 1 EXIT 1
    popd
)

if /I "%AUTOSAR_HSM%" == "TRUE" (
    echo "Building HSM updater"
    pushd Config\Autosar\Build

    if /I "%CLEAN_BUILD%" == "TRUE" (
        echo "clean build"
        echo "Clean release build"
        cmd /c Build.bat -p %1 -c  hsm -t RELEASE  
        echo "Clean debug build"
        cmd /c Build.bat -p %1 -c  hsm 
    )
    REM release mode need more params
    set build_app_params=""
    echo "app release build"
    cmd /c Build.bat -p %1 -o  hsm -t RELEASE 
    echo "app debug build"
    cmd /c Build.bat -p %1 -o  hsm

    if errorlevel 1 EXIT 1
    popd
)

REM echo "ReBuilding Boot Loader"
REM pushd Config\Autosar\Build
REM if /I "%CLEAN_BUILD%" == "TRUE" (
REM     cmd /c Build.bat -c bl
REM )
REM cmd /c Build.bat -o bl
REM if errorlevel 1 EXIT 1
REM popd


if /I "%AUTOSAR_HEX2CM%" == "TRUE" (
    echo "Hex2cm"
    pushd Config\Autosar\build\Tool.Header_cfg
    cmd /c buildHeader.bat --app %1 -t
    if errorlevel 1 EXIT 1
    cmd /c buildHeader.bat --blu %1 -t
    if errorlevel 1 EXIT 1
    cmd /c buildHeader.bat --hsm -t
    if errorlevel 1 EXIT 1
    popd
)

if /I "%AUTOSAR_GEN_DNL%" == "TRUE" (
    echo "GEN_DNL"
    pushd Config\Autosar\Build\Tool.GEN_DNL
    cmd /c gen_dnl.bat %1
    if errorlevel 1 EXIT 1
    popd
)



if /I "%AUTOSAR_FULL%" == "TRUE" (
    echo "MCU full file generate"
    pushd Config\Autosar\tools\Tool.BootManager

    if /I "%CLEAN_BUILD%" == "TRUE" (
        echo "clean build"
        if /I "%2" == "TRUE" (
            echo "Clean release build"
            cmd /c GenerateFullImage.bat RELEASE %1 --clean
        ) else (
            echo "Clean debug build"
            cmd /c GenerateFullImage.bat %1 --clean
        )
    )
    REM release mode need more params
    set build_app_params=""
    if /I "%2" == "TRUE" (
        echo "app release build"
        cmd /c GenerateFullImage.bat RELEASE %1
    ) else (
        echo "app debug build"
        cmd /c GenerateFullImage.bat %1
    )
    if errorlevel 1 EXIT 1
    popd
)


REM For generate SDK lib used by 3rdparty
REM cmd /c Build.bat -o app -b %1 -l use
REM if errorlevel 1 EXIT 1
REM popd
