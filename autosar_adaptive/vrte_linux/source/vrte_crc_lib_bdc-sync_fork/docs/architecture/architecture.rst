#####################
Software Architecture
#####################

********
Binaries
********

.. sw_bin:: libvrte_crc_lib.so
   :id: SB_LIB_VRTE_CRC
   :status: accepted
   :includes:  SC_VRTE_CRC_LIB
   :bin_type: shared_lib
   :safety_level: QM

   CRC library provides access to CRC routines defined by Classic Autosar.

*************
Build Package
*************

.. package:: VrteCrcLib
    :id: BP_ARA_VRTE_CRC
    :status: accepted
    :includes: SB_LIB_VRTE_CRC

      ``vrte_crc_lib`` Conan Package.

      Here are the provided binaries:

      .. needflow::
         :filter: ('BP_ARA_VRTE_CRC' in id) or ('BP_ARA_VRTE_CRC' in includes_back)
         :link_types: includes
         :show_link_names:


********
Overview
********

Binary Dependencies
===================

None

Exported Interfaces
===================

.. pub_if:: AraPer
   :id: PUB_VRTE_CRC_LIB
   :status: accepted
   :realized_by: SC_VRTE_CRC_LIB


Shared Library
==============

.. needflow:: Architecture of vrte-crc library
   :filter: is_need and (type == "sw_bin" or type == "pub_if" or type == "sw_comp")
   :link_types: includes, realized_by
   :show_link_names:



.. sw_comp:: SW component vrte-crc
   :id: SC_VRTE_CRC_LIB
   :status: accepted

   Contains the implementation for all interfaces defined by AUTOSAR Classic CRC specification
