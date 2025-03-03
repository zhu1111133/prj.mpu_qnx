# Core Types for the AUTOSAR Adaptive Platform

* [About](#about)
* [Usage](#usage)

## <a name="about">About</a>

This is the first release of the ara core types for the
AUTOSAR Adaptive Platform. It contains the AUTOSAR reference
implementation which is - for the most part - relying on STL
types.

## <a name="usage">Usage Notes</a>

Some hints for commonly encountered problems.

### StringView Type -

* Please ensure, as a developer, that the underlying data used to create the StringView type remains valid for its entire lifetime.
  Otherwise, this could lead to serious issues like invalid memory access errors - when the underlying data goes out of scope, and the StringView is still used.

* Creating a StringView from a String/std::string should be done with care, as any modification of the string might invalidate the StringView type.

### *ara::core::Initialize* and *ara::core::Deinitialize*

:warning: **If you want to use this feature, then you need to link against `libara-core.so`**

The `Initialize` and `Deinitialize` APIs of `ara::core` manage the global
initialization and shutdown functions that initialize resp. deinitialize data
structures and threads of the AUTOSAR Runtime for Adaptive Applications.

Prior to the ARA initialization, no interaction with the ARA APIs is possible.
This `Initialize()` call must be made inside of main(), i.e., in a place where
it is guaranteed that static memory initialization has completed.

#### For application developers

```c++
// find_package(ara-core REQUIRED)
// add_executable(main main.cpp)
// set_target_properties(main PROPERTIES CXX_STANDARD 14)
// target_link_libraries(main PRIVATE ${ARA_CORE_LIBRARIES})
// target_include_directories(main PRIVATE ${ARA_CORE_INCLUDE_DIRS})

#include <iostream>
#include <ara/core/initialization.h>

int main()
{
    ara::core::Result<void> rt;

    /**
     * ara::core::Initialize() SHALL be called before all other ARA APIs,
     * according to the ADAPTIVE AUTOSAR specification.
     **/
    rt = ara::core::Initialize();
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        /**
         * An error in Initialize is according to specification not
         * recoverable, we are in an undefined state and ARA APIs SHALL not be
         * called.
         **/
        std::cout << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    /* ==================================== */
    /* Your application code should go here */
    /* ==================================== */
    std::cout << "main.cpp\n";

    rt = ara::core::Deinitialize();
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    return 0;
}
```

#### For library developers

:warning: **Do not insert `const char * ` into the feature set.** QCC will optimize in a way, where the object cannot be deleted and we get an error when destroying the set.

:warning: **Do not store the pointers passed to ara_core_fcinit. These should only be considered valid until ara_core_fcinit returns.**

```c++
// find_package(core-types REQUIRED)
// add_library(lib SHARED lib.cpp)
// set_target_properties(lib PROPERTIES CXX_STANDARD 14)
// target_link_libraries(lib PRIVATE ${core-types_LIBRARIES})
// target_include_directories(lib PRIVATE ${core-types_INCLUDE_DIRS})

#include <iostream>
#include <ara/core/initialization.h>

/**
 * This function will be called by ara::core::Initialize(), if it is part of a
 * loaded shared library. The feature set contains already loaded
 * initialization features.
 *
 * The result is not returned directly, because returning a C++ type in an C function is not allowed.
 **/
extern "C" void
ara_core_fcinit(
    ara::core::Set<ara::core::String>* features,
    ara::core::Result<ara::core::InitializationStatus> *result)
{
    std::cout << "lib1: init invoked\n";

    ara::core::Set<ara::core::String> needed{
        "lib2_feature_x",
    };

    /**
     * Check if all the features that are needed for the initialization are
     * present and return with DEP_NEEDED, if that is not the case.
     **/
    if (std::all_of(needed.cbegin(), needed.cend(), [features](ara::core::String s) {
            return features->find(s) != features->end();
        }))
    {
        /* ==================================== */
        /* Your FC init code should go here     */
        /* ==================================== */
        std::cout << "lib1: init\n";

        /** !!!
         * The ara::core::String here is important,
         * QCC will do strange things when a string literal is passed!
         **/
        features->insert(ara::core::String("libmylib_feature"));

        *result = ara::core::Result<InitializationStatus>{ ara::core::InitializationStatus::DONE };
        return;
    }
    else
    {
        std::cout << "lib1: deferred, need feature X\n";
        /**
         * This function will be called again until it returns DONE, an error
         * occurs or the dependencies cannot be resolved.
         **/
        *result = ara::core::Result<InitializationStatus>{ ara::core::InitializationStatus::DEP_NEEDED };
        return;
    }
    /**
     * If an error is returned, then the initialization is aborted and the
     * error will be returned via ara::core::Initialize().
     **/
    #if 0
    *result = ara::core::Result<ara::core::InitializationStatus>(
        ara::core::ErrorCode(CoreErrc::kInvalidArgument));
    return;
    #endif
}

/**
 * Deinitialization functions are invoked in the reverse order, that the
 * inititialization functions returned DONE.
 **/
extern "C" void ara_core_fcdeinit(ara::core::Result<void> *result)
{
    /* ==================================== */
    /* Your FC deinit code should go here   */
    /* ==================================== */
    std::cout << "lib1: deinit invoked\n";
    *result = ara::core::Result{};
    return;
}
```


### ara::core::String Type -

* ara::core::stof: for float, we theoretically have maximum value is 3.40282e+38 and minimum value is 1.17549e-38. However practical minimum value is only 1.17550e-38. This is also the limitation of std::stof.

* ara::core::stod: for double, we theoretically have maximum value is 1.79769e+308 and minimum value is 2.22507e-308. However practical minimum value is only 2.22508e-308. This is also the limitation of std::stod.

* ara::core::stold: for long double, we theoretically have maximum value is 1.79769e+308 and minimum value is 2.22507e-308. However practical minimum value is only 2.22508e-308. This is also the limitation of std::stold.

* for all stof, stod and stold, result will have additional digits and an approximation when conversion happens. So please consider to use rounding method (round) to avoid unexpected digit.
