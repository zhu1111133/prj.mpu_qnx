Injection Component Tests
=========================

.. test_spec:: VRTE_SCT.Injection_SCT.test_injection
     :id: TS_COMPONENT_INJECTION
     :status: accepted
     :tests: SC_LOG_ADAPTER_R21-11, SC_LOG_ADAPTER_DLT

     **Test Scope**

     A DLT Client object is instantiated, by passing the host IP address and port no
     as cmd line arguments. Inside the main function, a Logger Context object created
     has its loglevel set to Info initially. We then use a DLT Control callback to set
     the context object's loglevel to Warn, and expect log messages of a lesser severity
     level to be filtered out when the regex comparison set via CMake is performed.

     **Test Design**

     Individual test functions are implemented in a modular manner, one to initialize the
     DLT client object and the other being the main function. The passed cmd line arguments
     are captured inside main() and used to create the DLT Client object. The control test
     set of regex patterns are specified in the CMakeLists.txt file.

     **Expected Result**

     All test-cases must pass successfully, without any errors reported.
     The regular expression comparison against the control test set of regex patterns
     mentioned in the CMakeLists.txt file must succeed, after being captured on console.
