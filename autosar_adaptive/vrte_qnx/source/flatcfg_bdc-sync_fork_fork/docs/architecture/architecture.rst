#####################
Software Architecture
#####################

********
Binaries
********

.. sw_bin:: libflatcfg.so
   :id: SB_LIB_FLATCFG
   :status: accepted
   :includes:  SC_FLATCFG, PUB_FLATCFG
   :bin_type: shared_lib
   :safety_level: ASIL-B

   ``libflatcfg.so`` provides the means to use the flatbuffer configuration files

   Content of libflatcfg:

   .. needflow::
      :filter: ('SB_LIB_FLATCFG' in id) or ('SB_LIB_FLATCFG' in includes_back)
      :link_types: includes, realized_by
      :show_link_names:


*************
Build Package
*************

.. package:: flatcfg
    :id: BP_FLATCFG
    :status: accepted
    :includes: SB_LIB_FLATCFG

      ``flatcfg-lib`` Conan Package.

      Here are the provided binaries:

      .. needflow::
         :filter: ('BP_FLATCFG' in id) or ('BP_FLATCFG' in includes_back)
         :link_types: includes
         :show_link_names:


********
Overview
********

Binary Dependencies
===================

FlatCfg depends on

- ara::core

.. uml::

   @startuml "FlatCfg Binary Dependencies"

   package "FlatCfg" as Pkg_FlatCfg {
      class FlatCfg {}
      class FlatCfgErrorDomain {}
   }
   package "ara::core" as Pkg_AraCore {}

   Pkg_AraCore ..> Pkg_FlatCfg

   @enduml


Exported Interfaces
===================

.. pub_if:: Flatcfg
   :id: PUB_FLATCFG
   :status: accepted
   :realized_by: SC_FLATCFG

.. des_dec:: Virtual public APIs
   :id: DD_FLATCFG_VIRTUAL_IF
   :status: accepted
   :relates_to: VRTE_SWS_FLATCFG_00200, SC_FLATCFG

   It was decided to declare all public APIs as virtual functions.

   Reasoning:

      Virtual functions are required for the sake of testablity, to allow mocking of the interface.

      An alternative with pure virtual functions (C++ Interface) was rejected due to higher maintanance overhead and
      no real benefit.


Required Interfaces
===================

FlatCfg requires ara::core.

.. des_dec:: Avoidance of circular dependencies
   :id: DD_FLATCFG_NO_CIRCULAR_DEPS
   :status: accepted
   :relates_to: VRTE_SWS_FLATCFG_00200, SC_FLATCFG

   To avoid circular dependencies FlatCfg is not using ara::log for logging.

   (Problem: FlatCfg needs ara::log, ara::log needs FlatCfg)

   Instead meaningful error codes shall be defined and returned.

   This allows to trace errors in the software without introducing any circular dependencies.


Shared Library
==============

.. des_dec:: Library is implemented as shared library
   :id: DD_FLATCFG_LIB
   :status: accepted
   :relates_to: VRTE_SWS_FLATCFG_00200, SC_FLATCFG

   It was decided that FlatCfg is implemented as shared library.

   Reasoning:

      The alternative would be to have a header only library.

      This has the drawback, that the code needs to be added to each application
      and thus increasing the size of the application.

      The advantage would be that the lib could be configured with preprocessor variables.
      Yet this is not really required.

      Also, using a header only library makes maintenance harder as the code cannot be
      structured as efficiently as with .h and .cpp files.


.. needflow:: Architecture of flatcfg
   :filter: is_need and (type == "sw_bin" or type == "pub_if" or type == "sw_comp")
   :link_types: includes, realized_by
   :show_link_names:


Software Components
===================

.. uml:: sw-components-overview.puml

Software Component Documentation (sub-section):

.. toctree::
   :maxdepth: 1

   ../../source/flatcfg/docs/architecture.rst


Detailed Software Component Design (external section):

- :doc:`../../source/flatcfg/docs/detailed_design`


Dynamic Behavior
================

.. uml:: dynamic-behavior-flatcfg.puml

*************
FMEA Analysis
*************

.. note:: FMEA for AUTOSAR safety requirements

:download:`../safety/CFG_SafetyAnalysis.xlsx`
