######
Config
######

***********
Description
***********

This component provides immutable access to the contents of the loaded configuration.

The component is designed to match the structure of the ARXML Persistency configuration as closely as possible in order
to make it clear how to programmatically access configuration elements.

The APIs are designed with safety in mind. The following semantics are guaranteed:

   - The user cannot modify the configuration (which allows many of the following points)
   - Calls to the same functions will always return the same results
   - All iterators and references are stable
   - ``StringView`` instances are null-terminated
   - Potentially null elements will always be wrapped in ``Optional``, there are no pointers
   - It is not possible for a function to error, so there are no ``Result`` types (except for during initialization)


*******
Classes
*******

- :cpp:class:`config::Config`
- :cpp:class:`config::DataElement`
- :cpp:class:`config::FileElement`
- :cpp:class:`config::FileStorage`
- :cpp:class:`config::KeyValueStorage`
- :cpp:class:`config::RedundancyHandlingChecksum`
- :cpp:class:`config::RedundancyHandlingCrc`
- :cpp:class:`config::RedundancyHandlingHash`
- :cpp:class:`config::RedundancyHandlingMOutOfN`
- :cpp:class:`config::RedundancyHandling`
- :cpp:class:`config::Storage`


**************
Class Diagrams
**************

.. image:: ../../../_doc/doxygen/html/classconfig_1_1FileStorage__inherit__graph.png
.. image:: ../../../_doc/doxygen/html/classconfig_1_1KeyValueStorage__inherit__graph.png
.. image:: ../../../_doc/doxygen/html/classconfig_1_1RedundancyHandlingChecksum__inherit__graph.png
.. image:: ../../../_doc/doxygen/html/classconfig_1_1RedundancyHandlingCrc__inherit__graph.png
.. image:: ../../../_doc/doxygen/html/classconfig_1_1RedundancyHandlingHash__inherit__graph.png
.. image:: ../../../_doc/doxygen/html/classconfig_1_1RedundancyHandlingMOutOfN__inherit__graph.png
.. image:: ../../../_doc/doxygen/html/classconfig_1_1RedundancyHandling__inherit__graph.png
.. image:: ../../../_doc/doxygen/html/classconfig_1_1Storage__inherit__graph.png


******************
Code Documentation
******************

.. doxygennamespace:: config
   :project: ARA-PER-Documentation
   :members:
   :protected-members:
   :private-members:
   :undoc-members:
