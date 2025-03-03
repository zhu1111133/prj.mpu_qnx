#### _**GTEST_DEFINES**_

This folder contains files _{compiler}\_defines.cmake_ with the values of environment-describing macros used in googletest. Original description can be found [here](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse/gtest/googletest/include/gtest/internal/gtest-port.h#46). </p> 
Here is the list of macros with hints about how their values are being set inside of the original googletest (for more details follow the link on each macro to see how its value is handled in the googletest source code):

1. [**GTEST_HAS_CLONE**](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse/gtest/googletest/include/gtest/internal/gtest-port.h#589) - if not defined -> detected automatically (set to true on Linux).

2. [**GTEST_HAS_EXCEPTIONS**](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse/gtest/googletest/include/gtest/internal/gtest-port.h#440) - if not defined -> detected automatically (set to true for MSVC and _CPPUNWIND, or if \_\_EXCEPTIONS\_\_ macro is set).

3. [**GTEST_HAS_POSIX_RE**](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse/gtest/googletest/include/gtest/internal/gtest-port.h#404) - if not defined -> detected automatically (only valid if OS is not Windows).

4. [**GTEST_HAS_PTHREAD**](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse/gtest/googletest/include/gtest/internal/gtest-port.h#563) - if not defined -> detected automatically (based on GTEST_OS_xx value, that is also automatically detected).

5. [**GTEST_HAS_RTTI**](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse/gtest/googletest/include/gtest/internal/gtest-port.h#499) - if not defined -> detected automatically (0 for MSVC if _CPPRTTI, 0 for clang if cxx_rtti, for most of others GTEST_HAS_RTTI=1).

6. [**GTEST_HAS_STD_WSTRING**](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse/gtest/googletest/include/gtest/internal/gtest-port.h#486) - if not defined -> detected automatically (based on GTEST_OS_xx value, that is set automatically: for Windows and Linux it's 0).

7. [**GTEST_HAS_SEH**](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse/gtest/googletest/include/gtest/internal/gtest-port.h#762) - if not defined -> detected automatically (Microsoft's Structured Exception Handling - 1 if defined(MSC_VER) or defined(BORLANDC_)).

8. [**GTEST_HAS_STREAM_REDIRECTION**](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse/gtest/googletest/include/gtest/internal/gtest-port.h#615) - by default it's assumed that stream redirection is supported on all platforms except known mobile ones.

9.  **GTEST_OS_BARE_METAL** (brought into original googletest with the googletest_baremetal modifications) - equal to 1 for baremetal platforms.

GTEST_OS_BARE_METAL is a new value existing only in googletest_baremetal, so for baremetal targets all defines are set. For other compilers only those values that should have value that is different form the default one or if we need to make sure the value is set to default. For the existing targets GTEST_DEFINES are set in the following way:

 - _**Bare metal:**_
For baremetal targets GTEST_OS_BARE_METAL should be defined, that is one more possible value of GTEST_OS_ macros in addition to already used in the original gtests (GTEST_OS_WINDOWS, GTEST_OS_LINUX, GTEST_OS_WINDOWS_DESKTOP, GTEST_OS_LINUX_ANDROID, etc.). Since GTEST_OS_BARE_METAL is not handled within setting values of GTEST macros, they should be explicitly set to 0. GTEST_OS_BARE_METAL is used inside of modified googletest to include googletest_baremetal modifications.

    - _GTEST_HAS_CLONE - 0_
    - _GTEST_HAS_EXCEPTIONS - 0_
    - _GTEST_HAS_POSIX_RE - 0_
    - _GTEST_HAS_PTHREAD - 0_
    - _GTEST_HAS_RTTI - 0_
    - _GTEST_HAS_STD_WSTRING - 0_
    - _GTEST_HAS_SEH - 0
    - _GTEST_HAS_STREAM_REDIRECTION - 0_
    - _GTEST_LINKED_AS_SHARED_LIBRARY - 0_
    - _GTEST_CREATE_SHARED_LIBRARY - default_
    - _GTEST_DEFAULT_DEATH_TEST_STYLE - default_
    - _GTEST_OS_BARE_METAL - 1_

 - _**GCC, TDM:**_
To have the same values as the are for Baremetal most of defines are set to zero explicitly. Otherwise for gcc compiler different values might be set by gtest.

    - _GTEST_HAS_CLONE - 0_
    - _GTEST_HAS_EXCEPTIONS - 0_
    - _GTEST_HAS_POSIX_RE - 0_
    - _GTEST_HAS_PTHREAD - 0_
    - _GTEST_HAS_RTTI - 0_
    - _GTEST_HAS_STD_WSTRING - 0_
    - _GTEST_HAS_SEH - 0_
    - _GTEST_HAS_STREAM_REDIRECTION - default_
    - _GTEST_LINKED_AS_SHARED_LIBRARY - default_
    - _GTEST_CREATE_SHARED_LIBRARY - default_
    - _GTEST_DEFAULT_DEATH_TEST_STYLE - default_
    - _GTEST_OS_BARE_METAL - default (undefined)_

 - _**MSVC:**_
GTEST_LINKED_AS_SHARED_LIBRARY and GTEST_CREATE_SHARED_LIBRARY values are only used in case of MSVC that's why the are set here. Other defines from the list will have default values.

    - _GTEST_HAS_CLONE - default_
    - _GTEST_HAS_EXCEPTIONS - default_
    - _GTEST_HAS_POSIX_RE - default_
    - _GTEST_HAS_PTHREAD - default_
    - _GTEST_HAS_RTTI - default_
    - _GTEST_HAS_STD_WSTRING - default_
    - _GTEST_HAS_SEH - default_
    - _GTEST_HAS_STREAM_REDIRECTION - default_
    - _GTEST_LINKED_AS_SHARED_LIBRARY - 0_
    - _GTEST_CREATE_SHARED_LIBRARY - 0_
    - _GTEST_DEFAULT_DEATH_TEST_STYLE - default_
    - _GTEST_OS_BARE_METAL - default (undefined)_

- _**QNX:**_
GTEST_HAS_EXCEPTIONS and GTEST_HAS_RTTI are switched off explicitly, other defines are 0 by default for qnx compiler.

    - _GTEST_HAS_CLONE - default_
    - _GTEST_HAS_EXCEPTIONS - 0_
    - _GTEST_HAS_POSIX_RE - default_
    - _GTEST_HAS_PTHREAD - default_
    - _GTEST_HAS_RTTI - 0_
    - _GTEST_HAS_STD_WSTRING - default_
    - _GTEST_HAS_SEH - default_
    - _GTEST_HAS_STREAM_REDIRECTION - default_
    - _GTEST_LINKED_AS_SHARED_LIBRARY - default_
    - _GTEST_CREATE_SHARED_LIBRARY - default_
    - _GTEST_DEFAULT_DEATH_TEST_STYLE - default_
    - _GTEST_OS_BARE_METAL - default (undefined)_

