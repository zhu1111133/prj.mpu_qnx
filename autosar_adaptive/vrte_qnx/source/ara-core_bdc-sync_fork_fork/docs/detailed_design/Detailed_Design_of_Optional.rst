.. _dd_optional:

Optional data-type
==================

- ``ara::core::Optional`` is primarily useful as an error-handling type e.g: the return type from functions etc.
- It can either contain a value of the type it is instantiated from (indicating success) or no value at all (indicating failure)

.. doxygenfile:: optional.h
   :project: ara-core
   :sections: briefdescription detaileddescription innernamespace typedef innerclass public-func public-attrib func enum
