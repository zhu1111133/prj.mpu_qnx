Some json templates for putting into the .vscode folder:


c_cpp_properties.json:
----------------------

Sets the compiler to be the QNX gcc compiler for finding system includes.
Make sure to have the QNX environment variables set when starting VS Code,
for example by starting VS Code with this script:

'start_vs_code_7_1.sh':
bash -c '. /home/$USER/.depdl/qnx-sdk-7.1.0-platform-20210215-v1/qnxsdp-env.sh; /usr/share/code/code' &


launch.json:
------------

Contains an example to launch the python test framework for a specific test (test name given via cwd paramater).
This is helpful if you want to debug the python code, which would not be possible when invoking it via ctest.


tasks.json:
-----------

Includes some tasks with hard-coded settings & problem matchers for VS Code, e.g.:

- "test build": Build and/or run a test via do_com_tests.sh
  for the problems view of VS Code
- "build x86_64": Build everything via do_com_tests.sh
- "CTest: Run some test": Run some test(s) via ctest and the python test framework (needs to be already built)
