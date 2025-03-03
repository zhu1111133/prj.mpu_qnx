# Templates for VS Code

Here are some templates to make your life easier ;-)
The files need to be located in {workSpaceFolder}/.vscode


cmake-kits.json:
----------------

This file helps for seamless integration of QNX and the CMake extensions of VSCode.
Make sure you also start VSCode with QNX environment variables set, otherwise it won't work.

Example for a "vscode_start_qnx.sh" script:

'bash -c '. /${my_qnx_sdk}/qnxsdp-env.sh; /usr/share/code/code' &'


tasks.json:
-----------

Currently contains some example tasks for running tests and a docker task for sphinx-build.
Shortcut for running tasks: CTRL+SHIFT+P -> "Tasks: Run Task"