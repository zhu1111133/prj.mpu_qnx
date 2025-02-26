..
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


Dynamic Loading of Plugins/Adapters
=====================================

In this section we provide a short overview about loading of Plugins/Adapters.


Creating a Plugin/Adapter
-------------------------


Plugin/Adapter Template Generator
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. warning::
   TODO

Do it by your own
~~~~~~~~~~~~~~~~~

Since we are using :term:`CMake` as generator you need to create a ``CMakeLists.txt`` file.
An example can be seen in the following figure.

.. code-block:: cmake
   :caption: Example CMake file.
   :linenos:

   # \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
   #
   # The version number. Name of the project
   project (dia_plugin_MyName VERSION 0.1.0)
   # ################################################################
   # add some default settings
   # ################################################################
   include (${PROJECT_SOURCE_DIR}/../CMakeModules/default.cmake)
   include (${PROJECT_SOURCE_DIR}/../CMakeModules/doxygen.cmake)
   include (${PROJECT_SOURCE_DIR}/../CMakeModules/helpers.cmake)
   # ################################################################
   # Header Files
   # ################################################################
   set (
      SOURCE_H
      my_file_1.h
   )
   # ################################################################
   # Source Files
   # ################################################################
   set (
      SOURCE_CPP
      my_file_1.cpp
   )
   # ################################################################
   # FSM Source Files with compile parameter
   # ENTRY (single line example):
   #   FileNameOfTheFsm.fsm "--protected_interface --SMC_CompilerOptions --...."
   # ################################################################
   set (
      SOURCE_FSM
      my_fsm_file_3_options.fsm "--protected_interface --use_factory_method --trace_callbacks"
      my_fsm_file_no_option.fsm ""
   )
   # ################################################################
   # Set Information
   # ################################################################
   DIAG_Plugin_Declare_V2 (
      MAPNAME                 "PLUGIN_MY_NAME"
      NAMESPACE               "my_namespace"
      TYPE                    "PLUGIN"
      ENTRY_CLASS_FILE_NAME   "dia_file_1"
      ENTRY_OBJECT_CLASS_NAME "file"
      RUNTIME_DEPENDENCIES    "dia_coreplugin_dem_base"
      INCLUDE_DEPENDENCIES    "dia_coreplugin_engine"
   )

In line ``4`` we set the name and version for the project and thus, for the plugin or adapter respectively. This name will 
be used later for the name of the library. In lines ``8`` to ``10`` we include auxiliary files. We will use this helper
for Doxygen, documentation and many more. In line ``14`` to ``17`` we set the header files for this plugin/adapter 
and in line ``21`` to ``24`` we set the source files.

Within line ``25`` to ``35`` we define the FSM files used and provided by this plugin. A line consists of the name of the FSM file (you have to
use the extension :code:`.fsm`) followed by a string with the compile option passed to the SMC Generator Tool.

The most important part for the extension configuration comes in lines ``36`` to ``48``. A detailed overview of parameters 
with their default values (if the parameter is not provided) is shown in the following table.


.. list-table:: Plugin/Adapter configuration
   :widths: 25 50 25
   :header-rows: 1

   * - Setting Name
     - Description
     - Default Value
   * - MAPNAME
     - Name of the Map used to configure this Plugin/Adapter (FeatureToggles)
     - NOT DEFINED
   * - NAMESPACE
     - NAMESPACE of the Plugin/Adapter used inside dynamic loader wrapper.
     - PROJECT_NAME [1]_
   * - TYPE
     - Adapter or Plugin
     - The type is extracted from the PROJECT_NAME [1]_
   * - ENTRY_CLASS_FILE_NAME
     - Name of the Class file which is the entry point for Plugin/Adapter
     - PROJECT_NAME [1]_ without starting: `dia_`
   * - ENTRY_OBJECT_CLASS_NAME
     - Name of the Class object which is the entry point for Plugin/Adapter
     - PROJECT_NAME [1]_ without starting: `dia_`
   * - RUNTIME_DEPENDENCIES
     - Name of Plugins this Plugin depends on (runtime). E.g. ``dia_coreplugin_dem_base``. The Plugin we depend on will be loaded before.
     - `EMPTY STRING`
   * - INCLUDE_DEPENDENCIES
     - Name of Plugins this Plugin depends on (include level). E.g. ``dia_coreplugin_engine``.
     - `EMPTY STRING`


.. [1] CMake variable