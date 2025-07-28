.. _RST Integration:

#############################
Configuration and Integration
#############################

*******
Purpose
*******

The purpose of this document is to provide a brief on how ara::iam module can be built, configured and deployed in the system.


*******************
Supported Platforms
*******************

The following table shows all currently supported platforms:

+------------------------+------------------------------+
| Processor architecture | Operating System / Toolchain |
+------------------------+------------------------------+
| x86-64                 | QNX 7.1                      |
+------------------------+------------------------------+
| x86-64                 | Linux                        |
+------------------------+------------------------------+
| aarch-64               | QNX 7.1                      |
+------------------------+------------------------------+
| aarch-64               | Linux                        |
+------------------------+------------------------------+


******************
Build Instructions
******************

The software build is based on the Conan & CMake tooling. The following tools are required:

* Conan
* CMake (at least version 3.13)
* QNX build environment (for QNX variant)

==============
Build Commands
==============

.. code-block:: bash

   # Conan Install (QNX Variant)
   conan install conanfile.py -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality

   # Build:
   conan build conanfile.py

===================
Generated Artefacts
===================

The following folders and artifacts are generated upon build and shipped as deliverables:

+-----------------+----------------------------------------------------------------------------+
| *Folder*        | *Content*                                                                  |
+-----------------+----------------------------------------------------------------------------+
| include         | Public header files for use by PEP                                         |
+-----------------+----------------------------------------------------------------------------+
| integration     | Rule set for integration                                                   |
+-----------------+----------------------------------------------------------------------------+
| lib             | libiam.so                                                                  |
+-----------------+----------------------------------------------------------------------------+
| share           | Test applications and test data                                            |
+-----------------+----------------------------------------------------------------------------+
| studioartifacts | Support files for the Adaptive Studio                                      |
+-----------------+----------------------------------------------------------------------------+


*********************
Execution and Testing
*********************


==================================
Running the Tests (EcuCfg Variant)
==================================


*************************
Configuration of Grants
*************************
