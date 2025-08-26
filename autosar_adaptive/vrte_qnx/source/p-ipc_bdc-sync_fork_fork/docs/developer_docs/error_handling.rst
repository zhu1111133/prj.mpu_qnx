***********************
Error Handling
***********************

Errors happen due to

- Invalid or unexpected inputs
- Lack of resources (static, dynamic)
- Errors in external functions (typically also lack of resources)

Such errors may arise under various circumstances:

- In a user-induced call

  - ctor (RAII)
  - normal function call

- In a standalone daemon
- In the user process, but in some background thread
  
Error reporting
===============

Main paradigm is to forward error reports as high up as possible.
Thus, wherever possible:

- Use the centrally defined ``ReturnCode`` whenever an error is possible in a function. 

  - Use variable references as outvars in case you need an additional output (we don't have a decent ``Result<>`` type (yet)).
  - This includes the user API.

- Make sure the error code exactly locates the error in a given program path.

  - If not, add a new ``ReturnCode`` with a descriptive name.

- If you can't report (you're in a ctor, in the main loop of a thread) then crash with ``utils::ErrorHandler::CriticalError(type, descripton, returnCode);``.

- There may be circumstances where an immediate crash is more reasonable than returning an error, e.g. in case of a POSIX error. If so, do.

Logging
========

Log messages are mainly meant for two reasons:

- Providing information to the user, especially in case of errors
- Providing debugging and testing information to developers

Finding the right level and granularity of log messages is challenging, but we try to give some basic rules:

- Always use the macros provided in Logger.hpp, e.g. ```LogError() << "My error message.";```.
- Messages directed to the user (e.g. when crashing) shall give a precise indication of the cause, and of potential fixes.
- In case of unrecoverable error don't use ``LogFatal()`` directly, instead use ``ErrorHandler::CriticalError`` with a description of the issue. The ``ErrorHandler::CriticalError`` will print the description with ``LogFatal()`` and it will abort() afterwards.
- In general, there shall be no nominal and periodic log messages, they just clutter the console.
- In lower level functions, don't log if the ``ReturnCode`` says everything.
- In lower level functions, log if there's local data available which is useful for debugging.
- In lower level functions, be careful with ``LogError()``, it may not be an error for the user.
- Use ``LogInfo()`` only in cases where certain "one time" things succeeded which are not obvious, e.g. registering something.
