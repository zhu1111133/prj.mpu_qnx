########################
Software Detailed Design
########################

======
base.h
======
Macros used to detect compiler features and a collection of  endia-sensitive
functions.

=============
flatbuffers.h
=============

(De)Serialization primitives for vocabulary types (integers, enums, tables,
structs, strings, arrays, vectors, unions) and functions to parse metadata from
serialized bytes (e.g. identifiers and sizes).


===============
stl_emulation.h
===============
Helper functions to support C++11 features when compiling with pre C++11.

======
vrte.h
======
Extension type needed by VRTE to provide the version number of the package.

=================
Code Documenation
=================

.. doxygennamespace:: flatbuffers
   :project: FLATBUFFERS-Documentation
