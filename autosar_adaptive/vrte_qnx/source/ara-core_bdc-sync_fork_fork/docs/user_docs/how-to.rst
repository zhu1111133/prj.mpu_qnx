
#######
How-Tos
#######

.. _howto_init_framework:

******************************************
Initialization/De-initialization Framework
******************************************

.. hint::
    In order to use this feature, an application needs to link against ``libcore-types.so``.

Adaptive Application developers
===============================

.. code-block:: cpp
   :linenos:

      /* The following shall be added in the CMake file, if used as meta-build tooling -
       *
       * find_package(ara-core REQUIRED)
       * add_executable(main main.cpp)
       * target_link_libraries(main PRIVATE ${ARA_CORE_LIBRARIES})
       * target_include_directories(main PRIVATE ${ARA_CORE_INCLUDE_DIRS})
       *
       */

      #include <iostream>
      #include <ara/core/initialization.h>

      int main()
      {
         ara::core::Result<void> rt;

         /**
          * ara::core::Initialize() SHALL be called before all other ARA APIs,
          * according to the ARA specification.
          **/
         rt = ara::core::Initialize();
         if (rt.HasValue() == false)
         {
            ara::core::ErrorCode ec = rt.Error();
            /**
               * An error in Initialize is, according to the ARA specification, not recoverable.
               * This is an undefined state and ARA APIs SHALL not be called.
               **/
            std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
            return 1;
         }

         /* =================================== */
         /*   Application code should go here   */
         /* =================================== */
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

Library developers
==================

.. warning::
    Do not insert a ``const char *`` type into the feature-set referenced below.
    ``qcc`` will optimize this in a way where invoking the element destructor in the inserted object will throw, when destroying the set.
    Please convert the feature-set into a string before inserting.

.. important::
    Do **NOT** store the pointers passed to the ``ara_core_fcinit()`` function. These should only be considered valid until ``ara_core_fcinit()`` returns.

Initialization function/callback
--------------------------------

.. code-block:: cpp
   :linenos:

      #include <iostream>
      #include <ara/core/initialization.h>

      /**
      * This function will be called by ara::core::Initialize(), if it is part of a loaded
      * shared library. The feature set contains already loaded initialization features.
      *
      * The result is not returned directly, because returning a C++ type in an C function is not allowed.
      **/
      extern "C" void
      ara_core_fcinit(
         ara::core::Vector<ara::core::String>* features,
         ara::core::Result<ara::core::InitializationStatus> *result)
      {
          std::cout << "lib1: init invoked\n";

          ara::core::Vector<ara::core::String> needed{
              "lib2_feature_x",
          };

          /**
           * Check if all the features that are needed for the initialization are
           * present and return with DEP_NEEDED, if that is not the case.
           **/
          if (std::all_of(needed.cbegin(), needed.cend(), [features](ara::core::String s) {
                  return std::find(features->begin(), features->end(),s) != features->end();
              }))
          {
              /* ==================================== */
              /* Your FC init code should go here     */
              /* ==================================== */
              std::cout << "lib1: init\n";

              /** !!!
               * The ara::core::String here is important,
               * QCC optimization will cause exceptions if a string literal is passed!
               **/
              
              features->push_back(ara::core::String("libmylib_feature"));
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

De-initialization function/callback
-----------------------------------

.. code-block:: cpp
   :linenos:

      extern "C" void ara_core_fcdeinit(ara::core::Result<void> *result)
      {
          /* ==================================== */
          /* Your FC de-init code should go here  */
          /* ==================================== */
          std::cout << "lib1: deinit invoked\n";
          *result = ara::core::Result{};
          return;
      }

.. note::
    De-initialization functions are invoked in the reverse order that the initialization functions were traversed.


.. _howto_abort_framework:

**********************
AbortHandler Framework
**********************

- Calling ``ara::core::Abort()`` will cause the program to terminate abnormally.
- Therefore, it is vital to test whether the termination occurs as expected (in case of custom handler functions defined etc.)

Following is an example on how to handle a violation using ``ara::core::Abort()`` API:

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

Write a custom AbortHandler function
====================================

- ``ara::core::Abort()`` halts the program execution when an exception handling error occurs.
- However, the way termination occurs can be changed by defining a custom handler function.
- This handler can be installed with the ``ara::core::SetAbortHandler()`` API.
- The custom handler function is invoked when ``ara::core::Abort()`` is called.

Following is an example on how to write a custom AbortHandler function using the ``ara::core::AbortHandler`` type:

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

Death Tests
===========

- The Google C++ Testing Framework provides macros to set assertions and expectations on program termination.
- These are: ``ASSERT_DEATH``, ``ASSERT_EXIT``, ``EXPECT_DEATH`` and ``EXPECT_EXIT``.
- Such macros are beneficial when implementing tests for code-snippets that invoke the ``ara::core::Abort()`` API.

Following is an example on how to use death tests to test ``ara::core::Abort()`` behavior:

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


.. _howto_error_domains:

****************************
Creating custom ErrorDomains
****************************

- Users of the ARA platform and other platform services themselves can create their own specialization of :cpp:class:`ara::core::ErrorDomain`
- This is particularly useful when there is a need to define custom/application specific error-codes

.. hint::
    Please refer to our :ref:`dedicated section<error_domain_ids>` on AUTOSAR's guidelines for error-codes when creating
    custom error-domains, as well as the reserved list of IDs for function-clusters/stack-vendors etc.

This is described in further detail below:

Create a custom ErrorDomain
===========================

- All error domains shall have a system-wide unique identifier that is represented as a 64-bit unsigned integer value.
- The top 32 bits (i.e. bit #63..#32) equal to ``0xc000'0000`` are reserved for vendor-specific error domains.
- Bits #31..#16 hold the vendor's numerical identifier, and bits #15..#0 can be used by each vendor for error domain identifiers.

Following is an example on how to create a custom ``ErrorDomain`` subclass. In the below example ``<SN>`` stands for shortname of the ``ApplicationErrorDomain``.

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

.. hint::
    To know the Vendor ID list provided by AUTOSAR, please refer `AUTOSAR Vendor ID list`_.


*****************************
Custom Memory Allocator Usage
*****************************

Please refer to the Product Documentation section on :ref:`product_doc_allocators`.


**********
References
**********

.. target-notes::

.. _`How to write Death Tests` : https://github.com/google/googletest/blob/main/docs/advanced.md#death-tests
.. _`AUTOSAR Vendor ID list` : https://www.autosar.org/about/partners/vendor-id
