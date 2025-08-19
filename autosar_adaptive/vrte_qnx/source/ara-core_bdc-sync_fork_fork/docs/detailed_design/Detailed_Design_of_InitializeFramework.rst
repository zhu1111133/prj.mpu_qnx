.. _dd_init_deinit:

Initialization/De-initialization Framework
==========================================

- Responsible for providing a mechanism that allows the initialization/de-initialization of data structures and
  threads from the AUTOSAR Adaptive middleware services for user applications.

.. doxygenfile:: initialization.h
   :project: ara-core
   :sections: briefdescription detaileddescription innernamespace typedef innerclass public-func public-attrib func enum

.. doxygenfile:: resolver.h
   :project: ara-core
   :sections: briefdescription detaileddescription innernamespace typedef innerclass public-func public-attrib func enum

.. doxygenfile:: manager.h
   :project: ara-core
   :sections: briefdescription detaileddescription innernamespace typedef innerclass public-func public-attrib func enum

.. doxygenfunction:: ara::core::Initialize
   :project: ara-core

.. doxygenfunction:: ara::core::Deinitialize
   :project: ara-core
