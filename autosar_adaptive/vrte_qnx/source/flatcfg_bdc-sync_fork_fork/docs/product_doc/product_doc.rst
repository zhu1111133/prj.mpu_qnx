#####################
Product Documentation
#####################

************
Introduction
************

FlatCfg offers mechanism to other *Functional Cluster*\ s to read their specific configuration.
The centerpiece of FlatCfg is the open-source component Google FlatBuffers. 

FlatCfg act only as a generic data provider, without any knowledge about content.

The content of the functional cluster specific configuration is specified by the AUTOSAR in TPS Manifest.
AUTOSAR didn't specify in detail how the configuration is extracted, deployed and used by the functional clusters.

AUTOSAR data model is too complex for direct deployment and processing on the target, 
therefore each functional cluster have to define its own simplifed data model and set of transformation rules.
This can be done with EcuCfg Domain Specific Language. 
`See tutorial. <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-AdaptiveTooling/vrte-adaptive-studio/temp_in/ecucfgdsl.html>`_

DSL compiler embedded in the VRTE Adaptive Studio will produce FlatBuffers schema and corresponding data file in json format. 
Using AUTOSAR data model (arxml file(s)) and EcuCfg DSL file as input. 
In next stage binary file with data and C++ interface are generated with FlatBuffers compiler (flatc)

.. figure:: img/flatcfg_data_workflow.png

In order to simplify the generation process for users, VRTEB offers cmake wrapper which combines both tool and provide convenient fucntion. 
`Documentation of vrteb_generate_ecucfg. <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-AdaptiveTooling/vrte-adaptive-build-doc/ud-cmake_modules-vrteb_fs_cli.html#vrteb-generate-ecucfg>`_

FlatCfg functional cluster is implemented and deployed as shared library.

***********
Interaction
***********

FlatCfg is implemented as state-less library, there is neither initialization nor finalization of the library required.
The user of the library must identify himself during construction of the FlatCfg object. Provided information is used to match the
configuration files which are associated with the user (Functional cluster)

All APIs can be called multiple times, each call will reflect actual status of the files in filesystem.
This can be used during update, where user can have both, old and new version of the configuration at the same time.

*******************************
Features / Main Functionalities
*******************************

Memory management 
#################

FlatCfg will dynamically allocate memory required for the requested buffer and return shared pointer to the user.
Memory is released implicitly when last object was destroyed or explicitly by calling reset() function.

Loading of FlatBuffers
######################

FlatCfg will identify which files are relevant for the user based on the identification during object creation and predefined pattern for file matching.
SW Cluster name of all matching files is extracted and returned to user.
User can load the configuration for each SW Cluster.

Data compatibility
##################

Compatibility between schema (Header file) and data (Binary file) shall be assured before accessing the FlatBuffer.
This check shall be done internally by FlatCfg in FlatCfg::load(...). Below is how the user may access the data that
FlatCfg has used to do the compatibility check:

Version of the header (and FC name) is available in generated header file:

- ``flatbuffers::vrte::<FC>::name()``
- ``flatbuffers::vrte::<FC>::versionMajor()``
- ``flatbuffers::vrte::<FC>::versionMinor()``

Version (and FC name) of binary file can be obtained via generated API:

- ``fb->functionCluster()``
- ``fb->versionMajor()``
- ``fb->versionMinor()``

Notes:

- ``<FC>`` and FC name are as defined in your .ecucfgdsl file, which might not be the same as your official FC name
- DO NOT use the generated API on un-checked binary data; FlatCfg uses special safe versions of these functions internally

********
API List
********

AUTOSAR requires that public types shall be designed to allow implementation without dynamic memory allocation
(``RS_AP_00129``). Unfortunately doing this is not always feasible.

Each API in the following lists will mention whether or not it may perform dynamic memory allocation, and under what
potential conditions this might occur.

The allocation information aims to be comprehensive, but does not aim to list a complete set of specific conditions which
may cause a memory allocation. In particular, if a condition is omitted because a memory allocation is inevitable, that
should **NOT** be taken as an implicit suggestion that that condition shall never occur (e.g. with dynamic allocation from
a recovery callback).

The tags used have the following meaning:

- ``[allocates::internal]``: performs dynamic memory allocations due to design of internal implementation
- ``[allocates::public]``: performs dynamic memory allocations due to an SWS requirement specifying that an allocating type is returned
- ``[allocates::both]``: combination of ``[allocates::internal]`` and ``[allocates::public]``
- ``[no_allocate]``: does not perform any dynamic memory allocations

- :cpp:func:`flatcfg::FlatCfg::FlatCfg`
   - ``[allocates::internal]`` Internal containers in the form of class members to hold functional cluster name and metadata for all software clusters
- :cpp:func:`flatcfg::FlatCfg::getSwClusterList`
   - ``[allocates::both]`` Creates a ``ara::core::Result<Vector<String>>``, as well as internal containers to hold
     config file, process and software cluster data.
- :cpp:func:`flatcfg::FlatCfg::load`
   - ``[allocates::both]`` Creates a ``std::shared_ptr<char>``, as well as internal containers to hold functional
     cluster information and managing memory allocations internally.

*****************************
Configuration and Integration
*****************************

Environment variable ``ECUCFG_ENV_VAR_ROOTFOLDER`` must be defined and contain the path to the folder containing configuration file(s).

*****************
Known Limitations
*****************

**Known Limitations**: :doc:`known_limitations`
