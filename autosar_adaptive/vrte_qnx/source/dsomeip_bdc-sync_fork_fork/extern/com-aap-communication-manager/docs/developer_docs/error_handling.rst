***********************
Error Handling
***********************

Here you can find some usefull information about logging errors.


Logging
========

Log messages are mainly meant for two reasons:

- Providing information to the user, especially in case of errors
- Providing debugging and testing information to developers

- For logging errors, we use ara::log interface:

  - Depending on whether we are working in generic com parts or some/ip-specific parts, we use a logger from utils or from someip namespace.

- We can put the using directives for easier access in cpp files or in class declarations:

  - using Logger = com::someip::Logger; or
  - using Logger = com::utils::Logger;

- Example invocations then look like this:

  - Logger::GetInstance().LogError() << "MyError";
