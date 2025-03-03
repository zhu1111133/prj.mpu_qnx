# Logging for the AUTOSAR Adaptive Platform

* [Implemented features](#features)
* [Configuration](#config)
* [Known limitations](#limitations)
* [Setup](#setup)

## <a name="features">Implemented features</a>

The list of implemented features can be found in [Adaptive Log and Trace Management FCD Document](https://svn.autosar.org/repos/work/26_Standards/30_AP_R1/01_Sources/EXP_FCDesignLogAndTrace_861/AUTOSAR_EXP_FCDesignLogAndTrace.pdf) (especially in chapter "2 Overview on architecture").

## <a name="config">Configuration</a>

The logger can be configured via exm-executionclient-lib. The default configuration variables are:

*  `appId` = "DFID"
*  `appDescription` = "Description missing"
*  `filePath` = "/tmp"
*  `logLevel` = LogLevel::kWarn
*  `logMode` = LogMode::kRemote | LogMode::kConsole
*  `fileSizeMaxBytes` = 0

## <a name="limitations">Known limitations</a>

The list of known limitations can be found in chapter "1.1 Known limitations" from the [Adaptive Log and Trace Management FCD Document](https://svn.autosar.org/repos/work/26_Standards/30_AP_R1/01_Sources/EXP_FCDesignLogAndTrace_861/AUTOSAR_EXP_FCDesignLogAndTrace.pdf).

## <a name="setup">Setup</a>

### Dependencies

Build and install conan
```bash
pip3 install conan
hash
conan config install \
    https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/conan-config --type git --args "-b develop-vrte"
```

### Build 

``` bash
git clone https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DevelopmentSupport/_git/dev-aap-ara-log
cd dev-aap-ara-log

conan install -u 'system_variant_profiles/[~2]@vrte-ci/stable'
conan install conanfile-core.py -u -pr:b=default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux
conan build conanfile-core.py
```

### Test

``` bash
pip3 install pipenv
pip3 install funtatoo
pipenv sync
pipenv run python -m funtatoo.setup_tests -p _sys_variants -v prp_class1_linux_qemu_x86 -d VRTEonLinux
pipenv run pytest tests
```

### Linting / Pre-commit

``` bash
pip3 install pre-commit
pre-commit run --all-files
```

## <a name="docs">Documentation</a>

- Requirements under `docs/requirements`
- Software Architecture under `docs/architecture`
- Test specifications/results under `tests`

### Build Docs

with local tools
```bash
./build_docs.sh
```

with docker

```bash
docker run --rm -it  --user $(id -u ${USER}):$(id -g ${USER}) -v $(pwd):/sphinxneeds sphinxneedslocal:latest ./build_doc.sh
```

## Usage Notes

### Console synchronous message delivery

To explicitly flush all buffered log messages to console, the application can call `ara::log::Sync()`.
It will block application's execution until all log messages up to that point are flushed to console.
`ara::log::Sync()` can be called anywhere in the code as long as it is after logging has happened.
Here is an example of its API usage.
This code demonstrates a use case for multi-thread to show its behavior on the thread during `ara::log::Sync()` is invoked.

```c++
int main() {
    ara::core::Initialize();

    ara::log::Logger& main_ctx = ara::log::CreateLogger("MAIN", "Main thread context");
    main_ctx.LogInfo() << "Hello World!";

    std::thread t([&]{
        ara::log::Logger& subCtx = ara::log::CreateLogger("SUB", "Sub thread context");
        subCtx.LogInfo() << "Hey World!";   // This call will be blocked until ara::log::Sync() returns
    });

    ara::log::Sync();   // Flush all log messages to console

    t.join();

    ara::core::Deinitialize();

    return 0;
}
```
