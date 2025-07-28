.. 
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. warning::
   This document is still under development and therefore serious changes are to be expected. 
   If you have any questions, please contact the diagnostics team.

Limitations
===========

Currently we are supporting **only** DTC format identifier -- ISO 14229-1 (2013) 0x01. If an other format is
needed please reach out the diagnostics team.


.. list-table:: Definition of DTCFormatIdentifier (DTCFID\_)
   :widths: 15 50 10 25
   :header-rows: 1

   * - Byte value
     - Description
     - Cvt
     - Mnemonic
   * - 0016
     - **SAE_J2012-DA_DTCFormat_00** 
       
       This parameter value identifies the DTC format reported by the server as defined in SAE J2012-DA specification.
     - M
     - J2012-DADTCF00
   * - 0116
     - **ISO_14229-1_DTCFormat**
       
       This parameter value identifies the DTC format reported by the server as defined in this table by the parameter DTCAndStatusRecord.
     - M
     - 14229-1DTCF
   * - 0216
     - **SAE_J1939-73_DTCFormat**
       
       This parameter value identifies the DTC format reported by the server as defined in SAE J1939-73.
     - M
     - J1939-73DTCF
   * - 0316
     - **ISO_11992-4_DTCFormat**
        
       This parameter value identifies the DTC format reported by the server as defined in ISO 11992-4 specification.
     - M
     - 11992-4DTCF
   * - 0416
     - **SAE_J2012-DA_DTCFormat_04**
       
       This parameter value identifies the DTC format reported by the server as defined in SAE J2012-DA specification.
     - M
     - J2012-DADTCF04
   * - 0516 to FF16
     - **ISO/SAE reserved**
       
       This value is reserved by this document for future definition.
     - M
     - ISOSAERESRVD

