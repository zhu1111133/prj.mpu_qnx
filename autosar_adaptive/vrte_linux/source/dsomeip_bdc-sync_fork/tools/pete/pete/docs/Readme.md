# PETE Documentation

## General Information

Pete consists of several 'building blocks', which can be assembled together to provide
a testing framework. All building blocks put together form an 'environment'.

The run function in main.py provides a CLI to call PETE with a couple of arguments,
it then runs with a default, generic environment.

The package has the following sub-folders with python code:

- lib: All building blocks are inside of here
- scripts: Intermediate files which are directly callable from CLI, but also
  are used by the building blocks. These scripts are to be refactored into complete
  building blocks later
- test: A couple of tests for certain lib components and invoking PETE via CLI

If you want to know more about PETE's building blocks and how everything is connected to each other, there are two architecture diagrams available in this folder you can check out.

## Test Configuration

Tests consist of a test.json, which describes required files, apps & possibly daemons to run the test.
Additionally there is a machines.json which described how to deploy the files and start or connect to a target.
Last but not least there is also a possibility to define a separate json to include common files required by a group of tests.

We don't have any extensive docs or jsonschema yet to show all variables. Best take a look at our BT_Minimal test for
an example configuration of a test (see pete/test/main/BT_Minimal).

### Interface towards CMake

If you want to use PETE for a CMake project, it is recommended to integrate it by definined CTest targets inside of your CMake files.

A CMake module is not yet provided by PETE, so you have to add the following line manually for now in your project:

> set(PETE_RUN_CMD python3 "${path_to_pete}/main.py")

Make sure your test.json(.in) ends up in the build folder where the test executables are also built, e.g. by using configure_file for your json file. Then you can refer to this command inside of the add_test calls. CTest sets the CWD automatically to the right path without the need for further configuration.

> add_test(${THIS_TEST_NAME} ${PETE_RUN_CMD})

**HINT:**

You can use CMake's variable substitution to automatically set parameters like test names etc with the configure_file function. In order to not collide with PETE's variable substitution, which uses ${<var_name>} syntax, make sure to use CMake's laternative @-syntax.

> configure_file(test.json.in test.json @ONLY)

### Custom app attributes

**TODO: gtest, ctc**


## Test Execution

### Via CLI

You can use PETE's CLI to execute tests via a console.
To find out how to use it, call its help command:

> python3 <path_to_pete>/main.py --help

### Via CTest

If you have added your PETE tests as CTest targets as described above, you can
run CTest directly to execute your tests.

For example:

> cd build_; ctest -F -T Test -R <test_regex> -V -O CTestConsole.log

For more information please refer to the CTest documentation.
