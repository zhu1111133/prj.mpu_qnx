.. _`project-configuration-example`:

***************************************
Step by step project configuration
***************************************

.. warning:: chapter under construction...

The section will guide the user to configure ExM and start a binary in XAAP environment.

**Pre-requisite:**

    #. XAAP environment is installed.
    #. User can successfully run the XAAP image on target
    #. User is able to transfer files onto the target
    #. QNX/Yocto build toolchain is available
    #. Corresponding version of XAAP Adaptive Studio is installed.
    
Step 1. Compile the given application for the target hardware and OS. Let’s call the binary as "HelloWorld".

Step 2. Copy the binary "HelloWorld" to the target hardware to a valid path e.g. /opt/vrte/usr/bin using QNX Momentics or SCP.

Step 3. Use ExM Editor tool to configure the "HelloWorld" process

    * Open the Execution Manager tool in XAAP Adaptive Studio
    * Configure a new executable and provide the full path e.g. /opt/vrte/usr/bin/HelloWorld
    * Create a new process and refer to the above executable
    * Link to a Function Group state
    * Run the generator for creating the generated manifest

.. note::
    For more information on how to use ExM Editor, please refer to this `Link <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-AdaptiveTooling/vrte-adaptive-studio/ud-edtr-exm.html>`_.

Step 4. Copy the generated binaries (generated manifests) to your target.

.. note::
    A sample ExM configuration is delivered along with XAAP release. Please contact XAAP integrators for more details.

Step 5. Copy and replace libExMConfig.so on target location e.g. /opt/vrte/lib
    
.. note:: 
    For more information about this library see :ref:`here<exm-daemon-config>`.