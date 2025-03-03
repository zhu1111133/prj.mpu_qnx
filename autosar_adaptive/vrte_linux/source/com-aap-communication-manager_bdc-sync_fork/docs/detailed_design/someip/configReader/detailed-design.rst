Config Reader
########################################

Service Definition
************************************

.. doxygenstruct:: EventDefinition
   :project: VRTE
   :members:

.. doxygenstruct:: MethodDefinition
   :project: VRTE
   :members:

.. doxygenstruct:: FieldDefinition
   :project: VRTE
   :members:

.. doxygenclass:: com::someip::ServiceDefinition
   :project: VRTE
   :members:

FlatCfg Reader
************************************
Scope
=====

The COM Function Cluster is configured with values defined in the Manifest (\*.arxml) files. Using the COM dsl file( which define COM configuration model and transformation rules) the values from Artop model are transformed and stored in flatbuffers-files.
FlatCfgReader is a class which encapsulates the selection and loading of this flatbuffer-files for COM configurations.

To be able to use flatcfg , some files needs to be generated , based on the COM dsl and on the provided arxml-files.

- A header file will be generated, containing the necessary data types and methods needed to parse a COM flat buffer. This header will be used by the FlatCfgReader to collect the configurations.
- A .bin file containing the specific application configurations will also be generated. This configuration file will be placed on target in ECUCFG_ENV_VAR_ROOTFOLDER and will be parsed at runtime by the FlatcfgReader.

.. doxygenclass:: com::someip::FlatCfgReader
   :project: VRTE
   :members:

Config Reader
************************************

.. doxygenclass:: com::someip::ConfigReader
   :project: VRTE
   :members:

Config SecOc Types
************************************

.. doxygenstruct:: com::someip::ElementSecOcConfig
   :project: VRTE
   :members:

.. doxygenstruct:: com::someip::InstanceSecOcConfig
   :project: VRTE
   :members:

.. doxygenstruct:: com::someip::ECUElementSecureComConfig
   :project: VRTE
   :members:
