StringTypes Tests
=================

.. test_spec:: VRTE_BT.StringTypes_BT.test_string_types
     :id: TS_BINARY_STRINGTYPES
     :status: accepted
     :tests: SWS_LOG_00051,  SB_LOG-FRAMEWORK-CORE, SB_LOG-FRAMEWORK-IF, PUB_LOG_LOGGING_INTERFACE_R21-11

     **Test Scope**

     | All the 4 different common string types i.e C-style const char*, const char* const,
     | std::string, CoreTypes String as well as StringView types are used to create Logger
     | objects by passing the context ID as the respective type. We then log each string type
     | as a message parameter to ensure the LogStream class supports it.

     **Test Design**

     | Individual test functions are implemented in a modular manner, one to log each
     | type as a message parameter and 4 functions corresponding to creation of Logger
     | objects with each String type passed to it. They are then collectively invoked
     | inside the main function. The control test set of regex patterns are specified
     | in the CMakeLists.txt file.

     **Expected Result**

     | All test-cases must pass successfully, without any errors reported.
     | The regular expression comparison against the control test set of regex patterns
     | mentioned in the CMakeLists.txt file must succeed, after being captured on console.

     Test cases
     ==========

     **Test case: StringTypes_WritesConstCharArr**

     Verifies:
          - Writes null terminated string into message

     **Test case: StringTypes_WritesConstCharConstArr**

     Verifies:
          - Writes null terminated const char array into message

     **Test case: StringTypes_WritesStandardString**

     Verifies:
          - Writes std::string into message

     **Test case: StringTypes_WritesCoreString**

     Verifies:
          - Writes ara::core::String into message

     **Test case: StringTypes_WritesCoreStringView**

     Verifies:
          - Writes ara::core::StringView into message


     ========= ===================================================================== ============================================================
     Test Step         Description                                                   Expected Result
     ========= ===================================================================== ============================================================
          1      Pytest framework is used for test verification.                       All test cases must pass successfully, without any errors
               Run command "pytest -s tests/VRTE_BT/StringTypes_BT/" reported.
     ========= ===================================================================== ============================================================
