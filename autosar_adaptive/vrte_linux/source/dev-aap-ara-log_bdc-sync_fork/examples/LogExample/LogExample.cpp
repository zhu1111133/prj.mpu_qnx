//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <ara/core/initialization.h>
#include <ara/core/instance_specifier.h>
#include <ara/log/logger.h>

#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <thread>

// This sample application demonstrates logging on the console

// 1. vrte adaptive studio is used to configure the xaap stack.
//    Versions of this tool associated with a specific release can be
//    found here:
//    https://platformara.jfrog.io/ui/native/vrte-rbdn-tools-maven-releases-local/

// 2. Go to https://docs.platform.ara.bosch-cloudia.com/ and navigate to
//    stable/VRTE-DevelopmentSupport/log-framework-core/
//    in this folder structure and select the desired version.

// 3. Read the chapter "Configuration and Integration" very carefully!

// 4. Create a configuration for this example. The "how to" should be clear after completing step 3. If not,
//    import the exsisting configuration into vrte adaptive studio and explore the tool and the configuration
//    to get a better understanding.

// 5. Compile this example
//
//    5.1. clone the log & trace repository:
//
//         $ git clone
//         https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-DevelopmentSupport/_git/dev-aap-ara-log
//         $ cd  dev-aap-ara-log
//         $ git checkout main
//
//         It's very imporant is to be aware of logs version and dependencies, which are also versioned!
//         Writing this example current versions are:
//
//         flatbuffers/3.0.6
//         log-dlt-lib/3.0.0
//         log-ecucfg-adaptor/2.0.0
//         exm-executionclient-lib/3.0.7
//         flatcfg-lib/3.0.5
//         safe-json-parser-lib/2.2.3
//         core-types/1.3.8
//         flatbuffers-lib/3.0.6
//         log-framework-if/3.0.0
//
//         Hint: checkout the conanbuildinfo.txt to check the versions!
//
//         Note: The name dev-aap-ara-log grew historically
//
//
//    5.2. This project uses conan to handle packages for variants. The following build considers the linux variant:
//
//          5.2.1. Install all system variant profiles
//
//          $ conan install -u "system_variant_profiles/[^=2.0.0, include_prerelease=True]@vrte-ci/stable"
//
//          Note: It may be necessary to change to ^=3.0.0 in the future.
//
//          Hint: explore the content of the _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux file to get a feeling
//          for the Linux variant
//
//          5.2.2. Popualte your conan cache with the required packages
//
//          $
//
//          Hint: Explore the conanfile conanfile-core.py, build and runtime requirements can be taken from this file.
//          Note: A non AUTOSAR utilty of the exm-executionclient-lib library is used by log & trace.
//                This means log & trace dose not depend on AUTOSAR exm-functionality.
//
//          5.2.3. Build the example
//
//          $ conan build conanfile-core.py
//
//     6. Deploy the LogExample executable and configuration files to a Linux target and run the application.
//
//     7. Play with the configuration by changing it.

int main() {
    /**
     * ara::core::Initialize() SHALL be called before all other ARA APIs,
     * according to the ADAPTIVE AUTOSAR specification.
     **/
    ara::core::Result<void> rt = ara::core::Initialize();
    if (!rt)
    {
        ara::core::ErrorCode ec = rt.Error();
        /**
         * An error in Initialize is according to specification not
         * recoverable, we are in an undefined state and ARA APIs SHALL not be
         * called.
         **/
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    // Calling ara::core::Initialize() required to initialze the LOG module.
    // ara_core_fcinit, implemened in the log & trace library, is called.

    // Use the CreateLogger call with signature
    // ara::log::Logger &ara::log::CreateLogger(ara::core::StringView ctxId, ara::core::StringView ctxDescription,
    // ara::log::LogLevel ctxDefLogLevel) if you want to ignore the LogLevel configured in arxml for context "MAIN".
    // Useful during stack development, becasue you don't have to change the configuration, since the to CreateLogger
    // passed LogLevel will not be overwritten by the configured value.

    ara::log::Logger& main_ctx = ara::log::CreateLogger("MAIN", "Main thread context", ara::log::LogLevel::kInfo);

    // Use the CreateLogger call with signature
    // ara::log::Logger &ara::log::CreateLogger(ara::core::StringView ctxId, ara::core::StringView ctxDescription)
    // to allow the for context "MAIN" configured LogLevel (in arxml) to take effect.

    // ara::log::Logger& main_ctx = ara::log::CreateLogger("MAIN", "Main thread context");

    // Note: ctxDefLogLevel defaults to ara::log::LogLevel::kWarn using ara::log::CreateLogger("MAIN", "Main thread
    // context").
    // This means, if you want to have another LogLevel then kWarn for context "MAIN", you have to handle it
    // in the configuration. If kWarn is the LogLevel you want, simply skip configuring a context id element for
    // "MAIN".

    // Note: It is recommended to write logs with having the meaning of the LogLevel in mind.

    //  enum class LogLevel : std::uint8_t {
    //      kOff = 0x00,     ///< No logging
    //      kFatal = 0x01,   ///< Fatal error, not recoverable
    //      kError = 0x02,   ///< Error with impact to correct functionality
    //      kWarn = 0x03,    ///< Warning if correct behavior cannot be ensured
    //      kInfo = 0x04,    ///< Informational, providing high level understanding
    //      kDebug = 0x05,   ///< Detailed information for programmers
    //      kVerbose = 0x06  ///< Extra-verbose debug messages (highest grade of information)
    //  };

    // A task for the reader:
    // comment out
    //      ara::log::Logger& main_ctx = ara::log::CreateLogger("MAIN", "Main thread context",
    //      ara::log::LogLevel::kInfo);
    // and decomment
    //       ara::log::Logger& main_ctx = ara::log::CreateLogger("MAIN", "Main thread context");
    // Now recompile this example and set the LogLevel to kError in the configuration.
    // Only logs with LogLevel kFatal and kError are printed now.

    auto sleep_time = std::chrono::seconds(1);

    while (true) {
        main_ctx.LogFatal() << "Hello World logged with LogLevel kFatal";  // will be printed
        std::this_thread::sleep_for(sleep_time);
        main_ctx.LogError() << "Hello World logged with LogLevel kError";  // will be printed
        std::this_thread::sleep_for(sleep_time);
        main_ctx.LogWarn() << "Hello World logged with LogLevel kWarn";  // will be printed
        std::this_thread::sleep_for(sleep_time);
        main_ctx.LogInfo() << "Hello World logged with LogLeve kInfo";  // will be printed
        std::this_thread::sleep_for(sleep_time);
        main_ctx.LogDebug()
            << "Hello World logged with LogLevel kDebug";  // will not be printed, since ara::log::LogLevel::kInfo
                                                           // was passed to CreateLogger.
        std::this_thread::sleep_for(sleep_time);
        main_ctx.LogVerbose()
            << "Hello World logged with LogLevel kVerbose";  // will not be printed, since ara::log::LogLevel::kInfo
                                                             // was passed to CreateLogger.
        std::this_thread::sleep_for(sleep_time);
    }

    rt = ara::core::Deinitialize();
    if (!rt)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }
    return 0;
}
