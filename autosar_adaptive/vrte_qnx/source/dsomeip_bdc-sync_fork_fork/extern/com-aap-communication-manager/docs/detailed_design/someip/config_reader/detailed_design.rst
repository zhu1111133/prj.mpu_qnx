#########################################
Detailed Design for Gateway Config Reader
#########################################

FlatCfgReader
************************************

The someip_domain_gateway is configured with values defined in the Manifest (\*.arxml) files. Using the COM dsl file(which defines the COM configuration model and transformation rules) the values from the arxml model are transformed and stored in flatbuffers-files.
FlatCfgReader is a class which encapsulates the selection and loading of these flatbuffer-files for the someip_domain_gateway configuration.

The following files are generated to use flatcfg:

- A header file containing the necessary data types and methods needed to parse a COM flatbuffer. This header will be used by the FlatCfgReader to collect the configurations.
- A .bin file containing the specific application configurations will also be generated. This configuration file will be placed on target in ECUCFG_ENV_VAR_ROOTFOLDER and will be parsed at runtime by the FlatcfgReader.

.. doxygenclass:: com::someip::FlatCfgReader
   :project: VRTE
   :members:

Service Definition
************************************

The following Service and Service Component types are defined to parse the flatbuffer data into.

.. doxygenstruct:: com::someip::EventDefinition
   :project: VRTE
   :members:

.. doxygenstruct:: com::someip::MethodDefinition
   :project: VRTE
   :members:

.. doxygenstruct:: com::someip::FieldDefinition
   :project: VRTE
   :members:

.. doxygenclass:: com::someip::ServiceDefinition
   :project: VRTE
   :members:


Config SecOc Types
************************************

The following SecOC configuration types are defined to parse the flatbuffer data into.

.. doxygenstruct:: com::someip::ElementSecOcConfig
   :project: VRTE
   :members:

.. doxygenstruct:: com::someip::InstanceSecOcConfig
   :project: VRTE
   :members:
