##################
Integration Manual
##################

This manual describes the integration of flatcfg into another executable or library.

.. note:: This manual describes neither the usage of Adaptive Studio nor the creation/adaption of the DSL.

.. note:: Migration guides can be found at the bottom of this page.

*****
Setup
*****

This describes the setup of flatcfg/flatbuffers in the build system.

Conan
=====

In ``conanfile.py`` add the following (versions may be different!):

- In the function ``def requirements(self):`` add:

  .. code:: python
  
     self.requires("flatcfg-lib/[^5.0.0]@vrte-ci/stable")

- The flatbuffers generation tool is now part of vrte_fs; in the function ``def build_requirements(self):`` add:
  
  .. code:: python
  
     self.build_requires("vrte_fs_processor_cli/[^10.12.0]@vrte-ci/stable")


.. _`flatcfg_generator_cmake`:

CMake
=====

See detailed description here:
`VRTEB FS CLI Wiki <https://dev.azure.com/bosch-denso-common/VRTE-AdaptiveTooling/_wiki/wikis/VRTE-AdaptiveTooling.wiki/5773/FLATC-Support>`_
and
`VRTEB Documentation <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-AdaptiveTooling/vrte-adaptive-build-doc/ud-cmake_modules-vrteb_fs_cli.html?highlight=flatc#vrteb-generate-ecucfg>`_

The important CMake function to make note of is ``vrteb_ecucfg_generate``.

*****
Usage
*****

.. note::
   The .ecucfgdsl format uses the directive ``structure (FC, X.Y, "info")`` to declare the DSL format, which is
   directly transformed into a FlatBuffer schema (.fbs) file.

   An example would be ``structure (STR, 4.1, "draft")``.

   In the documentation below, ``<FC>`` shall refer to the first parameter to ``structure`` as is (e.g. ``STR``) and
   ``<fc>`` shall refer to ``<FC>`` but converted to lower-case (e.g. ``str``).

The following headers have to be included:

.. code:: cpp
    
   // FlatCfg header - always needed
   #include "flatcfg/flatcfg.h"

   // One or more headers for the configuration
   // (These are generated with vrteb_generate_ecucfg before)
   #include "<fc>_flatcfg_generated.h"
    
   // Example
   #include "str_flatcfg_generated.h"

Prepare and load a configuration:

- First it has to ensured that the environment-variable ``ECUCFG_ENV_VAR_ROOTFOLDER`` is set.
  This can be done via ExM, directly on command line before calling the application.
  For the example it is done in the application itself, which will **not** work if there are libraries that also use flatcfg!

  .. code:: cpp

     setenv("ECUCFG_ENV_VAR_ROOTFOLDER", "<path where the .bin files are located>", 1);

  .. important:: 
     
     ``ECUCFG_ENV_VAR_ROOTFOLDER`` will be used as it is. That means, nothing will be prepended or appended!

     (In old EcuCfg, the AR-Version was appended. This is **not** done anymore)

- Then the FlatCfg can be instantiated

  .. code:: cpp

     // Create a flatcfg for the function cluster
     // The parameter type is defined in the generated header file
     flatcfg::FlatCfg myFlatCfg(flatbuffers::vrte::<FC>{});

     // Example
     flatcfg::FlatCfg strFlatCfg(flatbuffers::vrte::STR{});

  More information about this parameter type can be found in the FlatBuffers documentation.
  Currently this is a ``README.md`` file in the `FlatBuffers repo <https://dev.azure.com/bosch-denso-common/VRTE-EcuConfiguration/_git/flatbuffers?path=/readme.md>`_
  (make sure to set the correct branch).

- Once the FlatCfg is there, the list of available SWCLs (configurations) can be retrieved
  (This is needed before the first load shall happen - it may be repeated when the configurations have been updated)

  .. code:: cpp

     // Get the list of SWClusters that are available for the function cluster
     Result<Vector<String>> listSwClusters = myFlatCfg.getSwClusterList();

- The application has to choose the right SWCL and load it
  (Multiple configurations can be loaded by performing the ``load(<swcl>)`` multiple times)

  .. code:: cpp

     // Select one SWCL to load - how this is done is up to the application
     String swClusterToLoad = listSwClusters.Value()[0];

     // Load the configuration for the selected SWCluster
     Result<std::shared_ptr<void>> configResult = myFlatCfg.load(swClusterToLoad);

- After the call of ``load()`` the configuration is in the memory and has to be "converted" (cast) to the flatbuffer structure

  .. code:: cpp
     
     const <FC>FlatBuffer::<FC>EcuCfg* flatbuf = <FC>FlatBuffer::Get<FC>EcuCfg(configResult.Value().get());

     // Example
     const STRFlatBuffer::STREcuCfg* strFB = STRFlatBuffer::GetSTREcuCfg(configResult.Value().get());

- Now the configuration can be read from `flatbuf` (and `strFB`)
  eg. get the version

  .. code:: cpp
  
     std::cout << "Version of the config: " << flatbuf->versionMajor() << "." << flatbuf->versionMinor() << std::endl;


Error Codes
===========

The following error codes have been defined. Details on which functions return which error codes can be found in the :doc:`../detailed_design/detailed_design`

* ``FlatCfgErrorCode::kNotInitialized`` - FlatCfg was not initialized before another function was called
* ``FlatCfgErrorCode::kGeneric`` - Generic internal error
* ``FlatCfgErrorCode::kParameter`` - Parameter error
* ``FlatCfgErrorCode::kInvalidConfigPath`` - Root path to the configuration files is invalid
* ``FlatCfgErrorCode::kInvalidFileName`` - Found filename that does not conform to the naming rules
* ``FlatCfgErrorCode::kConfigFiles`` - Handling the config files resulted in an error
* ``FlatCfgErrorCode::kMultipleProcessesInPath`` - Configuration folder contains configurations for more than one process
* ``FlatCfgErrorCode::kMemoryAllocationFailed`` - Failed to allocate memory
* ``FlatCfgErrorCode::kMemoryAlreadyAllocated`` - Memory is already allocated
* ``FlatCfgErrorCode::kInvalidSWCLName`` - Invalid SWCluster name
* ``FlatCfgErrorCode::kFileNotFound`` - File not found
* ``FlatCfgErrorCode::kFileEmpty`` - File is empty
* ``FlatCfgErrorCode::kFileAccessError`` - File access error
* ``FlatCfgErrorCode::kInvalidBinaryFormat`` - Invalid binary format
* ``FlatCfgErrorCode::kBadName`` - Unexpected function cluster name
* ``FlatCfgErrorCode::kBadVersionMajor`` - Unexpected major version
* ``FlatCfgErrorCode::kBadVersionMinor`` - Unexpected minor version
* ``FlatCfgErrorCode::kUnknown`` - An unknown error occurred

***************
Migration Guide
***************

This section describes how to migrate to new major versions of this library.

v3 -> v4
========

.. warning::

   The requirements imposed on your ``.fbs`` files by the FlatBuffers compiler (flatc) have changed. The FC name may no
   longer contain an underscore; it may only contain latin upper-case characters, [A-Z].

   The FC name is directly derived from the FC name passed to ``structure ( ... )`` in your ``.ecucfgdsl`` file, so that
   is where you will need to modify it.

   Bear in mind that this will also affect the names of your ``_flatcfg.fbs``, ``_flatcfg.json``, ``_flatcfg.bin``, and
   ``_flatcfg_generated.h`` files, all of which are prefixed with a lower-case version of your FC name.

   It will also affect the names of the types and functions in your generated header file, which use the original FC
   name (i.e. upper-case, not lower-case), including the type of the object passed to ``FlatCfg``'s constructor.

- To update to ``v4``, in the function ``def requirements(self):`` you will need to add:

  .. code:: python

     self.requires("flatcfg-lib/[^4.0.0]@vrte-ci/stable")

- In the function ``def build_requirements(self):`` you will need to add:

  .. code:: python

     self.build_requires("flatbuffers/[^4.0.0]@vrte-ci/stable")

  This ensures that your generated header file will be compatible with the updated API.

- The ``FlatCfg`` constructor API has changed:

  Previously the API was as below:

  .. code:: cpp

     // old template
     FlatCfg::FlatCfg("<fc>");

     // old example
     FlatCfg::FlatCfg("str");

  Now the API takes a custom type as a parameter:

  .. code:: cpp

     // new template
     FlatCfg::FlatCfg(flatbuffers::vrte::<FC>{});

     // new example
     FlatCfg::FlatCfg(flatbuffers::vrte::STR{});

  This type will be available from your FC's generated header file. It does not need to be manually defined or declared,
  and no other code change is needed to make it available.

- Additional errors can now be returned from ``FlatCfg::load(...)``:

  ``FlatCfg::load(...)`` will now validate the binary file against compile time information derived from the generated
  header file.

  The following error codes have been added to deal with potential issues:

  - ``kInvalidBinaryFormat`` -> binary format of file incompatible with expected FlatBuffers schema
  - ``kBadName`` -> FC name parsed from binary file does not match FC name in generated header file
  - ``kBadVersionMajor`` -> FC versionMajor parsed from binary file does not match FC versionMajor in generated header file
  - ``kBadVersionMinor`` -> FC versionMinor parsed from binary file does not match FC versionMinor in generated header file
