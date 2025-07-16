---------------------------------------------------------
Short HOWTO for debugging UTs and CTs in a QNX image:
---------------------------------------------------------

---------------------------------------------------------
Prerequisites:
---------------------------------------------------------

- Install the VS Code extensions "Command Variable" and "Tasks Shell Input"
- Merge the contents of launch_template.json into your .vscode folder's launch.json
-> Make sure that the variable "miDebuggerPath" is set to a valid gdb path
- Merge the contents of tasks_template.json into your .vscode folder's tasks.json


---------------------------------------------------------
Debugging a test:
---------------------------------------------------------

- Start the Task "qemu (re-)start"
  (this will open a QNX VM and keep it running in the background)
- Open a file within the test you want to debug
- Go to the Run Menu (Ctrl+Shift+D)
- Run "GDB: Build & Debug Test in QEMU"
  (this will build a DEBUG variant of the current test, launch it and break at its main function)

While the QNX image for debugging is running, you will not be able to run the tests via do_exm_tests.sh.
You can shut down the QNX image by running the task "qemu kill"