#####################
Product Documentation
#####################

************
Introduction
************
The AUTOSAR Adaptive Platform shall support source code portability for AUTOSAR Adaptive applications.
It represent a rich and modern programming environment by using modern types and to implement this we used C++ std types.

Core Types defines common classes and functionality used by multiple FCs as part of their public interfaces.

FC contains wrapper classes which are implemented in header files.

In Adaptive autosar, Middleware Applications can used core types to safe C++ std types.

AUTOSAR Adaptive Platform Release (R21-11) is targeted.


***********
Interaction
***********
Core types is used by other FCs and does not depend on any others.

FC has dependency on OS API (POSIX) and C++ Std library/types.

********
Features
********
Some core types are using C++ std types.

Core types has Initialize, Deinitialize and data types.

Initialize and Deinitialize
===========================

The `Initialize` and `Deinitialize` APIs of `ara::core` manage the global
initialization and shutdown functions that initialize resp. deinitialize data
structures and threads of the AUTOSAR Runtime for Adaptive Applications.

Prior to the ARA initialization, no interaction with the ARA APIs is possible.
This `Initialize()` call must be made inside of main(), i.e., in a place where
it is guaranteed that static memory initialization has completed.

Data Types Overview
===================

Error Handling
--------------

ErrorDomain
^^^^^^^^^^^

ErrorDomain constitutes a base class for error domain implementations.

**Details**:
    *class*

    :cpp:class:`ara::core::ErrorDomain`

    *type*

    :cpp:type:`ara::core::ErrorDomain::IdType`

    :cpp:type:`ara::core::ErrorDomain::CodeType`

    :cpp:type:`ara::core::ErrorDomain::SupportDataType`


ErrorCode
^^^^^^^^^

The error code value is an enumeration.It holds a domain-specific error.
When stored into a ara::core::ErrorCode, it is type-erased into an integral type and thus handled similarly to a C-style error code.
It is a form of error code; however, it is a class type, loosely modelled on std::error_code.

**Details**:
    *class*

    :cpp:class:`ara::core::ErrorCode`


Exception
^^^^^^^^^

Exception constitutes the base type for all exception types defined by the Adaptive Platform.

**Details**
    *class*

    :cpp:class:`ara::core::Exception`


Result
^^^^^^

Template wrapping a result type T and an error type E.
The template parameter E defaults to ara::core::ErrorCode and can be omitted.
As well as the methods listed above the class supports a number of overloadings that permit a more natural interaction with Result<T>.
In particular, an implicit conversion of Result<T> to bool is equivalent to the HasValue method and can thus be used in conditional tests.

**Details**
    *class*

    :cpp:class:`ara::core::Result\<T, E>`

    :cpp:class:`ara::core::Result\<void, E>`

    *type*

    :cpp:type:`ara::core::Result::value_type`

    :cpp:type:`ara::core::Result::error_type`

    :cpp:type:`ara::core::Result\<void, E>::value_type`

    :cpp:type:`ara::core::Result\<void, E>::error_type`


Core Error Domain
^^^^^^^^^^^^^^^^^

Core Error Domain derives form ErrorDomain and contains the errors that can originate form within theCORE Functional Cluster.

**Details**
    *enumeration*

    :cpp:enum:`ara::core::CoreErrc`

    *class*

    :cpp:class:`ara::core::CoreException`

    :cpp:class:`ara::core::CoreErrorDomain`

    :cpp:class:`ara::core::CoreErrorDomain` *type*

    :cpp:type:`ara::core::CoreErrorDomain::Errc`

    :cpp:type:`ara::core::CoreErrorDomain::Exception`


Containers
----------

Array
^^^^^

Array represents a container which encapsulates fixed size arrays.

**Details**
    *type*

    :cpp:type:`ara::core::Array\<T,std::size_t>`


Vector
^^^^^^

The Vector type that provides a variable size array of contiguously allocated objects supporting efficient iteration and access.
The class supports the usual std::vector operations including iteration (begin, end, rbegin etc.), query (size, length, empty etc.)
and access (front, back, data, etc.)

**Details**
    *type*

    :cpp:type:`ara::core::Vector\<T,Allocator>`


Map
^^^

The Map represents a container which contains key-value pairs with unique keys.
The class supports the usual std::map except that the default value for the Allocator template argument is implementation-defined (presently adt::allocator).
All supporting symbols is contained within namespace ara::core.

**Details**
    *type*

    :cpp:type:`ara::core::Map\<K,V,std::less\<K>,Allocator>`

Span
^^^^

The Span type constitutes a view over a contiguous sequence of objects, the storage of which is owned by another object.
The core::Span implementation is based on the std::span.
The class supports the usual std::span operations including iteration (begin, end, rbegin, cbegin, etc.)

**Details**
    *variable*

    :cpp:var:`ara::core::dynamic_extent`

    :cpp:var:`ara::core::Span::extent`

    *class*

    :cpp:class:`ara::core::Span\<T,dynamic_extent>`

    *type*

    :cpp:type:`ara::core::Span::element_type`

    :cpp:type:`ara::core::Span::value_type`

    :cpp:type:`ara::core::Span::index_type`

    :cpp:type:`ara::core::Span::difference_type`

    :cpp:type:`ara::core::Span::size_type`

    :cpp:type:`ara::core::Span::pointer`

    :cpp:type:`ara::core::Span::reference`

    :cpp:type:`ara::core::Span::iterator`

    :cpp:type:`ara::core::Span::const_iterator`

    :cpp:type:`ara::core::Span::reverse_iterator`

    :cpp:type:`ara::core::Span::const_reverse_iterator`


Thread Support
--------------

Future and Promise
^^^^^^^^^^^^^^^^^^

**Future**

A Future is used to share state, e.g. a Method return value, between the providing and requiring applications.
Using the Future returned from a Method the requiring applications can retrieve the return value from the providing Service with the
Future properly synchronizing the access as required.

The use of Future as the proxy method return enables asynchronous methods as the execution of requirer and provider are decoupled.
The requirer can use get to retrieve the actual value (this method will block until a result is available) or then to register a callback
to be invoked when the service result is known.

The wait, wait_for and wait_until methods can be used to wait for a value to be available and the is_ready

**Promise**

A Promise is used to reserve state, e.g. for a Method return value, that is subsequently shared between the providing and requiring applications using a Future.
The providing service uses the set_value or SetError methods to update the shared state so that it can be accessed by the requiring applications using get()

**Details**

    *enumeration*

    :cpp:enum:`ara::core::future_errc`

    :cpp:enum:`ara::core::future_status`

    *class*

    :cpp:class:`ara::core::FutureException`

    :cpp:class:`ara::core::Future\<T,E>`

    :cpp:class:`ara::core::Future\<void,E>`

    :cpp:class:`ara::core::Promise\<T,E>`

    :cpp:class:`ara::core::Promise\<void,E>`

    *type*

    :cpp:type:`ara::core::FutureErrorDomain::Errc`

    :cpp:type:`ara::core::FutureErrorDomain::Exception`


Utility
-------

Optional
^^^^^^^^

The Optional manages optional values, i.e. values that may or may not be present.
The existence can be evaluated during both compiletime and runtime.
The class provides the usual std::optional access to optional record elements of a Structure Implementation data type.

**Details**
    *class*

    :cpp:class:`ara::core::Optional\<T>`

Variant
^^^^^^^

Variant represents a type-safe union.

**Details**
    *class*

    :cpp:class:`ara::core::Variant\<Ts>`


Strings
-------

StringView
^^^^^^^^^^
The StringView type provides a constant (read-only) view over a character string.
As it is read-only the storage of the string remains owned by another object.
The class supports the usual std::string operations including iteration (begin, end, rbegin, etc.), query (size, length, empty etc.), search (find, etc.) and access (front, back, data, etc.)
Operations that attempt modify the underlying character string are not supported.
However, modifications of the StringView are possible.

**Details**
    *type*

    :cpp:type:`ara::core::StringView`

String
^^^^^^

The String type that provides a character string where the creating object owns the underlying storage.
The class supports the usual std::string operations including iteration (begin, end, rbegin, etc.),
query (size, length, empty etc.), search (find etc.) and access (front, back, data etc.)

**Detailed Design**
    *type*

    :cpp:type:`ara::core::BasicString\<Allocator>`

    :cpp:type:`ara::core::String`

Helper
------

InstanceSpecifier
^^^^^^^^^^^^^^^^^

The InstanceSpecifier type provides a object that is a run-time representation of a configuration object.
The constructor takes as a parameter the path to the configuration object.

**Detailed Design**
    *class*

    :cpp:class:`ara::core::InstanceSpecifier`


*****************************
Configuration and Integration
*****************************
Core types does not have any configuration.
To use the types respective header files have to be included.

For initilaization libraray needs to be linked.

******
HowTos
******

*ara::core::Initialize* and *ara::core::Deinitialize*
=====================================================

**If you want to use this feature, then you need to link against `libara-core.so`**

**For application developers**

.. code-block:: cpp
   :linenos:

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
            std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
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
            std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
            return 1;
         }

         return 0;
      }

**For library developers**

**Do not insert `const char * ` into the feature set** QCC will optimize in a way, where the object cannot be deleted and we get an error when destroying the set.

.. code-block:: cpp
   :linenos:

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

Deinitialization functions are invoked in the reverse order, that the inititialization functions returned DONE.

.. code-block:: cpp
   :linenos:

      extern "C" void ara_core_fcdeinit(ara::core::Result<void> *result)
      {
           /* ==================================== */
          /* Your FC deinit code should go here   */
          /* ==================================== */
          std::cout << "lib1: deinit invoked\n";
          *result = ara::core::Result{};
          return;
      }


*ara::core::Abort()*
====================

Calling Abort() will cause the program to terminate abnormally. It is vital to test whether the termination occurs as expected.

**Types of unsuccessful operations**

During the execution of an implementation of Adaptive Platform APIs, different abnormal conditions might be detected and need to be
handled and/or reported. Based on their nature, the following types of unsuccessful operations are distinguished within the Adaptive Platform:

1. **Semantics of an Error** An Error is the inability of an assumed-bug-free API function to fulfill its specified purpose; it is often a
   consequence of invalid and/or unexpected (i.e. possibly valid, but received in unexpected circumstances) input data. An Error is
   considered to be recoverable.

2. **Semantics of a Violation** A Violation is the consequence of failed pre- or post-conditions of internal state of the application framework.
   They are the Adaptive Platform's analog to a failed assertion. A Violation is considered to be non-recoverable.

3. **Semantics of a Corruption** A Corruption is the consequence of the corruption of a system resource, e.g. stack or heap overflow, or a
   hardware memory flaw (including even, for instance, a detected bit flip). A Corruption is considered to be non-recoverable.

4. **Semantics of a Failed Default Allocation** A failed default allocation is the inability of the framework's default memory allocation
   mechanism to satisfy an allocation request.

It is expected that a Violation or Corruption might occur during development of the framework, when new features are just coming
together, but will not be experienced by a user (i.e. an application developer), unless there is something seriously wrong in the system's
environment (e.g. faulty hardware: Corruption), or basic assumptions about resource requirements are violated (Violation), or possibly the
user runs the framework in a configuration that is not supported by its vendor (Violation).

**Handling of unsuccessful operations in the Adaptive Platform**

The types of unsuccessful operations defined above are to be treated in different ways.

1. **Handling of Errors:** An Error shall be returned from the function as an instance of ara::core::Result or ara::core::Future.

2. **Handling of Violations:** If a Violation is detected, then the operation shall be terminated by either:
   - throwing an exception that is not a subclass of ara::core::Exception
   - explicitly terminating the process abnormally via a call to ara::core::Abort

3. **Handling of Corruptions:** If a Corruption is detected, it shall result in unsuccessful process termination, in an implementation-defined
   way. It can either be abnormal or normal unsuccessful termination, depending on the implementation's ability to detect the Corruption and
   to react to it by cleaning up resources.

4. **Handling of failed default allocations:** A "failed default allocation" shall be treated the same as a Violation.

Following is an example on how to handle a violation using ara::core::Abort.

.. code-block:: cpp
   :name: handle-a-violation
   :emphasize-lines: 34
   :linenos:

      #include "ara/core/abort.h"

      bool checkIfUserExists(std::string userName)
      {
          database.connect();
          // Check if the user exists from the database and return true or false
          database.disconnect();
      }

      bool authenticate()
      {
          std::string userName = readUserInput();
          return checkIfUserExists(userName);
      }

      void LogIn()
      {
          std::cout << "Logging into the application...\n"
          std::cout << "Hello World\n";
      }

      void LogOut()
      {
          std::cout << "Logging out...\n";
      }

      int main()
      {
          ara::core::AbortHandler oldHandler = ara::core::SetAbortHandler(LogOut);
          static_cast<void>(oldHandler);

          if (!authenticate())
          {
              ara::core::Abort("User not found");
          }

          LogIn();

          // Visit profile

          LogOut();

          return 0;
      }

**How to write a custom AbortHandler**

ara::core::Abort halts the program execution when an exception handling error occurs. However, the way termination occurs can be changed by
defining a custom handler. This handler can be installed with ara::core::SetAbortHandler. It is invoked in turn when ara::core::Abort is called.

Following is an example on how to write a custom AbortHandler using ara::core::AbortHandler.

.. code-block:: cpp
   :name: write-custom-AbortHandler
   :emphasize-lines: 12
   :linenos:

      #include "ara/core/abort.h"

      // definition of custom AbortHandler
      void MyHandler() noexcept
      {
          std::cout << "Inside a custom AbortHandler\n";
      }

      int main()
      {
          // set new AbortHandler
          ara::core::AbortHandler oldHandler = ara::core::SetAbortHandler(MyHandler);
          static_cast<void>(oldHandler);

          double a = 10, b = 0, result;

          // Division of two numbers
          if (b == 0.0) {
              ara::core::Abort("Denominator cannot be zero");
          }

          result = a/b;
          std::cout << "Division of " << a << " by " << b << " is " << result << "\n";

          return 0;
      }

**Death Tests**

The Google C++ Testing Framework provides macros to set assertions and expectations on program termination.
*(ASSERT_DEATH, ASSERT_EXIT, EXPECT_DEATH, EXPECT_EXIT).*

Following is an example on how to use death tests to test ara::core::Abort() behavior.

.. code-block:: cpp
   :name: death-test-example
   :emphasize-lines: 9
   :linenos:

      #include <math.h>
      #include <ara/core/abort.h>
      #include "gtest/gtest.h"

      double square_root(double num)
      {
          if (num < 0.0)
          {
          ara::core::Abort("Error: Negative Input");
          }

          double result = sqrt(num);
          return result;
      }

      TEST(SquareRootDeathTest, ZeroAndNegativeNos) // Convention: test case name should end with "DeathTest"
      {
          ASSERT_EQ(0.0, square_root(0.0));
          ASSERT_DEATH(square_root(-22.0), "Error: Negative Input");
      }

For more information, please refer `How to write Death Tests`_.

*ara::core::ErrorDomain()*
==========================

**How to create ErrorDomain**

ara-core clients can create their own ErrorDomain for any of the Adaptive Applications. Following is an example on how
to create ErrorDomain subclass that can be used in a software module. In the below example <SN> stands for shortname of the
ApApplicationErrorDomain.

.. code-block:: cpp
   :name: create-error-domain
   :linenos:

      #include "ara/core/error_code.h"
      #include "ara/core/error_domain.h"
      #include "ara/core/exception.h"

      namespace my
      {

      enum class <SN>Errc : ara::core::ErrorDomain::CodeType
      {
          // ...
      };

      class <SN>Exception : public ara::core::Exception
      {
      public:
          <SN>Exception(ara::core::ErrorCode err) noexcept;
      };

      class <SN>ErrorDomain final : public ara::core::ErrorDomain
      {
      public:
          using Errc = <SN>Errc;
          using Exception = <SN>Exception;

          constexpr <SN>ErrorDomain() noexcept;

          const char* Name() const noexcept override;
          const char* Message(ara::core::ErrorDomain::CodeType errorCode)
             const noexcept override;
          void ThrowAsException(const ara::core::ErrorCode& errorCode) const
             noexcept(false) override;
      };

      constexpr const ara::core::ErrorDomain& Get<SN>ErrorDomain() noexcept;

      constexpr ara::core::ErrorCode MakeErrorCode(<SN>Errc code, ara::core::
         ErrorDomain::SupportDataType data) noexcept;

      } // namespace my

All error domains shall have a system-wide unique identifier that is represented as a 64-bit unsigned integer value.
The top 32 bits (i.e. bit #63..#32) are equal to 0xc000'0000 are reserved for vendor-specific error domains.
Bits #31..#16 hold the vendor's numerical identifier, and bits #15..#0 can be used by each vendor for error domain identifiers.
To know the Vendor ID list provided by AUTOSAR, please refer `AUTOSAR Vendor ID list`_.

*************
Miscellaneous
*************

String Type
===========

:warning: **For the String(size_type, CharT, Allocator) constructor, the Allocator object is NOT injected to the underlying basic_string class.**

This is due to an issue with the basic_string header from LLVM in the QNX 7.1 SDP, which is documented as part of Problem AZB1131 created to the BSP Team in bosch-cap.
Until such time the fix is received from QNX, this workaround will remain in place - meaning that the String object is always created with std::allocator<CharT>
instead of the user-injected Allocator object passed (if any).

StringView Type
===============

* Please ensure, as a developer, that the underlying data used to create the StringView type remains valid for its entire lifetime.
  Otherwise, this could lead to serious issues like invalid memory access errors - when the underlying data goes out of scope, and the StringView is still used.

* Creating a StringView from a String/std::string should be done with care, as any modification of the string might invalidate the StringView type.

Variant Type
============

* The variant type does not support arrays as an internal member.
  This can cause issues when initializing variants with C style strings, e.g:
  `Variant<std::string, const char*> var{"abc"};`
  In this case there could be an error (depending on the compiler), that there is no constructor.
  The workaround could be to add a `static_cast<const char*>("abc")`.

********
Glossary
********
* FC - Function Cluster

**********
References
**********

.. target-notes::

.. _`How to write Death Tests` : https://github.com/google/googletest/blob/main/docs/advanced.md#death-tests
.. _`AUTOSAR Vendor ID list` : https://www.autosar.org/about/vendorid/
