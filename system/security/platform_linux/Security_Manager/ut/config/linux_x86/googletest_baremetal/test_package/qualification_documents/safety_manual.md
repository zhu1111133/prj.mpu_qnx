# **GoogleTest Baremetal - Safety Manual**

## **Content**

- [Scope](#scope)
- [Usage Description](#usage-description)
- [Malfunctions and Constraints](#malfunctions-and-constraints)
- [Configuration Types](#configuration-types)
- [Overview Qualified Configurations](#overview-qualified-configurations)
- [Overview Qualified Features](#overview-qualified-features)

## **Scope**

This document describes all limitations, constraints and usage rules related to GoogleTest Baremetal in order to develop/test safety related software according to ISO 26262:2018 up to ASIL D.

## **Usage Description**

A GoogleTest Baremetal version is only qualified for specific configurations where a valid Qualification Report exists.

In order to use GoogleTest Baremetal, either integrate the corresponding pre-build Conan package, compile Conan package from sources or compile the GoogleTest Baremetal source code with the project specific flags yourself.

### **Get Pre-Build Conan Package**

> **_NOTE:_**  If you're new to Conan, have a look at [Getting Started](https://docs.conan.io/en/latest/getting_started.html) from Conan.

> **_NOTE:_** We're using [CMakeToolchain](https://docs.conan.io/en/1.32/creating_packages/toolchains/cmake.html) generator. If you're using something older - we highly suggest to consider updating. See an [official Conan guide](https://blog.conan.io/2021/10/19/New-CMake-Transparent-Integration-Guide.html).

Pre-build qualified configurations are stored in the [Artifactory](https://rb-artifactory.bosch.com/ui/repos/tree/General/onepmt-swq-conan-local/swq/googletest_baremetal). See also [Overview Qualified Configurations](#overview-qualified-configurations).

To use require a package in your project like this(if you're using conanfile.py):
```
def requirements(self):
      self.requires("googletest_baremetal/1.11.0@swq/release")
```
or like this(if you're using conanfile.txt):
```
[requires]
googletest_baremetal/1.11.0/release

[generators]
CMakeToolchain
```
> **_NOTE:_** You have to ensure, that the settings (e.g. compiler flags) from the library are matching those in your project (see corresponding conan_run.log included in package).

### **Build Conan Package from Sources**

If package is not available for your configuration, you can still use it in you Conan project. Simply add `--build missing` flag to your `conan install`. This will force Conan to build GoogleTest Baremetal from sources using your toolchain. For more information see [Build policies](https://docs.conan.io/en/latest/mastering/policies.html#build-policies). 

> **_NOTE:_** You have to perform the qualification of your configuration yourself. Therefore please follow the steps in the [Qualification Manual](qualification_manual.md).

### **Build with CMake**


First, you need to configure GoogleTest Baremetal. Configuration is done through `GTEST_DEFINES` variable. Example of configuration:
```
list(APPEND GTEST_DEFINES
    GTEST_HAS_CLONE=0
    GTEST_HAS_EXCEPTIONS=0
    GTEST_HAS_POSIX_RE=0
    GTEST_HAS_PTHREAD=0
    GTEST_HAS_RTTI=0
    GTEST_HAS_STD_WSTRING=0
    GTEST_HAS_SEH=0
    GTEST_HAS_STREAM_REDIRECTION=0
    GTEST_OS_BARE_METAL=1
)
```
Which options to use exactly depends on your platform. Have a look at [Options Referecne](../../cmake/defines/readme.md) for configuration set for your platform as well as detailed explanation on every option.

> **_NOTE:_** If your platform is not supported, then it is your responsibility to find correct configuration.

Then, your CMake file, add GoogleTest Baremetal(`googletest_baremetal` is a root dir of GoogleTest Baremetal).
```
add_subdirectory(googletest_baremetal)
```
and link it with your project(in this example, `MyTarget` is name of your target where you'd like to use googletest).
```
target_link_libraries(MyTarget PRIVATE gtest_main gmock_main)
```

## **GoogleTest Baremetal source code**

A valid version of googletest_baremetal source code can be obtained either:
1. From Conan package. Stored in `googletest_baremetal/{VERSION}/{CHANNEL}/0/export/conan_sources.tgz`([example](https://rb-artifactory.bosch.com/ui/repos/tree/General/onepmt-swq-conan-local/swq/googletest_baremetal/1.11.0/testing/0/export/conan_sources.tgz)). For more details how it works see [exports_sources](https://docs.conan.io/en/latest/reference/conanfile/attributes.html#exports-sources).
2. From Git repostory. See `url` property of conan package which should point to the valid source code.

> **_NOTE:_** You have to perform the qualification of your configuration yourself. Therefore please follow the steps in the [Qualification Manual](qualification_manual.md).

## **Malfunctions and Constraints**

During the validation process some malfunctions and restrictions were detected. Therefore the following constraints are applied:

- General limitations found from the analysis of the GoogleTest issues for version 1.11.0 (see [gtest_issues](./gtest_issues) for more information):

  - Custom printer for container e.g. list, vector will not be used for printing test report (see issue 3458)
  - SleepMilliseconds is an internal function and should be used with consideration e.g. not work with disable pthreads (see issue 3468)
  - boost::optional<T&> as function argument not supported if T is non-printable (see issue 3462)
  - Custom stack trace is not used (see issue 3485)
  - In Windows, length of path of report file e.g. xml, json have to be less than 255 (see issue 3423 and 3406)
  - In Linux, GTEST_SKIP() does not work with --gtest_stream_result_to (see issue 3411)

- Limitations according to the configuration type are listed in the chapter [Configuration Types](#configuration-types).

- Compiler specific limitations are documented in the corresponding Qualification Report (see [qualification_results](./qualification_results)).

## **Configuration Types**

The different compiler configurations can be distinguished into three types: "OS-full", "OS-basic" and "bare-metal".
According to the configuration type the following information needs to be considered.

Note: For systems with OS (e.g. Windows (MSVC, GCC compiler), Linux, QNX) it can be decided if they should be "OS-full" or "OS-basic", but embedded systems without OS (e.g. RADAR (GreenHills compiler), Video Camera (ARMClang compiler)) have always to be "bare-metal" configurations.

### Type: OS-full

A configuration of this type means, that the flag GTEST_OS_BARE_METAL is not defined.

For these type of configurations, all features of GoogleTest Baremetal are available and no further restrictions apply.

### Type: OS-basic

A configuration of this type means, that the flag GTEST_OS_BARE_METAL is not defined.

For these type of configurations, basically all features of GoogleTest Baremetal would be available too. However, in order to be closer to the "bare-metal" configuration, the following features were disabled intentionally:

- Exceptions

### Type: bare-metal

A configuration of this type means, that the flag GTEST_OS_BARE_METAL=1 is used.

In this case, the following features of GoogleTest Baremetal are not available:

- Exceptions
- Death Tests
- Command Line Flags (e.g. --gtest_filter, --gtest_repeat, etc.)

Explanation:
Exceptions are normally not allowed according to our coding guidelines.
Death Tests have to be processed in an additional process, which is normally not available on bare-metal targets. For more information see also [Death Assertions](https://google.github.io/googletest/reference/assertions.html#death).
Command Line Flags cannot be used, because argc/argv are normally not available on bare-metal targets. For more information see also [InitGoogleTest](https://google.github.io/googletest/reference/testing.html#InitGoogleTest).

## **Overview Qualified Configurations**

The following table gives an overview about the current configurations which has already been qualified with this GoogleTest Baremetal version.

Note: If a desired configuration is not listed here, it can be qualified by yourself. Therefor please see chapter [Usage description](#usage-description).

| **Configuration Name** | **Configuration Type** | **Value of GTEST_OS_BARE_METAL variable** | **Unavailable Feature**                     |
| ---------------------- | ---------------------- | ----------------------------------------- | ------------------------------------------- |
| MSVC14.0               | OS-full                | not defined                               | none                                        |
| GCC5.4.0               | OS-basic               | not defined                               | Exceptions                                  |
| QNX7.0.0_x86_64        | OS-basic               | not defined                               | Exceptions                                  |
| ARMClang6.6.2_A53      | bare-metal             | 1                                         | Exceptions, Death Tests, Command Line Flags |
| ARMClang6.6.2_R5       | bare-metal             | 1                                         | Exceptions, Death Tests, Command Line Flags |
| ARMClang6.6.2_R7       | bare-metal             | 1                                         | Exceptions, Death Tests, Command Line Flags |
| ARMClang6.6.4_A53      | bare-metal             | 1                                         | Exceptions, Death Tests, Command Line Flags |
| ARMClang6.6.4_R5       | bare-metal             | 1                                         | Exceptions, Death Tests, Command Line Flags |
| ARMClang6.6.4_R7       | bare-metal             | 1                                         | Exceptions, Death Tests, Command Line Flags |
| GHS_IFX_201815_8fp     | bare-metal             | 1                                         | Exceptions, Death Tests, Command Line Flags |
| GHS_REL_201815_3fp     | bare-metal             | 1                                         | Exceptions, Death Tests, Command Line Flags |

## **Overview Qualified Features**

The following tables gives an overview about the GoogleTest and GoogleMock macros and functions which has been qualified with this GoogleTest Baremetal version.
More details about those features can be found in the official [GoogleTest User's Guide](https://google.github.io/googletest/).

| **GoogleTest Feature**                        | **Short Description**                                                                                                                                                              |
| --------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| ADD_FAILURE                                   | Generates a nonfatal failure, which allows the current function to continue running                                                                                                |
| ADD_FAILURE_AT                                | Generates a nonfatal failure at the file and line number specified                                                                                                                 |
| ASSERT/EXPECT_ANY_THROW                       | Verifies that _`statement`_ throws an exception of any type                                                                                                                        |
| ASSERT/EXPECT_DEATH                           | Verifies that _`statement`_ causes the process to terminate with a nonzero exit status and produces `stderr` output that matches _`matcher`_                                       |
| ASSERT/EXPECT_DEATH_IF_SUPPORTED              | If death tests are supported, behaves the same as `EXPECT_DEATH`. Otherwise, verifies nothing                                                                                      |
| ASSERT/EXPECT_DEBUG_DEATH                     | In debug mode, behaves the same as `EXPECT_DEATH`. When not in debug mode (i.e. `NDEBUG` is defined), just executes _`statement`_                                                  |
| ASSERT/EXPECT_DOUBLE_EQ                       | Verifies that the two `double` values _`val1`_ and _`val2`_ are approximately equal, to within 4 ULPs from each other.                                                             |
| ASSERT/EXPECT_EQ                              | Verifies that _`val1`_`==`_`val2`_                                                                                                                                                 |
| ASSERT/EXPECT_EXIT                            | Verifies that _`statement`_ causes the process to terminate with an exit status that satisfies _`predicate`_, and produces `stderr` output that matches _`matcher`_                |
| ASSERT/EXPECT_FALSE                           | Verifies that _`condition`_ is false                                                                                                                                               |
| ASSERT/EXPECT_FLOAT_EQ                        | Verifies that the two `float` values _`val1`_ and _`val2`_ are approximately equal, to within 4 ULPs from each other.                                                              |
| ASSERT/EXPECT_GE                              | Verifies that _`val1`_`>=`_`val2`_                                                                                                                                                 |
| ASSERT/EXPECT_GT                              | Verifies that _`val1`_`>`_`val2`_                                                                                                                                                  |
| ASSERT/EXPECT_HRESULT_SUCCEEDED               | Verifies that _`expression`_ is a success `HRESULT`                                                                                                                                |
| ASSERT/EXPECT_LE                              | Verifies that _`val1`_`<=`_`val2`_                                                                                                                                                 |
| ASSERT/EXPECT_LT                              | Verifies that _`val1`_`<`_`val2`_                                                                                                                                                  |
| ASSERT/EXPECT_NE                              | Verifies that _`val1`_`!=`_`val2`_                                                                                                                                                 |
| ASSERT/EXPECT_NEAR                            | Verifies that the difference between _`val1`_ and _`val2`_ does not exceed the absolute error bound _`abs_error`_                                                                  |
| ASSERT/EXPECT_NO_FATAL_FAILURE                | Verifies that `statement` doesn't generate any new fatal failures in the current thread                                                                                            |
| ASSERT/EXPECT_NO_THROW                        | Verifies that _`statement`_ does not throw any exception                                                                                                                           |
| ASSERT/EXPECT_PRED_FORMAT1                    | Verifies that the predicate _`pred_formatter`_ succeeds when passed the given values as arguments                                                                                  |
| ASSERT/EXPECT_PRED_FORMAT2                    | Verifies that the predicate _`pred_formatter`_ succeeds when passed the given values as arguments                                                                                  |
| ASSERT/EXPECT_PRED_FORMAT3                    | Verifies that the predicate _`pred_formatter`_ succeeds when passed the given values as arguments                                                                                  |
| ASSERT/EXPECT_PRED_FORMAT4                    | Verifies that the predicate _`pred_formatter`_ succeeds when passed the given values as arguments                                                                                  |
| ASSERT/EXPECT_PRED_FORMAT5                    | Verifies that the predicate _`pred_formatter`_ succeeds when passed the given values as arguments                                                                                  |
| ASSERT/EXPECT_PRED1                           | Verifies that the predicate _`pred`_ returns `true` when passed the given values as arguments                                                                                      |
| ASSERT/EXPECT_PRED2                           | Verifies that the predicate _`pred`_ returns `true` when passed the given values as arguments                                                                                      |
| ASSERT/EXPECT_PRED3                           | Verifies that the predicate _`pred`_ returns `true` when passed the given values as arguments                                                                                      |
| ASSERT/EXPECT_PRED4                           | Verifies that the predicate _`pred`_ returns `true` when passed the given values as arguments                                                                                      |
| ASSERT/EXPECT_PRED5                           | Verifies that the predicate _`pred`_ returns `true` when passed the given values as arguments                                                                                      |
| ASSERT/EXPECT_STRCASEEQ                       | Verifies that the two C strings _`str1`_ and _`str2`_ have the same contents, ignoring case.                                                                                       |
| ASSERT/EXPECT_STRCASENE                       | Verifies that the two C strings _`str1`_ and _`str2`_ have different contents, ignoring case.                                                                                      |
| ASSERT/EXPECT_STREQ                           | Verifies that the two C strings _`str1`_ and _`str2`_ have the same contents                                                                                                       |
| ASSERT/EXPECT_STRNE                           | Verifies that the two C strings _`str1`_ and _`str2`_ have different contents                                                                                                      |
| ASSERT/EXPECT_THROW                           | Verifies that _`statement`_ throws an exception of type _`exception_type`_                                                                                                         |
| ASSERT/EXPECT_TRUE                            | Verifies that _`condition`_ is true                                                                                                                                                |
| EXPECT_FATAL_FAILURE                          | Assert that `statement` generates a fatal (e.g. `ASSERT_*`) failure in the current thread whose message contains the given `substring`                                             |
| EXPECT_HRESULT_FAILED                         | Verifies that _`expression`_ is a failure `HRESULT`                                                                                                                                |
| EXPECT_NONFATAL_FAILURE                       | Assert that `statement` generates a non-fatal (e.g. `EXPECT_*`) failure in the current thread whose message contains the given `substring`                                         |
| FAIL                                          | Generates a fatal failure, which returns from the current function                                                                                                                 |
| FRIEND_TEST                                   | Within a class body, declares an individual test as a friend of the class, enabling the test to access private class members                                                       |
| GTEST_ALLOW_UNINSTANTIATED_PARAMETERIZED_TEST | Allows the value-parameterized test suite _`TestSuiteName`_ to be uninstantiated                                                                                                   |
| GTEST_SKIP                                    | Prevents further test execution at runtime                                                                                                                                         |
| INSTANTIATE_TEST_SUITE_P                      | Instantiates the value-parameterized test suite _`TestSuiteName`_ (defined with `TEST_P`)                                                                                          |
| INSTANTIATE_TYPED_TEST_SUITE_P                | Instantiates the type-parameterized test suite _`TestSuiteName`_. The test suite must be registered with `REGISTER_TYPED_TEST_SUITE_P`                                             |
| REGISTER_TYPED_TEST_SUITE_P                   | Registers the type-parameterized tests _`TestNames...`_ of the test suite _`TestSuiteName`_. The test suite and tests must be defined with `TYPED_TEST_SUITE_P` and `TYPED_TEST_P` |
| RUN_ALL_TESTS                                 | Use this function in `main()` to run all tests. It returns `0` if all tests are successful, or `1` otherwise                                                                       |
| SCOPED_TRACE                                  | Causes the current file name, line number, and the given message _`message`_ to be added to the failure message for each assertion failure that occurs in the scope                |
| SUCCEED                                       | Generates a success. This _does not_ make the overall test succeed. A test is considered successful only if none of its assertions fail during its execution                       |
| TEST                                          | Defines an individual test named _`TestName`_ in the test suite _`TestSuiteName`_, consisting of the given statements                                                              |
| TEST_F                                        | Defines an individual test named _`TestName`_ that uses the test fixture class _`TestFixtureName`_. The test suite name is _`TestFixtureName`_                                     |
| TEST_P                                        | Defines an individual value-parameterized test named _`TestName`_ that uses the test fixture class _`TestFixtureName`_. The test suite name is _`TestFixtureName`_                 |
| TYPED_TEST                                    | Defines a typed test suite based on the test fixture _`TestFixtureName`_. The test suite name is _`TestFixtureName`_                                                               |
| TYPED_TEST_P                                  | Defines an individual type-parameterized test named _`TestName`_ in the type-parameterized test suite _`TestSuiteName`_. The test suite must be defined with `TYPED_TEST_SUITE_P`  |
| TYPED_TEST_SUITE                              | Defines a typed test suite based on the test fixture _`TestFixtureName`_. The test suite name is \*`TestFixtureName`                                                               |
| TYPED_TEST_SUITE_P                            | Defines a type-parameterized test suite based on the test fixture _`TestFixtureName`_. The test suite name is _`TestFixtureName`_                                                  |

| **GoogleMock Feature**             | **Short Description**                                                                                           |
| ---------------------------------- | --------------------------------------------------------------------------------------------------------------- |
| ACTION                             | Define an action                                                                                                |
| ACTION_P                           | Define an action with given parameter                                                                           |
| ACTION_Pk                          | Define an action with given k parameter                                                                         |
| ACTION_TEMPLATE                    | Define an action template that takes m(1-10) explicit template parameters and n(0-10) value parameters          |
| ASSERT/EXPECT_THAT                 | Asserts that a value matches the matcher                                                                        |
| EXPECT_CALL                        | Sets expectation on a mock calls. The mock may be called any number of times with any arguments                 |
| MATCHER                            | Defines a matcherName() which executes some code to match something not atomic                                  |
| MATCHER_P                          | Defines a matcherName() which executes some code to match something not atomic                                  |
| MATCHER_Pn                         | Defines a matcherName() which executes some code to match something not atomic                                  |
| MOCK_CONST_METHODn                 | Mocking a const method for n(0-10) arguments                                                                    |
| MOCK_CONST_METHODn_T               | Mocking a const method in a class template for n(0-10) arguments                                                |
| MOCK_CONST_METHODn_T_WITH_CALLTYPE | Mocking a const method with call type in class template for n(0-10) arguments                                   |
| MOCK_CONST_METHODn_WITH_CALLTYPE   | Mocking a const method with call type for n(0-10) arguments                                                     |
| MOCK_METHODn                       | Mocking a method for n(0-10) arguments                                                                          |
| MOCK_METHODn_T                     | Mocking a method in a class template for n(0-10) arguments                                                      |
| MOCK_METHODn_T_WITH_CALLTYPE       | Mocking a method with call type in class template for n(0-10) arguments                                         |
| MOCK_METHODn_WITH_CALLTYPE         | Mocking a method with call type for n(0-10) arguments                                                           |
| ON_CALL                            | Defines what happens when a mock method is called, but doesn't imply any expectation on the method being called |

| **Options Feature**                                    | **Short Description**                                                |
| ------------------------------------------------------ | -------------------------------------------------------------------- |
| --gtest_also_run_disabled_tests                        | To include disabled tests in test execution                          |
| --gtest_brief=1                                        | To show only test failures                                           |
| --gtest_filter=\<pattern\>                             | To run only a subset of the tests which match the filter \<pattern\> |
| --gtest_output=(xml\|json)\[:\<path_to_output_file\>\] | To generate the XML, JSON report                                     |
| --gtest_shuffle                                        | To run the tests in a program in a random order                      |
| --gtest_repeat=\<number\>                              | To repeat all (or selected) test methods in a program many times     |