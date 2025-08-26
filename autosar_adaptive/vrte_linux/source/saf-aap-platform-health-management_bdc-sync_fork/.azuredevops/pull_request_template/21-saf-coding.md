# SAF Team Extended Coding Checklist

## Code Implementation checklist in SAF team

- [ ] Check for usage of noexcept and noexcept(false).
- [ ] Check for usage of "const" in class members.
- [ ] Check for data race conditions in multithreaded code.
- [ ] Check for instances of nullptr.
- [ ] Check the usage of heap memory after initialization.
- [ ] Check if no additional warnings are thrown for documentation generation.
- [ ] Check if destructors do not have potential "throw" scenarios.
- [ ] Check if APIs in headers are fully documented.
- [ ] Check if naming conventions are followed in code.

## Logging Checklist in SAF team

SAF Team specific checklist for log messages.

- [ ] Use of log levels as specified by Log&Trace module.
- [ ] The "message header"/"message footer" is provided.
- [ ] Log messages are easy to understand by users.
- [ ] Log messages convey sufficient information to users.
- [ ] All "state" changes are mentioned in captials.
- [ ] The log messages do not cause spamming
- [ ] The log message length is <= 293 characters (300 bytes)

<!-- Hints:
    - Refer https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-DevelopmentSupport/log-framework-if/develop-vrte/docs/product_doc/product_doc.html
        regarding information on logging 
    - https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-DevelopmentSupport/log-framework-if/develop-vrte/docs/detailed_design/dd_form_src.html?highlight=300#_CPPv4N3ara3log17kLogBufMaxMsgSizeE -->
