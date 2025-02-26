****************************************
Additional Specification of E2E Protocol
****************************************

TODO: Update Change History and reconsider format.

.. container::

   +-------------------------+-----------------+-------------------------+------------------------------------------------+
   | Document Change History |                 |                         |                                                |
   +-------------------------+-----------------+-------------------------+------------------------------------------------+
   | Date                    | Release         | Changed by              | Description                                    |
   +-------------------------+-----------------+-------------------------+------------------------------------------------+
   | 2023-05-11              | VRTE 2023 PI-II | VRTE Communication Team | -  Added Crc Requirements                      |
   +-------------------------+-----------------+-------------------------+------------------------------------------------+
   |                         |                 |                         |                                                |
   +-------------------------+-----------------+-------------------------+------------------------------------------------+
   |                         |                 |                         |                                                |
   +-------------------------+-----------------+-------------------------+------------------------------------------------+
   |                         |                 |                         |                                                |
   +-------------------------+-----------------+-------------------------+------------------------------------------------+

Introduction and functional overview
====================================

Acronyms and Abbreviations
==========================

Related documentation
=====================

Constraints and assumptions
===========================

Requirements Tracing
====================

Functional specification
========================

Crc specification
-----------------

.. sw_req:: Provide Crc_CalculateCRC16 function
   :id: PRS_E2E_EXT_00099
   :status: verified
   :satisfied_by: SC_COM_E2E
   :safety_level: QM
   :securityrelevant: False
   
   The Crc_CalculateCRC16 function shall provide CRC results of SWS_Crc_00054.
   
   .. verify:: Check Crc_CalculateCRC16 function
      :id: VC_PRS_E2E_EXT_00099
      
      Check that the Crc_CalculateCRC16 function provide CRC results of SWS_Crc_00054.
   
.. sw_req:: Provide Crc_CalculateCRC32P4 function
   :id: PRS_E2E_EXT_00100
   :status: verified
   :satisfied_by: SC_COM_E2E
   :safety_level: QM
   :securityrelevant: False
   
   The Crc_CalculateCRC32P4 function shall provide CRC results of SWS_Crc_00057.
   
   .. verify:: Check Crc_CalculateCRC32P4 function
      :id: VC_PRS_E2E_EXT_00100
      
      Check that the Crc_CalculateCRC32P4 function provide CRC results of SWS_Crc_00057.
   
.. sw_req:: Provide Crc_CalculateCRC64 function
   :id: PRS_E2E_EXT_00101
   :status: verified
   :satisfied_by: SC_COM_E2E
   :safety_level: QM
   :securityrelevant: False
   
   The Crc_CalculateCRC64 function shall provide CRC results of SWS_Crc_00063.
   
   .. verify:: Check Crc_CalculateCRC64 function
      :id: VC_PRS_E2E_EXT_00101
      
      Check that the Crc_CalculateCRC64 function provide CRC results of SWS_Crc_00063.
   

E2E API specification
=====================

Configuration Parameters
========================

Protocol usage and guidelines
=============================

Appendix
========
