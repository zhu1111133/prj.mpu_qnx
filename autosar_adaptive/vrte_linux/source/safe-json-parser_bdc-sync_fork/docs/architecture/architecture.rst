#####################
Software Architecture
#####################

********
Binaries
********

.. sw_bin:: librb-json-parser.so
   :id: SB_LIB_JSON_PARSER
   :status: accepted
   :includes:  SC_JSON_PARSER
   :bin_type: shared_lib
   :safety_level: QM

   ``librb-json-parser.so`` provides the means to parse json files

   Content of librb-json-parser:

   .. needflow::
      :filter: ('SB_LIB_JSON_PARSER' in id) or ('SB_LIB_JSON_PARSER' in includes_back)
      :link_types: includes, realized_by
      :show_link_names:


*************
Build Package
*************

.. package:: flatcfg
    :id: BP_JSON_PARSER
    :status: accepted
    :includes: SB_LIB_JSON_PARSER

      ``safe-json-parser-lib`` Conan Package.

      Here are the provided binaries:

      .. needflow::
         :filter: ('BP_JSON_PARSER' in id) or ('BP_JSON_PARSER' in includes_back)
         :link_types: includes
         :show_link_names:


********
Overview
********

Binary Dependencies
===================

Safe json parser has no dependencies to other xAAP binaries.


Exported Interfaces
===================

.. pub_if:: Flatcfg
   :id: PUB_JSON_PARSER
   :status: accepted
   :realized_by: SC_JSON_PARSER


Required Interfaces
===================

Safe json parser has no dependencies to other xAAP binaries.

   
Software Components
===================

Software Component Documentation (sub-section):

.. toctree::
   :maxdepth: 1
   
   ../../source/bosch/vrte/json/docs/architecture.rst


Dynamic Behavior
================

.. uml:: json_parser_usage_SD.puml
