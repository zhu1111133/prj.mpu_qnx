.. raw:: html

    <style> .red    {color:#CC4B3D; font-weight:bold;} </style>
    <style> .green  {color:#209157; font-weight:bold;} </style>
    <style> .blue   {color:#175D96; font-weight:bold;} </style>
    <style> .purple {color:#A84AC7; font-weight:bold;} </style>

.. role:: red
.. role:: green
.. role:: blue
.. role:: purple

.. _build-reference-label:

*****
Build
*****

The xAAP comes with a package-based build system which relies on **Conan** as the package management tool and **CMake** as the build file generator.

Package-based build means that the dependent Conan packages are installed **before** the build (compile and link) of the local files is started.

Please find the websites with the official documentation for both of these tools :

   - `Conan command reference <https://docs.conan.io/1/reference/commands.html>`_ 
   - `CMake documentation <https://cmake.org/cmake/help/latest/>`_ 

-----------------------------
Mandatory configuration files
-----------------------------

Each STM repository consists of a set of **mandatory** configuration files which are required for the build.

.. list-table:: Mandatory build configuration files and their purposes
   :widths: auto
   :header-rows: 1

   * - File
     - Purpose
   * - **CI pipeline file**
     - | Configuration file which is used by the automated CI pipeline.
       | This file contains repository specific configurations for each
       | of the pipeline stages (e.g. prepare, build, test, doc, deploy).
   * - **Conan recipe file**
     - | The Concan recipe file is used to define and describe how a
       | package is built and packaged. It contains the instructions
       | and metadata necessary for Conan to handle the package's
       | dependencies, build process, and packaging details.
   * - **Package dependency file**
     - | In the package dependency file all dependencies to other Conan
       | packages are defined. This file is imported by the Conan recipe
       | files if a repository hosts more than one of them.

The names of the mandatory configuration files are different throughout the STM repositories. Please find their names in the following table.

.. _build_configuration_files-reference-label:
.. list-table:: STM repositories and their build configuration files
   :widths: auto
   :header-rows: 1

   * - Repository
     - CI pipeline file
     - Conan recipe file
     - Package dependency file
     - Created Conan package
   * - stm-aap-state-manager-project-shared-platform
     - azure-pipelines_stm-aap-state-manager-project-shared-platform.yml
     - conanfile-daemon.py
     - conanfile_daemon_requirements.py
     - stm-project-daemon
   * - stm-project-shared-platform-if
     - azure-pipelines_stm-project-shared-platform-if.yml
     - conanfile.py
     - `-`
     - stm-project-if
   * - stm-aap-example-apps-shared-platform
     - azure-pipelines.yml
     - conanfile-apps.py
     - `-`
     - stm-test-prp-apps

----------
Toolchains
----------

There is a special Conan package **"system_variant_profiles"** which is mandatory for each xAAP build and therefore needs to be installed alongside the other dependent Conan packages.

The Conan package *system_variant_profiles* contains the configurations of the toolchains which are supported by xAAP.

A toolchain configuration consists of these kind of settings ...

   - operating system
   - architecture
   - compiler 
   - mandatory Conan packages containing **tools** and **SDKs** which are required for the build
   - free configurable Conan package specific options which are made available as CMake variables during the build

The xAAP supports toolchains for these operating systems and architectures.

**Operating systems**
   * QNX
   * Linux
   * QEMU

**Architectures**
   * x86_64
   * armv8

Currently (R24-04) the STM supports builds for the following toolchain configurations.
   * prp_class1_qnx_qemu_x86_VRTEonQNX.quality
   * prp_class1_linux_qemu_x86_VRTEonLinux.quality

------------
Build system
------------

The build system is based on the cross-platform build system generator **CMake** which uses a hierarchy of **CMakeLists.txt** files to define the build instructions.

For convenience reasons each STM repository makes use of the traditional build automation tool **Make** which relies on a file called **"Makefile"** to define the build instructions.

The *Makefile* defines various commands (also called **build targets**) that can be executed on the console to perform full or partial builds of the software.

The *Makefile* encapsulates the Conan commands to install the dependent Conan packages and finally trigger the build.

The build targets of the *Makefile* can be invoked via this pattern.

   .. code::

      > make <build target>

Each STM repository comes with its own *Makefile* and its own set of build targets. Please see the below tables which lists all available build targets for QNX and Linux.

.. _build_targets_qnx-reference-label:
.. list-table:: Build targets for QEMU based :red:`QNX` on x86_64
   :widths: auto
   :header-rows: 1

   * - Scope
     - Actions
     - stm-aap-state-manager-project-shared-platform
     - stm-project-shared-platform-if
     - stm-aap-example-apps-shared-platform
   * - :red:`Productive code`
     - | re-install dependencies
       | generate makefiles
       | build (also builds UT + CT code)
     - qnx
     - `-`
     - qnx
   * - :red:`Productive code`
     - | generate makefiles
       | build (also builds UT + CT code)
     - qnx-build
     - incremental
     - `-`
   * - :red:`Productive code`
     - build pre-generated makefiles
     - qnx-make
     - `-`
     - `-`
   * - :red:`Productive code`
     - re-install dependencies
     - qnx-install
     - `-`
     - `-`
   * - :red:`Productive code`
     - update dependencies
     - qnx-update-dependencies
     - `-`
     - `-`
   * - :green:`Unit tests`
     - | re-install dependencies
       | generate makefiles
       | build
       | create QEMU test environment
     - qnx-ut
     - `-`
     - `-`
   * - :green:`Unit tests`
     - | generate makefiles
       | build
       | create QEMU test environment
     - qnx-ut-build
     - `-`
     - `-`
   * - :green:`Unit tests`
     - re-install dependencies
     - qnx-ut-install
     - `-`
     - `-`
   * - :green:`Unit tests`
     - update dependencies
     - qnx-ut-update-dependencies
     - `-`
     - `-`
   * - :blue:`Component tests`
     - | re-install dependencies
       | generate makefiles
       | build
       | create QEMU test environment
     - qnx-ct
     - `-`
     - `-`
   * - :blue:`Component tests`
     - | generate makefiles
       | build
       | create QEMU test environment
     - qnx-ct-build
     - `-`
     - `-`
   * - :blue:`Component tests`
     - re-install dependencies
     - qnx-ct-install
     - `-`
     - `-`
   * - :blue:`Component tests`
     - update dependencies
     - qnx-ct-update-dependencies
     - `-`
     - `-`
   * - :purple:`Binary tests`
     - | re-install dependencies
       | generate makefiles
       | build
       | create QEMU test environment
     - qnx-bt
     - `-`
     - `-`
   * - :purple:`Binary tests`
     - | generate makefiles
       | build
       | create QEMU test environment
     - qnx-bt-build
     - `-`
     - `-`
   * - :purple:`Binary tests`
     - re-install dependencies
     - qnx-bt-install
     - `-`
     - `-`
   * - :purple:`Binary tests`
     - update dependencies
     - qnx-bt-update-dependencies
     - `-`
     - `-`

.. _build_targets_linux-reference-label:
.. list-table:: Build targets for QEMU based :red:`Linux` on x86_64
   :widths: auto
   :header-rows: 1

   * - Scope
     - Actions
     - stm-aap-state-manager-project-shared-platform
     - stm-project-shared-platform-if
     - stm-aap-example-apps-shared-platform
   * - :red:`Productive code`
     - | re-install dependencies
       | generate makefiles
       | build (also builds UT + CT code)
     - linux
     - `-`
     - linux
   * - :red:`Productive code`
     - | generate makefiles
       | build (also builds UT + CT code)
     - linux-build
     - `-`
     - incremental
   * - :red:`Productive code`
     - build pre-generated makefiles
     - linux-make
     - `-`
     - `-`
   * - :red:`Productive code`
     - re-install dependencies
     - linux-install
     - `-`
     - `-`
   * - :red:`Productive code`
     - update dependencies
     - linux-update-dependencies
     - `-`
     - `-`
   * - :green:`Unit tests`
     - | re-install dependencies
       | generate makefiles
       | build
       | create QEMU test environment
     - linux-ut
     - `-`
     - `-`
   * - :green:`Unit tests`
     - | generate makefiles
       | build
       | create QEMU test environment
     - linux-ut-build
     - `-`
     - `-`
   * - :green:`Unit tests`
     - re-install dependencies
     - linux-ut-install
     - `-`
     - `-`
   * - :green:`Unit tests`
     - update dependencies
     - linux-ut-update-dependencies
     - `-`
     - `-`
   * - :blue:`Component tests`
     - | re-install dependencies
       | generate makefiles
       | build
       | create QEMU test environment
     - linux-ct
     - `-`
     - `-`
   * - :blue:`Component tests`
     - | generate makefiles
       | build
       | create QEMU test environment
     - linux-ct-build
     - `-`
     - `-`
   * - :blue:`Component tests`
     - re-install dependencies
     - linux-ct-install
     - `-`
     - `-`
   * - :blue:`Component tests`
     - update dependencies
     - linux-ct-update-dependencies
     - `-`
     - `-`
   * - :purple:`Binary tests`
     - | re-install dependencies
       | generate makefiles
       | build
       | create QEMU test environment
     - linux-bt
     - `-`
     - `-`
   * - :purple:`Binary tests`
     - | generate makefiles
       | build
       | create QEMU test environment
     - linux-bt-build
     - `-`
     - `-`
   * - :purple:`Binary tests`
     - re-install dependencies
     - linux-bt-install
     - `-`
     - `-`
   * - :purple:`Binary tests`
     - update dependencies
     - linux-bt-update-dependencies
     - `-`
     - `-`

----

Click :ref:`here<sca-reference-label>` to continue with the next chapter **Static Code Analysis**.







