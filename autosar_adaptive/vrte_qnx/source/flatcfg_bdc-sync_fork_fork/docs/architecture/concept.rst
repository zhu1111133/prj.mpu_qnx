#######
Concept
#######

**********
Motivation
**********

In xAAP all Function Clusters are configured with values defined in the Manifest (\*.arxml) files. Autosar manifest files are too complex to be directly parsed on the target,
therefore it is required to define configuration model and transform the values from Artop model into this model.

Existing solution for the FC post build configuration called EcuCfg is already available, but the handling, user experience and runtime aspect are not sufficient.

EcuCfg Workflow:

.. figure:: img/ecucfg_workflow.png

Summary:

- Existing, flexible solution
- Three teams are involved in each iteration (FC, DATA and STUDIO)
- 1-2 Sprints required even for small change.
- Transformation rules are very complex:

   - Variety of Tools: XLS, SQL, Mindmap
   - Data exchange format is complex and error prone 
  
- No type safety (Only Strings)
- Data model tree is created during initialization time on target

An alternative solution called FlatCfg is evaluated in this concept document. Goals which shall be achieved with the new concept:

- FC teams are enabled to do configurations on their own
- Less error-prone, less development and testing effort
- Performance improvement on target
- Improve User eXperience

***************
Building blocks
***************

To address problem areas of EcuCfg following two building blocks were chosen:

- Domain Specific Language (DSL) for simplifying the model-to-model transformation and enabling FCs team to do the configuration on their own
- Open-source component Google Flatbuffers for improving performance and UX

FlatCfg Workflow:

.. figure:: img/flatcfg_workflow.png

DSL
===

DSL is developed and maintained by the Studio team. It is a proprietary language with underlying code generator which allows FC Teams to define their own configuration model and transformation rules as well as generate all required artifacts.

Key features:

- Configuration model and transformation rules in one file
- Very flexible and convenient language with: Types, loops, regex, casting, debug trace, etc.
- Generated files for EcuCfg and FlatBuffers
- Auto completion for both models in Adaptive Studio IDE
- It completely replaces the error prone configuration using MS Excel
- Results are instantly available

`Link to DSL Tutorial. <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-AdaptiveTooling/vrte-adaptive-studio/temp_in/ecucfgdsl_tutorial.html>`_

FlatBuffers
===========

Google FlatBuffers is an open-source component which provides very efficient serialization of the data.
FlatBuffers consist of:

- Flatbuffer compiler (flatc) which generates binary file for target and C++ interface to configuration elements
- Static include files used on the target

Key features:

- Performance:
  
  - Access to data on target without parsing
  - No dynamic memory allocation (Only memory required is the one for the buffer itself)
  
- User eXperience: 
 
  - Flat data structure with easy way to access the configuration elements
  - Strongly typed

- Available Compiler and bindings for C++ language
- Apache License 2.0

"Hello world" example with FlatBuffers:

.. figure:: img/flatbuffers.png

`Link to Google FlatBuffers project. <https://google.github.io/flatbuffers/>`_

*******
FlatCfg
*******

While the configuration itself is completely covered by the FlatBuffers, there is still need for a wrapper which encapsulates the selection and loading of the Flatbuffer-files.

Main features of FlatCfg:

- State-less in order to decouple FlatCfg from the client business logic
- APIs for: Loading, Re-loading and Releasing of buffers
- Implements Memory management for the buffers
- Data Integrity check

***********
Comparision
***********

+-------------------------------------------+-------------------------------------+---------------------------------------------------------------+
| Criterion                                 | EcuCfg                              | FlatCfg                                                       |
+===========================================+=====================================+===============================================================+
| Initialization time [ms] (x86 QEMU QNX)   | 84                                  | 10                                                            |
+-------------------------------------------+-------------------------------------+---------------------------------------------------------------+
| Data loaded on target [kB] (for ara::per) | 56                                  | 7                                                             |
+-------------------------------------------+-------------------------------------+---------------------------------------------------------------+
| Memory foot print [kB]                    | 401 (~50% for .text + .rodata)      | 40 (In librb-per.so)                                          |
+-------------------------------------------+-------------------------------------+---------------------------------------------------------------+
| Type safety                               | No (Only Strings)                   | Yes                                                           |
+-------------------------------------------+-------------------------------------+---------------------------------------------------------------+
| User eXperience                           | No                                  | DSL, Human readable JSON files, Auto completion, ...          |
+-------------------------------------------+-------------------------------------+---------------------------------------------------------------+
| Merge of data models                      | Yes                                 | No                                                            |
+-------------------------------------------+-------------------------------------+---------------------------------------------------------------+
| Model extension on target                 | No                                  | No                                                            |
+-------------------------------------------+-------------------------------------+---------------------------------------------------------------+
| Safety                                    | Developed with “ASIL in mind”       | OSS, therefore tool classification / certification necessary  |
+-------------------------------------------+-------------------------------------+---------------------------------------------------------------+
| Maintenance                               | High effort (217 Files, ~42k LOC)   | Small effort (4 Files, ~5k LOC, 95% is generated code)        |
+-------------------------------------------+-------------------------------------+---------------------------------------------------------------+

**********
Conclusion
**********

FlatCfg was selected as successor of the EcuCfg due to following reasons:

- Runtime performance (8 times faster)
- Memory footprint (5 times smaller)
- Type safety
- UX
- Merge of the data model is not required in VRTE use case
- Small maintenance effort

The only disadvantage of the FlatCfg is the safety aspect. Due to the involvement of the OSS, the tool classification is required.
This will be handled separately and is not part of this concept document.
