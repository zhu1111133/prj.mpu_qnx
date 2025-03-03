*****************************************
Using the local QNX debugging environment
*****************************************

Short intro
===========

In SOME/IP team, there was developed a mini local QNX debugging and testing environment, which will serve as a good tool in the future 
whenever you might want to reproduce or create complex scenarios that would have been easier, initially, to illustrate, locally, 
without SOME/IP library dependencies.

This documentation focuses on the biggest need that our team would have in most of the cases, but **see final remarks** for how the environment
could be used for other types of executables (posibbly written in bash, for example).

General Aspects
===============

The environment consists of a series of scripts, which are used for different tasks. The main flow is the following:

.. uml:: interacting_with_QNX_local_debugging_env.puml

Practical Demo
==============

Let us consider that we want to run a client - server pair of C++ programs. Let's see, step by step, how to do this.

Step 1. Turn on the containers (UT build and run)
*************************************************

Following (usual) commands:

.. code:: bash

    ./dev/ut/build/start_container.sh
    ./dev/ut/run/start_container.sh


Step 2. Enter build container and run the build script, with all programs you need.
***********************************************************************************

For simplification, at this step, assume that programs will be `client.cpp` and `server.cpp`,
put in the root of the repository (tipically, `$HOME/dsomeip`).

Enter the UT build container:

.. code:: bash

    ./dev/ut/build/enter_container.sh


Call (**inside the _build_ container**) the build script (if you have placed the scripts somewhere else, please mention their full path):

.. code:: bash

    sh ./dev/debug/qnx-local-env/build_env.sh client.cpp server.cpp

Afterwards, make sure you build **at least one UT** of your choice, **on QNX**; it needs to be built so the QEMU image can start.

.. code:: bash

    ./dev/ut/build/ut_build.sh qnx # this makes scripts run under QNX image


Now, open a new tab for the next operations.

Step 3. Turn on the QEMU image
******************************

Call the script that does that. You **do not** have to be inside run container.

.. code:: bash

    sh ./dev/debug/qnx-local-env/start_QEMU_image.sh


Step 4. Upload the executables
******************************

Call the script that does that. You **do not** have to be inside run container.

.. code:: bash

    ./dev/debug/qnx-local-env/upload_env.sh

This will go through every generated source file (they are generated under `tests/VRTE_UT/scripts/prp_class1_qnx_x86/VRTEonQNX/`). 
They are named after the following convention: `exec_{src_name}` (but without the `.cpp` extension), where `src_name`
is the name of the corresponding program.


Step 5. Run the programs
************************

Open 2 different tabs (for this scenario, since you have 2 executables), and call the script that does that. You **do not** have 
to be inside run container.

.. code:: bash

    ./dev/debug/qnx-local-env/run_env.sh server # tab 1: server side
    ./dev/debug/qnx-local-env/run_env.sh client # tab 2: client side


Let the programs run, and when they finish or you stop them, run script is automatically stopped as well. 
Nonetheless, at the end of execution, you will see under `_build/`, also the reports collected from the run of the scripts,
in the following format: `report_{executable_name}_{time_of_execution}.log`.

Final remarks 
=============

It is important to know that you can run also bash scripts inside QNX QEMU image (so under QNX OS) by using this local
environment and some additional steps.
Follow the steps above, except the one reffering to building the scripts. Bash is interpreted so no need to build `sh` scripts.
Follow step 3, exactly the same (with same precondition from step 2: at least one UT succesfully built so QNX QEMU is active and ready).
Follow step 4 (move the script into the desired folder - that is `tests/VRTE_UT/scripts/prp_class1_qnx_qemu_x86/VRTEonQNX/`,
name it `exec_{your_script_name}.sh`, use the `upload_env` folder to upload it, and then enter into the image and execute it).
Simply put:

.. code:: bash

    # outside any container (assuming sh script is already moved and named properly in the folder mentioned above)
    ./dev/debug/qnx-local-env/upload_env.sh # upload the script
    ./dev/debug/qnx-local-env/run_env.sh # no argument means that you enter in SSH session directly and send commands to QEMU image
    # inside SSH image
    sh /exec_{your_script_name}.sh <your-script-arguments>
    # ... any other commands you might want to try under QNX OS
    exit # leave SSH session (attention! this does not close the QEMU image!)

One important known limitation is that this only works for bash scripts and C++ programs, since QNX does not offer (at this moment and in 
our project) another types of interpreters or compilers.
