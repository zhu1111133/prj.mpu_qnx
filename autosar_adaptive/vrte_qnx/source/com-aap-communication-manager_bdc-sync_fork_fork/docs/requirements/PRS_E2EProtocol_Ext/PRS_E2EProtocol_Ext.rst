##############################
COM E2E Protocol Specification
##############################

TODO: Update Change History and reconsider format.

.. container::

   +-------------------------+-----------------+-------------------------+----------------------------------------------------------------+
   | Document Change History |                 |                         |                                                                |
   +-------------------------+-----------------+-------------------------+----------------------------------------------------------------+
   | Date                    | Release         | Changed by              | Description                                                    |
   +-------------------------+-----------------+-------------------------+----------------------------------------------------------------+
   | 2024-07-22              | VRTE 2024 PI-IV | VRTE Communication Team | -  Split into atomic parts                                     |
   |                         |                 |                         |                                                                |
   |                         |                 |                         |    PRS_E2E_00323, PRS_E2E_00828                                |
   +-------------------------+-----------------+-------------------------+----------------------------------------------------------------+
   | 2024-07-09              | VRTE 2024 PI-III| VRTE Communication Team | -  Split into atomic parts                                     |
   |                         |                 |                         |                                                                |
   |                         |                 |                         |    PRS_E2E_00319                                               |
   +-------------------------+-----------------+-------------------------+----------------------------------------------------------------+
   | 2024-07-04              | VRTE 2024 PI-III| VRTE Communication Team | -  Split into atomic parts                                     |
   |                         |                 |                         |                                                                |
   |                         |                 |                         |    PRS_E2E_00320                                               |
   +-------------------------+-----------------+-------------------------+----------------------------------------------------------------+
   | 2024-06-28              | VRTE 2024 PI-III| VRTE Communication Team | -  Split into atomic parts                                     |
   |                         |                 |                         |                                                                |
   |                         |                 |                         |    PRS_E2E_CONSTR_06300                                        |
   +-------------------------+-----------------+-------------------------+----------------------------------------------------------------+
   | 2024-06-27              | VRTE 2024 PI-III| VRTE Communication Team | -  Split into atomic parts                                     |
   |                         |                 |                         |                                                                |
   |                         |                 |                         |    PRS_E2E_00318                                               |
   +-------------------------+-----------------+-------------------------+----------------------------------------------------------------+
   | 2024-06-24              | VRTE 2024 PI-III| VRTE Communication Team | -  Split into atomic parts                                     |
   |                         |                 |                         |                                                                |
   |                         |                 |                         |    PRS_E2E_UC_00606                                            |
   +-------------------------+-----------------+-------------------------+----------------------------------------------------------------+
   | 2024-05-17              | VRTE 2024 PI-II | VRTE Communication Team | -  Split into atomic parts                                     |
   |                         |                 |                         |                                                                |
   |                         |                 |                         |    PRS_E2E_00364, PRS_E2E_00367, PRS_E2E_00368, PRS_E2E_00369, |
   |                         |                 |                         |    PRS_E2E_00649, PRS_E2E_00651, PRS_E2E_00361, PRS_E2E_00590, |
   |                         |                 |                         |                                                                |
   |                         |                 |                         |    PRS_E2E_00407, PRS_E2E_00409, PRS_E2E_00416, PRS_E2E_00652, |
   |                         |                 |                         |    PRS_E2E_00654, PRS_E2E_00591, PRS_E2E_00428, PRS_E2E_00657, |
   |                         |                 |                         |                                                                |
   |                         |                 |                         |    PRS_E2E_00489, PRS_E2E_00492, PRS_E2E_00493, PRS_E2E_00494, |
   |                         |                 |                         |    PRS_E2E_00658, PRS_E2E_00660, PRS_E2E_00501, PRS_E2E_00593, |
   |                         |                 |                         |                                                                |
   |                         |                 |                         |    PRS_E2E_00829, PRS_E2E_00831, PRS_E2E_00781, PRS_E2E_00840  |
   +-------------------------+-----------------+-------------------------+----------------------------------------------------------------+
   | 2024-05-14              | VRTE 2024 PI-II | VRTE Communication Team | -  Split into atomic parts                                     |
   |                         |                 |                         |                                                                |
   |                         |                 |                         |    PRS_E2E_00746, PRS_E2E_00748, PRS_E2E_00749, PRS_E2E_00751  |
   +-------------------------+-----------------+-------------------------+----------------------------------------------------------------+
   | 2023-08-28              | VRTE 2023 PI-IV | VRTE Communication Team | -  Split into atomic parts                                     |
   |                         |                 |                         |                                                                |
   |                         |                 |                         |    PRS_E2E_00425, PRS_E2E_00429, PRS_E2E_00514, PRS_E2E_00515, |
   |                         |                 |                         |    PRS_E2E_00655, PRS_E2E_00661, PRS_E2E_00663, PRS_E2E_00758, |
   |                         |                 |                         |                                                                |
   |                         |                 |                         |    PRS_E2E_00759, PRS_E2E_00765, PRS_E2E_00766, PRS_E2E_00767  |
   +-------------------------+-----------------+-------------------------+----------------------------------------------------------------+
   | 2023-05-11              | VRTE 2023 PI-II | VRTE Communication Team | -  Added Crc Requirements                                      |
   +-------------------------+-----------------+-------------------------+----------------------------------------------------------------+
   |                         |                 |                         |                                                                |
   +-------------------------+-----------------+-------------------------+----------------------------------------------------------------+
   |                         |                 |                         |                                                                |
   +-------------------------+-----------------+-------------------------+----------------------------------------------------------------+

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
   :safety_level: ASIL-B
   :securityrelevant: False
   
   The Crc_CalculateCRC16 function shall provide CRC results of SWS_Crc_00054.
   
   .. verify:: Check Crc_CalculateCRC16 function
      :id: VC_PRS_E2E_EXT_00099
      
      Check that the Crc_CalculateCRC16 function provide CRC results of SWS_Crc_00054.
   
.. sw_req:: Provide Crc_CalculateCRC32P4 function
   :id: PRS_E2E_EXT_00100
   :status: verified
   :satisfied_by: SC_COM_E2E
   :safety_level: ASIL-B
   :securityrelevant: False
   
   The Crc_CalculateCRC32P4 function shall provide CRC results of SWS_Crc_00057.
   
   .. verify:: Check Crc_CalculateCRC32P4 function
      :id: VC_PRS_E2E_EXT_00100
      
      Check that the Crc_CalculateCRC32P4 function provide CRC results of SWS_Crc_00057.
   
.. sw_req:: Provide Crc_CalculateCRC64 function
   :id: PRS_E2E_EXT_00101
   :status: verified
   :satisfied_by: SC_COM_E2E
   :safety_level: ASIL-B
   :securityrelevant: False
   
   The Crc_CalculateCRC64 function shall provide CRC results of SWS_Crc_00063.
   
   .. verify:: Check Crc_CalculateCRC64 function
      :id: VC_PRS_E2E_EXT_00101
      
      Check that the Crc_CalculateCRC64 function provide CRC results of SWS_Crc_00063.

Specification of E2E Profile 4
------------------------------
.. sw_req:: The step ''Write Length'' in E2E_P04Protect()
   :id: PRS_E2E_EXT_00364_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Write Length'' in E2E_P04Protect() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Write Length''`.
   
   .. verify:: Check the operation of the step "Write Length" in E2E_P04Protect()
      :id: VC_PRS_E2E_EXT_00364_00001
      
      Copy parameter "Length" to byte string as data in Big Endian order.
   
.. sw_req:: The step ''Write Length'' in E2E_P04Forward()
   :id: PRS_E2E_EXT_00364_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Write Length'' in E2E_P04Forward() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Write Length''`.

   .. verify:: Check the operation of the step "Write Length" in E2E_P04Forward()
      :id: VC_PRS_E2E_EXT_00364_00002
      
      Copy parameter "Length" to byte string as data in Big Endian order.

.. sw_req:: The step ''Compute CRC'' in E2E_P04Protect()
   :id: PRS_E2E_EXT_00367_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Compute CRC'' in E2E_P04Protect() shall behave as shown in :ref:`E2E_PXXProtect(), E2E_PXXForward() and E2E_PXXCheck() step ''Compute CRC''`.
   
   .. verify:: Check the operation of the step "Compute CRC" in E2E_P04Protect()
      :id: VC_PRS_E2E_EXT_00367_00001
      
      Checks whether the CRC calculation is performed on the entire E2E-protected data.
      After performing the CRC calculation, if the CRC calculation length remains, perform a second CRC calculation.
   
.. sw_req:: The step ''Compute CRC'' in E2E_P04Check()
   :id: PRS_E2E_EXT_00367_00002
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Compute CRC'' in E2E_P04Check() shall behave as shown in :ref:`E2E_PXXProtect(), E2E_PXXForward() and E2E_PXXCheck() step ''Compute CRC''`.

   .. verify:: Check the operation of the step "Compute CRC" in E2E_P04Check()
      :id: VC_PRS_E2E_EXT_00367_00002
      
      Checks whether the CRC calculation is performed on the entire E2E-protected data.
      After performing the CRC calculation, if the CRC calculation length remains, perform a second CRC calculation.
   
.. sw_req:: The step ''Compute CRC'' in E2E_P04Forward()
   :id: PRS_E2E_EXT_00367_00003
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Compute CRC'' in E2E_P04Forward() shall behave as shown in :ref:`E2E_PXXProtect(), E2E_PXXForward() and E2E_PXXCheck() step ''Compute CRC''`.

   .. verify:: Check the operation of the step "Compute CRC" in E2E_P04Forward()
      :id: VC_PRS_E2E_EXT_00367_00003
      
      Checks whether the CRC calculation is performed on the entire E2E-protected data.
      After performing the CRC calculation, if the CRC calculation length remains, perform a second CRC calculation.

.. sw_req:: The step ''Write CRC'' in E2E_P04Protect()
   :id: PRS_E2E_EXT_00368_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Write CRC'' in E2E_P04Protect() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Write CRC''`.

   .. verify:: Check the operation of the step "Write CRC" in E2E_P04Protect()
      :id: VC_PRS_E2E_EXT_00368_00001
      
      Copy CRC byte string Data in Big Endian order.

.. sw_req:: The step ''Write CRC'' in E2E_P04Forward()
   :id: PRS_E2E_EXT_00368_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Write CRC'' in E2E_P04Forward() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Write CRC''`.

   .. verify:: Check the operation of the step "Write CRC" in E2E_P04Forward()
      :id: VC_PRS_E2E_EXT_00368_00002
      
      Copy CRC byte string Data in Big Endian order.

.. sw_req:: The step ''Increment Counter'' in E2E_P04Protect()
   :id: PRS_E2E_EXT_00369_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Increment Counter'' in E2E_P04Protect() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Increment Counter''`.
   
   .. verify:: Check the operation of the step ''Increment Counter'' in E2E_P04Protect().
      :id: VC_PRS_E2E_EXT_00369_00001
      
      Increment the counter by one.
      If the counter is 0xFF, make sure the next value is 0.

.. sw_req:: The step ''Increment Counter'' in E2E_P04Forward()
   :id: PRS_E2E_EXT_00369_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Increment Counter'' in E2E_P04Forward() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Increment Counter''`.
   
   .. verify:: Check the operation of the step ''Increment Counter'' in E2E_P04Forward().
      :id: VC_PRS_E2E_EXT_00369_00002
      
      Increment the counter by one.
      If the counter is 0xFF, make sure the next value is 0.

.. sw_req:: Members of the E2E_P04Protect function 'state'
   :id: PRS_E2E_EXT_00649_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P04Protect function 'state' shall have the members defined in (see `tab_3a_E2EP04ProtectStateType`_\ ).
   
   .. verify:: Check members of E2E Profile 4 Protect State Type in E2E_P04Protect().
      :id: VC_PRS_E2E_EXT_00649_00001
      
      The E2E_P04Protect function 'state' shall have the members defined.
      
      - Counter

.. _tab_3a_E2EP04ProtectStateType:

   +----------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Name** | **Type**         | **Description**                                                                                                                                                                                                                                                                                                   |
   +----------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Counter  | Unsigned Integer | Counter to be used for protecting the next Data. The initial value is 0, which means that in the first cycle, Counter is 0. Each time E2E_P04Protect() is called, it increments the counter up to 0xFF'FF. After the maximum value is reached, the next value is 0x0. The overflow is not reported to the caller. |
   +----------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Members of the E2E_P04Forward function 'state'
   :id: PRS_E2E_EXT_00649_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P04Forward function 'state' shall have the members defined in (see `tab_3a_E2EP04ProtectStateType`_\ ).
   
   .. verify:: Check members of E2E Profile 4 Protect State Type in E2E_P04Forward().
      :id: VC_PRS_E2E_EXT_00649_00002
      
      The E2E_P04Forward function 'state' shall have the members defined.
      
      - Counter

.. sw_req:: Members of the E2E_P04Protect function 'Config'
   :id: PRS_E2E_EXT_00651_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P04Protect function 'Config' shall have the following members defined in (see `tab_3a_E2EP04ConfigurationType`_\ ).
   
   .. verify:: Check members of E2E Profile 4 Configuration Type in E2E_P04Protect().
      :id: VC_PRS_E2E_EXT_00651_00001

      The E2E_P04Protect function "Config" shall have the members defined.
      
      - DataID
      - Offset
      - MinDataLength
      - MaxDataLength
      - MaxDeltaCounter

.. _tab_3a_E2EP04ConfigurationType:

   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Member Name** | **Type**         | **Description**                                                                                                                                                                                                                                                                                                                               |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | DataID          | Unsigned Integer | A system-unique identifier of the Data.                                                                                                                                                                                                                                                                                                       |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Offset          | Unsigned Integer | Bit offset of the first bit of the E2E header from the beginning of the Data (bit numbering: bit 0 is the least important). The offset shall be a multiple of 8 and 0 <= Offset <= MaxDataLength-(12\*8). Example: If Offset equals 8, then the high byte of the E2E Length (16 bit) is written to Byte 1, the low Byte is written to Byte 2. |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | MinDataLength   | Unsigned Integer | Minimal length of Data, in bits. E2E checks that Length is >= MinDataLength. The value shall be <= 4096\*8 (4kB) and shall be >= 12\*8                                                                                                                                                                                                        |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | MaxDataLength   | Unsigned Integer | Maximal length of Data, in bits. E2E checks that DataLength is <= MinDataLength. The value shall be <= 4096\*8 (4kB) and it shall be >= MinDataLength                                                                                                                                                                                         |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | MaxDeltaCounter | Unsigned Integer | Maximum allowed gap between two counter values of two consecutively received valid Data.                                                                                                                                                                                                                                                      |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Members of the E2E_P04Check function 'Config'
   :id: PRS_E2E_EXT_00651_00002
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P04Check function 'Config' shall have the following members defined in (see `tab_3a_E2EP04ConfigurationType`_\ ).
   
   .. verify:: Check members of E2E Profile 4 Configuration Type in E2E_P04Check().
      :id: VC_PRS_E2E_EXT_00651_00002
      
      The E2E_P04Check function "Config" shall have the members defined.
      
      - DataID
      - Offset
      - MinDataLength
      - MaxDataLength
      - MaxDeltaCounter

.. sw_req:: Members of the E2E_P04Forward function 'Config'
   :id: PRS_E2E_EXT_00651_00003
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P04Forward function 'Config' shall have the following members defined in (see `tab_3a_E2EP04ConfigurationType`_\ ).
   
   .. verify:: Check members of E2E Profile 4 Configuration Type in E2E_P04Forward().
      :id: VC_PRS_E2E_EXT_00651_00003
      
      The E2E_P04Forward function "Config" shall have the members defined.
      
      - DataID
      - Offset
      - MinDataLength
      - MaxDataLength
      - MaxDeltaCounter

.. sw_req:: The data flow of step ''Do Checks'' in E2E_P04Check() except for judgment of DeltaCounter == 1
   :id: PRS_E2E_EXT_00361_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The data flow of step ''Do Checks'' in E2E_P04Check() except for status E2E_P04STATUS_OKSOMELOST shall behave as shown in :ref:`E2E_PXXCheck() step ''Do Checks''`.

   .. verify:: The data flow of Step ''Do Checks'' in E2E_P04Check() behaves correctly except for returning E2E_P04STATUS_OK instead of E2E_P04STATUS_OKSOMELOST.
      :id: VC_PRS_E2E_EXT_00361_00001
      
      The data flow of Step ''Do Checks'' in E2E_P04Check() behaves correctly except for returning E2E_P04STATUS_OK instead of E2E_P04STATUS_OKSOMELOST.
      
   .. note:: When the judgement of DeltaCounter > 0 is true, E2E returns E2E_P04STATUS_OK.

   .. note:: The implementation renames the state status as follows

      - E2E_P04STATUS_OK -> InternalProfileCheckStatus::kOk
      - E2E_P04STATUS_NONEWDATA -> InternalProfileCheckStatus::kNoNewData
      - E2E_P04STATUS_ERROR -> InternalProfileCheckStatus::kError
      - E2E_P04STATUS_REPEATED -> InternalProfileCheckStatus::kRepeated
      - E2E_P04STATUS_WRONGSEQUENCE -> InternalProfileCheckStatus::kWrongSequence
      - E2E_P04STATUS_OKSOMELOST -> This state is never set

.. sw_req:: The judgment of DeltaCounter == 1 in step ''Do Checks'' in E2E_P04Check()
   :id: PRS_E2E_EXT_00361_00002
   :status: rejected
   :reject_reason: COM treats E2E_P04STATUS_OKSOMELOST as kOk, so the judgment of DeltaCounter == 1 is not needed.
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The judgment of DeltaCounter == 1 in step ''Do Checks'' in E2E_P04Check() shall behave as shown in :ref:`E2E_PXXCheck() step ''Do Checks''`.

   .. verify:: The judgment of DeltaCounter == 1 in Step ''Do Checks'' in E2E_P04Check() behaves correctly
      :id: VC_PRS_E2E_EXT_00361_00002
      
      The judgment of DeltaCounter == 1 in Step ''Do Checks'' in E2E_P04Check() behaves correctly.
      
.. sw_req:: The E2E_P04Check function 'State->Status' enumeration type shall consist of the following enumeration values except for E2E_P04STATUS_OKSOMELOST.
   :id: PRS_E2E_EXT_00590_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P04Check function 'State->Status' enumeration type shall consist of the following enumeration values (see `tab_3a_E2EP04CheckStatusEnumeration`_\ ) except for E2E_P04STATUS_OKSOMELOST.
   
   .. verify:: Profile4 Check the "State->Status" enumeration values except for E2E_P04STATUS_OKSOMELOST.
      :id: VC_PRS_E2E_EXT_00590_00001
      
      Check the table below for enum types and values except E2E_P04STATUS_OKSOMELOST.

.. _tab_3a_E2EP04CheckStatusEnumeration:

   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Name**                    | **State Type** | **Description**                                                                                                                                                                                                                                                        |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P04STATUS_OK            | OK             | The checks of the Data in this cycle were successful (including counter check, which was incremented by 1).                                                                                                                                                            |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P04STATUS_NONEWDATA     | Error          | The Check function has been invoked but no new Data is available since the last call, according to communication medium (e.g. RTE, COM). As a result, no E2E checks of Data have been consequently executed. This may be considered similar to E2E_P04STATUS_REPEATED. |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P04STATUS_ERROR         | Error          | Error not related to counters occurred (e.g. wrong crc, wrong length, wrong options, wrong Data ID).                                                                                                                                                                   |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P04STATUS_REPEATED      | Error          | The checks of the Data in this cycle were successful, with the exception of the repetition.                                                                                                                                                                            |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P04STATUS_OKSOMELOST    | OK             | The checks of the Data in this cycle were successful (including counter check, which was incremented within the allowed configured delta).                                                                                                                             |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P04STATUS_WRONGSEQUENCE | Error          | The checks of the Data in this cycle were successful, with the exception of counter jump, which changed more than the allowed delta                                                                                                                                    |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: The E2E_P04Check function ''State->Status'' enumeration type shall contain the enumeration value E2E_P04STATUS_OKSOMELOST.
   :id: PRS_E2E_EXT_00590_00002
   :status: rejected
   :reject_reason: COM treats E2E_P04STATUS_OKSOMELOST as kOk, so E2E_P04STATUS_OKSOMELOST is not needed.
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P04Check function ''State->Status'' enumeration type shall contain the enumeration value E2E_P04STATUS_OKSOMELOST(see `tab_3a_E2EP04CheckStatusEnumeration`_\ ).
   
   .. verify:: Profile4 Check the "State->Status" enumeration type shall contain the enumeration value E2E_P04STATUS_OKSOMELOST.
      :id: VC_PRS_E2E_EXT_00590_00002
      
      Check the E2E_P04STATUS_OKSOMELOST enumeration types and values in the table(see `tab_3a_E2EP04CheckStatusEnumeration`_\ ).

Specification of E2E Profile 5
-------------------------------
.. sw_req:: The step ''Write CRC'' in E2E_P05Protect()
   :id: PRS_E2E_EXT_00407_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Write CRC'' in E2E_P05Protect() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Write CRC''`.
   
   .. verify:: Check the operation of the step "Write CRC" in E2E_P05Protect().
      :id: VC_PRS_E2E_EXT_00407_00001
      
      Copy 2-byte local variable CRC on bytes data[offset+0...offset+1] using Little Endian order
   
.. sw_req:: The step ''Write CRC'' in E2E_P05Forward()
   :id: PRS_E2E_EXT_00407_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Write CRC'' in E2E_P05Forward() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Write CRC''`.

   .. verify:: Check the operation of the step "Write CRC" in E2E_P05Forward().
      :id: VC_PRS_E2E_EXT_00407_00002
      
      Copy 2-byte local variable CRC on bytes data[offset+0...offset+1] using Little Endian order

.. sw_req:: The step ''Increment Counter'' in E2E_P05Protect()
   :id: PRS_E2E_EXT_00409_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Increment Counter'' in E2E_P05Protect() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Increment Counter''`.
   
   .. verify:: Check the operation of the step "Increment Counter" in E2E_P05Protect().
      :id: VC_PRS_E2E_EXT_00409_00001
      
      Increment the counter by one.
      If the counter is 0xFF, make sure the next value is 0.
   
.. sw_req:: The step ''Increment Counter'' in E2E_P05Forward()
   :id: PRS_E2E_EXT_00409_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Increment Counter'' in E2E_P05Forward() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Increment Counter''`.

   .. verify:: Check the operation of the step "Increment Counter" in E2E_P05Forward().
      :id: VC_PRS_E2E_EXT_00409_00002
      
      Increment the counter by one.
      If the counter is 0xFF, make sure the next value is 0.

.. sw_req:: The data flow of step "Do Checkes" in E2E_P05Check() except for judgment of DeltaCounter == 1
   :id: PRS_E2E_EXT_00416_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The data flow of step "Do Checks" in E2E_P05Check except for status E2E_P05STATUS_OKSOMELOST shall behave as shown in :ref:`E2E_PXXCheck() step ''Do Checks''`.
   
   .. verify:: The data flow of step "Do Checks" in E2E_P05Check() behaves correctly except for returning E2E_P05STATUS_OK instead of E2E_P05STATUS_OKSOMELOST.
      :id: VC_PRS_E2E_EXT_00416_00001

      The data flow of step "Do Checks" in E2E_P05Check behaves correctly except for returning E2E_P05STATUS_OK instead of E2E_P05STATUS_OKSOMELOST.
   
   .. note:: When the judgment of DeltaCounter > 0 is true, E2E returns E2E_P05STATUS_OK.
   
   .. note:: The implementation renames the state status as follows

      - E2E_P05STATUS_OK -> InternalProfileCheckStatus::kOk
      - E2E_P05STATUS_NONEWDATA -> InternalProfileCheckStatus::kNoNewData
      - E2E_P05STATUS_ERROR -> InternalProfileCheckStatus::kError
      - E2E_P05STATUS_REPEATED -> InternalProfileCheckStatus::kRepeated
      - E2E_P05STATUS_WRONGSEQUENCE -> InternalProfileCheckStatus::kWrongSequence
      - E2E_P05STATUS_OKSOMELOST -> This state is never set
   
.. sw_req:: The judgment of DeltaCounter == 1 in step "Do Checks" in E2E_P05Check()
   :id: PRS_E2E_EXT_00416_00002
   :status: rejected
   :reject_reason: COM treats E2E_P05STATUS_OKSOMELOST as kOk, so the judgment of DeltaCounter == 1 is not needed.
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The judgment of DeltaCounter == 1 in step "Do Checks" in E2E_P05Check() shall behave as shown in :ref:`E2E_PXXCheck() step ''Do Checks''`.

   .. verify:: The judgment of DeltaCounter == 1 in step "Do Checks" in E2E_P05Check() behaves correctly
      :id: VC_PRS_E2E_EXT_00416_00002

      The judgment of DeltaCounter == 1 in Step "Do Checks" in E2E_P05Check() behave correctly.

.. sw_req:: The E2E_P05Check function "State->Status" enumeration type shall consist of the following values except for E2E_P05STATUS_OKSOMELOST.
   :id: PRS_E2E_EXT_00591_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P05Check function "State->Status" enumeration type shall consist of the following enumeration values (see `tab_3a_E2EP05CheckStatusEnumeration`_\ ) except for E2E_P05STATUS_OKSOMELOST.
   
   .. verify:: The E2E_P05Check function "State->Status" enumeration type shall consist of the following enumeration values except for E2E_P05STATUS_OKSOMELOST.
      :id: VC_PRS_E2E_EXT_00591_00001
      
      The E2E_P05Check function "State->Status" enumeration type shall consist of the following values (see `tab_3a_E2EP05CheckStatusEnumeration`_\ ) except for E2E_P05STATUS_OKSOMELOST.

.. _tab_3a_E2EP05CheckStatusEnumeration:
   
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Name**                    | **State Type** | **Description**                                                                                                                                                                                                                                                        |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P05STATUS_OK            | OK             | The checks of the Data in this cycle were successful (including counter check, which was incremented by 1).                                                                                                                                                            |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P05STATUS_NONEWDATA     | Error          | The Check function has been invoked but no new Data is available since the last call, according to communication medium (e.g. RTE, COM). As a result, no E2E checks of Data have been consequently executed. This may be considered similar to E2E_P05STATUS_REPEATED. |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P05STATUS_ERROR         | Error          | Error not related to counters occurred (e.g. wrong crc, wrong length, wrong options, wrong Data ID).                                                                                                                                                                   |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P05STATUS_REPEATED      | Error          | The checks of the Data in this cycle were successful, with the exception of the repetition.                                                                                                                                                                            |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P05STATUS_OKSOMELOST    | OK             | The checks of the Data in this cycle were successful (including counter check, which was incremented within the allowed configured delta).                                                                                                                             |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P05STATUS_WRONGSEQUENCE | Error          | The checks of the Data in this cycle were successful, with the exception of counter jump, which changed more than the allowed delta                                                                                                                                    |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: The E2E_P05Check function "State->Status" enumeration type shall contain the enumeration value E2E_P05STATUS_OKSOMELOST.
   :id: PRS_E2E_EXT_00591_00002
   :status: rejected
   :reject_reason: COM treats E2E_P05STATUS_OKSOMELOST as kOk, so E2E_P05STATUS_OKSOMELOST is not needed.
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P05Check function "State->Status" enumeration type shall contain the enumeration value E2E_P05STATUS_OKSOMELOST (see `tab_3a_E2EP05CheckStatusEnumeration`_\ ).

   .. verify:: The E2E_P05Check function "State->Status" enumeration type shall contain value E2E_P05STATUS_OKSOMELOST
      :id: VC_E2E_EXT_00591_00002
      
      The E2E_P05Check function "State->Status" enumeration type shall contain the enumeration value E2E_P05STATUS_OKSOMELOST (see `tab_3a_E2EP05CheckStatusEnumeration`_\ ).

.. sw_req:: Members of ''state'' in E2E_P05Protect()
   :id: PRS_E2E_EXT_00652_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P05Protect function 'state' shall have the members defined in (see `tab_3a_E2EP05ProtectStateType`_\ ).
   
   .. verify:: Check members of E2E Profile 5 Protect State Type.
      :id: VC_PRS_E2E_EXT_00652_00001
      
      The E2E_P05Protect function 'state' shall have the members defined.

      - Counter
   
.. _tab_3a_E2EP05ProtectStateType:
   
   +----------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Name** | **State Type**   | **Description**                                                                                                                                                                                         |
   +----------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Counter  | Unsigned Integer | Counter to be used for protecting the next Data. The initial value is 0, which means that in the first cycle, Counter is 0. Each time E2E_P05Protect() is called, it increments the counter up to 0xFF. |
   +----------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   
.. sw_req:: Members of ''state'' in E2E_P05Forward()
   :id: PRS_E2E_EXT_00652_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P05Forward function 'state' shall have the members defined in (see `tab_3a_E2EP05ProtectStateType`_\ ).

   .. verify:: Check members of E2E Profile 5 Protect State Type.
      :id: VC_PRS_E2E_EXT_00652_00002
      
      The E2E_P05Forward function 'state' shall have the members defined.

      - Counter
   
.. sw_req:: Members of ''Config'' in E2E_P05Protect()
   :id: PRS_E2E_EXT_00654_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P05Protect function 'Config' shall have the following members defined in (see `tab_3a_E2EP05ConfigurationType`_\ ).

   .. verify:: Check members of E2E Profile 5 Configuration Type
      :id: VC_PRS_E2E_EXT_00654_00001
      
      The E2E_P05Protect function "Config" shall have the members defined.

      - DataID
      - Offset
      - DataLength
      - MaxDeltaCounter

.. _tab_3a_E2EP05ConfigurationType:
   
   +-----------------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Member Name** | **Type**         | **Description**                                                                                                                                                                                                                                                                                                                        |
   +-----------------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | DataID          | Unsigned Integer | A system-unique identifier of the Data.                                                                                                                                                                                                                                                                                                |
   +-----------------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Offset          | Unsigned Integer | Bit offset of the first bit of the E2E header from the beginning of the Data (bit numbering: bit 0 is the least important). The offset shall be a multiple of 8 and 0 <= Offset <= DataLength-(3\*8). Example: If Offset equals 8, then the low byte of the E2E Crc (16 bit) is written to Byte 1, the high Byte is written to Byte 2. |
   +-----------------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | DataLength      | Unsigned Integer | Length of Data, in bits. The value shall be <= 4096\*8 (4kB) and shall be >= 3\*8                                                                                                                                                                                                                                                      |
   +-----------------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | MaxDeltaCounter | Unsigned Integer | Maximum allowed gap between two counter values of two consecutively received valid Data.                                                                                                                                                                                                                                               |
   +-----------------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Members of ''Config'' in E2E_P05Check()
   :id: PRS_E2E_EXT_00654_00002
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P05Check function 'Config' shall have the following members defined in (see `tab_3a_E2EP05ConfigurationType`_\ ).
   
   .. verify:: Check members of E2E Profile 5 Configuration Type
      :id: VC_PRS_E2E_EXT_00654_00002
      
      The E2E_P05Check function "Config" shall have the members defined.

      - DataID
      - Offset
      - DataLength
      - MaxDeltaCounter

.. sw_req:: Members of ''Config'' in E2E_P05Forward()
   :id: PRS_E2E_EXT_00654_00003
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False  

   The E2E_P05Forward function 'Config' shall have the following members defined in (see `tab_3a_E2EP05ConfigurationType`_\ ).

   .. verify:: Check members of E2E Profile 5 Configuration Type
      :id: VC_PRS_E2E_EXT_00654_00003
      
      The E2E_P05Forward function "Config" shall have the members defined.

      - DataID
      - Offset
      - DataLength
      - MaxDeltaCounter

Specification of E2E Profile 6
------------------------------

.. sw_req:: The step ''Write Length'' in E2E_P06Protect()
   :id: PRS_E2E_EXT_00425_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Write Length'' in E2E_P06Protect() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Write Length''`.
   
   .. verify:: Step ''Write Length'' in E2E_P06Protect() behaves correctly
      :id: VC_PRS_E2E_EXT_00425_00001
      
      Provide an input with an expected length to the protect function and check that the output has the length set correctly.

.. sw_req:: The step ''Write Length'' in E2E_P06Forward()
   :id: PRS_E2E_EXT_00425_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Write Length'' in E2E_P06Forward() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Write Length''`.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00425_00002
      
      <Verification criteria text>

.. sw_req:: The step ''Write CRC'' in E2E_P06Protect()
   :id: PRS_E2E_EXT_00428_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Write CRC'' in E2E_P06Protect() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Write CRC''`.

   .. verify:: Step ''Write CRC'' in E2E_P06Protect() behaves correctly
      :id: VC_PRS_E2E_EXT_00428_00001

      Provide an input with an expected CRC to the protect function and check that the output has the CRC set correctly.

.. sw_req:: The step ''Write CRC'' in E2E_P06Forward()
   :id: PRS_E2E_EXT_00428_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Write CRC'' in E2E_P06Forward() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Write CRC''`.

   .. verify:: Step ''Write CRC'' in E2E_P06Forward() behaves correctly
      :id: VC_PRS_E2E_EXT_00428_00002

      Provide an input with an expected CRC to the forward function and check that the output has the CRC set correctly.

.. sw_req:: The step ''Increment Counter'' in E2E_P06Protect()
   :id: PRS_E2E_EXT_00429_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Increment Counter'' in E2E_P06Protect() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Increment Counter''`.

   .. verify:: Step ''Increment Counter'' in E2E_P06Protect() behaves correctly
      :id: VC_PRS_E2E_EXT_00429_00001
      
      Provide different inputs to the protector to cover all of the branches mentioned in the requirement diagram.
      Check that the counter is incremented when calling the protect function.Check that if counter is 0xFF, the next value is 0.

.. sw_req:: The step ''Increment Counter'' in E2E_P06Forward()
   :id: PRS_E2E_EXT_00429_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Increment Counter'' in E2E_P06Forward() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Increment Counter''`.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00429_00002
      
      <Verification criteria text>

.. sw_req:: Members of 'state' functions in the E2E_P06Protect
   :id: PRS_E2E_EXT_00655_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P06Protect functions 'state' shall have the members defined in (see `tab_3a_E2EP06ProtectStateType`_\ ).
   
   .. verify:: E2E_P06Protect functions 'state' members are correct
      :id: VC_PRS_E2E_EXT_00655_00001
      
      The E2E_P06Protect functions 'state' members are correct as specified in this requirement.
   

.. _tab_3a_E2EP06ProtectStateType:
   
   +----------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Name** | **Type**         | **Description**                                                                                                                                                                                                                                                                                                |
   +----------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Counter  | Unsigned Integer | Counter to be used for protecting the next Data. The initial value is 0, which means that in the first cycle, Counter is 0. Each time E2E_P06Protect() is called, it increments the counter up to 0xFF. After the maximum value is reached, the next value is 0x0. The overflow is not reported to the caller. |
   +----------+------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Members of 'state' functions in the E2E_P06Forward
   :id: PRS_E2E_EXT_00655_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P06Forward functions 'state' shall have the members defined in (see `tab_3a_E2EP06ProtectStateType`_\ ).

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00655_00002
      
      <Verification criteria text>

.. sw_req:: Members of 'Config' function in the E2E_P06Protect
   :id: PRS_E2E_EXT_00657_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P06Protect function 'Config' shall have the members defined in (see `tab_3a_E2EP06ConfigurationType`_\ ).

   .. verify:: E2E_P06Protect function 'Config' members are correct
      :id: VC_PRS_E2E_EXT_00657_00001

      The E2E_P06Protect function 'Config' members are correct as specified in this requirement.


.. _tab_3a_E2EP06ConfigurationType:

   +-----------------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Member Name** | **State Type**   | **Description**                                                                                                                                                                                                                                                                                                                                                                                         |
   +-----------------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | DataID          | Unsigned Integer | A system-unique identifier of the Data.                                                                                                                                                                                                                                                                                                                                                                 |
   +-----------------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Offset          | Unsigned Integer | Bit offset of the first bit of the E2E header from the beginning of the Data (bit numbering: bit 0 is the least important). The offset shall be a multiple of 8 and 0 <= Offset <= MaxDataLength-(12\*8). Example: If Offset equals 8, then the high byte of the E2E Length (16 bit) is written to Byte 1, the low Byte is written to Byte 2. This may be considered similar to E2E_P06STATUS_REPEATED. |
   +-----------------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | MinDataLength   | Unsigned Integer | Minimal length of Data, in bits. E2E checks that Length is >= MinDataLength. The value shall be <= 4096\*8 (4kB) and shall be >= 12\*8                                                                                                                                                                                                                                                                  |
   +-----------------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | MaxDataLength   | Unsigned Integer | Maximal length of Data, in bits. E2E checks that DataLength is <= MinDataLength. The value shall be <= 4096\*8 (4kB) and it shall be >= MinDataLength                                                                                                                                                                                                                                                   |
   +-----------------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | MaxDeltaCounter | Unsigned Integer | Maximum allowed gap between two counter values of two consecutively received valid Data. For example, if the receiver gets Data with counter 1 and MaxDeltaCounter is 3, then at the next reception the receiver can accept Counters with values 2, 3 or 4.                                                                                                                                             |
   +-----------------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Members of 'Config' function in the E2E_P06Check
   :id: PRS_E2E_EXT_00657_00002
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P06Check function 'Config' shall have the members defined in (see `tab_3a_E2EP06ConfigurationType`_\ ).

   .. verify:: E2E_P06Check function 'Config' members are correct
      :id: VC_PRS_E2E_EXT_00657_00002

      The E2E_P06Check function 'Config' members are correct as specified in `tab_3a_E2EP06ConfigurationType`_\.

.. sw_req:: Members of 'Config' function in the E2E_P06Forward
   :id: PRS_E2E_EXT_00657_00003
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P06Forward function 'Config' shall have the members defined in (see `tab_3a_E2EP06ConfigurationType`_\ ).

   .. verify:: E2E_P06Forward function 'Config' members are correct
      :id: VC_PRS_E2E_EXT_00657_00003

      The E2E_P06Forward function 'Config' members are correct as specified in `tab_3a_E2EP06ConfigurationType`_\.

Specification of E2E Profile 7
------------------------------

.. sw_req:: The step ''Write Length'' in E2E_P07Protect()
   :id: PRS_E2E_EXT_00489_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Write Length'' in E2E_P07Protect() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Write Length''`.

   .. verify:: Check the operation of the step "Write Length" in E2E_P07Protect()
      :id: VC_PRS_E2E_EXT_00489_00001
      
      Copy parameter "Length" to byte string as data in Big Endian order.

.. sw_req:: The step ''Write Length'' in E2E_P07Forward()
   :id: PRS_E2E_EXT_00489_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Write Length'' in E2E_P07Forward() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Write Length''`.

   .. verify:: Check the operation of the step "Write Length" in E2E_P07Forward()
      :id: VC_PRS_E2E_EXT_00489_00002
      
      Copy parameter "Length" to byte string as data in Big Endian order.

.. sw_req:: The step ''Compute CRC'' in E2E_P07Protect()
   :id: PRS_E2E_EXT_00492_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Compute CRC'' in E2E_P07Protect() shall behave as shown in :ref:`E2E_PXXProtect(), E2E_PXXForward() and E2E_PXXCheck() step ''Compute CRC''`.

    .. verify:: Check the operation of the step "Compute CRC" in E2E_P07Protect()
      :id: VC_PRS_E2E_EXT_00492_00001
      
      Checks whether the CRC calculation is performed on the entire E2E-protected data.
      After performing the CRC calculation, if the CRC calculation length remains, perform a second CRC calculation.

.. sw_req:: The step ''Compute CRC'' in E2E_P07Check()
   :id: PRS_E2E_EXT_00492_00002
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Compute CRC'' in E2E_P07Check() shall behave as shown in :ref:`E2E_PXXProtect(), E2E_PXXForward() and E2E_PXXCheck() step ''Compute CRC''`.

   .. verify:: Check the operation of the step "Compute CRC" in E2E_P07Check()
      :id: VC_PRS_E2E_EXT_00492_00002
      
      Checks whether the CRC calculation is performed on the entire E2E-protected data.
      After performing the CRC calculation, if the CRC calculation length remains, perform a second CRC calculation.

.. sw_req:: The step ''Compute CRC'' in E2E_P07Forward()
   :id: PRS_E2E_EXT_00492_00003
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Compute CRC'' in E2E_P07Forward() shall behave as shown in :ref:`E2E_PXXProtect(), E2E_PXXForward() and E2E_PXXCheck() step ''Compute CRC''`.

   .. verify:: Check the operation of the step "Compute CRC" in E2E_P07Forward()
      :id: VC_PRS_E2E_EXT_00492_00003
      
      Checks whether the CRC calculation is performed on the entire E2E-protected data.
      After performing the CRC calculation, if the CRC calculation length remains, perform a second CRC calculation.

.. sw_req:: The step ''Write CRC'' in E2E_P07Protect()
   :id: PRS_E2E_EXT_00493_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Write CRC'' in E2E_P07Protect() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Write CRC''`.

   .. verify:: Check the operation of the step "Write CRC" in E2E_P07Protect()
      :id: VC_PRS_E2E_EXT_00493_00001
      
      Copy CRC byte string Data in Big Endian order.

.. sw_req:: The step ''Write CRC'' in E2E_P07Forward()
   :id: PRS_E2E_EXT_00493_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Write CRC'' in E2E_P07Forward() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Write CRC''`.

   .. verify:: Check the operation of the step "Write CRC" in E2E_P07Forward()
      :id: VC_PRS_E2E_EXT_00493_00002
      
      Copy CRC byte string Data in Big Endian order.

.. sw_req:: The step ''Increment Counter'' in E2E_P07Protect()
   :id: PRS_E2E_EXT_00494_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Increment Counter'' in E2E_P07Protect() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Increment Counter''`.

   .. verify:: Check the operation of the step "Increment Counter" in E2E_P07Protect().
      :id: VC_PRS_E2E_EXT_00494_00001
      
      Increment the counter by one.
      If the counter is max, make sure the next value is 0.
   
.. sw_req:: The step ''Increment Counter'' in E2E_P07Forward()
   :id: PRS_E2E_EXT_00494_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Increment Counter'' in E2E_P07Forward() shall behave as shown in :ref:`E2E_PXXProtect() and E2E_PXXForward() step ''Increment Counter''`.

   .. verify:: Check the operation of the step "Increment Counter" in E2E_P07Forward().
      :id: VC_PRS_E2E_EXT_00494_00002
      
      Increment the counter by one.
      If the counter is max, make sure the next value is 0.

.. sw_req:: The data flow of step ''Do Checks'' in E2E_P07Check() except for judgment of DeltaCounter == 1
   :id: PRS_E2E_EXT_00501_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The data flow of step ''Do Checks'' in E2E_P07Check() except for status E2E_P07STATUS_OKSOMELOST shall behave as shown in :ref:`E2E_PXXCheck() step ''Do Checks''`.

   .. verify:: The data flow of Step ''Do Checks'' in E2E_P07Check() behaves correctly except for returning E2E_P07STATUS_OK instead of E2E_P07STATUS_OKSOMELOST
      :id: VC_PRS_E2E_EXT_00501_00001

      The data flow of Step ''Do Checks'' in E2E_P07Check() behaves correctly except for returning E2E_P07STATUS_OK instead of E2E_P07STATUS_OKSOMELOST.

   .. note:: When the judgement of DeltaCounter > 0 is true, E2E returns E2E_P07STATUS_OK.

   .. note:: The implementation renames the state status as follows

      - E2E_P07STATUS_OK -> InternalProfileCheckStatus::kOk
      - E2E_P07STATUS_NONEWDATA -> InternalProfileCheckStatus::kNoNewData
      - E2E_P07STATUS_ERROR -> InternalProfileCheckStatus::kError
      - E2E_P07STATUS_REPEATED -> InternalProfileCheckStatus::kRepeated
      - E2E_P07STATUS_WRONGSEQUENCE -> InternalProfileCheckStatus::kWrongSequence
      - E2E_P07STATUS_OKSOMELOST -> This state is never set


.. sw_req:: The judgment of DeltaCounter == 1 in step ''Do Checks'' in E2E_P07Check()
   :id: PRS_E2E_EXT_00501_00002
   :status: rejected
   :reject_reason: COM treats E2E_P07STATUS_OKSOMELOST as kOk, so the judgment of DeltaCounter == 1 is not needed.
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The judgment of DeltaCounter == 1 in step ''Do Checks'' in E2E_P07Check() shall behave as shown in :ref:`E2E_PXXCheck() step ''Do Checks''`.

   .. verify:: The judgment of DeltaCounter == 1 in Step ''Do Checks'' in E2E_P07Check() behaves correctly
      :id: VC_PRS_E2E_EXT_00501_00002

      The judgment of DeltaCounter == 1 in Step ''Do Checks'' in E2E_P07Check() behaves correctly.

.. sw_req:: Members of ''State'' in E2E_P07Protect()
   :id: PRS_E2E_EXT_00658_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P07Protect functions 'State' shall have the members defined in (see `tab_3a_E2EP07ProtectStateType`_\ ).

   .. verify:: Check members of E2E Profile 7 Protect State Type.
      :id: VC_PRS_E2E_EXT_00658_00001
      
      The E2E_P07Protect functions 'state' shall have the members defined.
      - Counter
   

.. _tab_3a_E2EP07ProtectStateType:
   
   +----------+------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Name** | **Type**         | **Description**                                                                                                                                                                                                  |
   +----------+------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Counter  | Unsigned Integer | Counter to be used for protecting the next Data. The initial value is 0, which means that in the first cycle, Counter is 0. Each time E2E_P07Protect() is called, it increments the counter up to 0xFF'FF'FF'FF. |
   +----------+------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Members of ''State'' in E2E_P07Forward()
   :id: PRS_E2E_EXT_00658_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P07Forward functions 'State' shall have the members defined in (see `tab_3a_E2EP07ProtectStateType`_\ ).

   .. verify:: Check members of E2E Profile 7 Protect State Type.
      :id: VC_PRS_E2E_EXT_00658_00002
      
      The E2E_P07Forward functions 'state' shall have the members defined.
      - Counter
   
.. sw_req:: The E2E_P07Check function ''State->Status'' enumeration type shall consist of the following enumeration values except for E2E_P07STATUS_OKSOMELOST.
   :id: PRS_E2E_EXT_00593_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P07Check function ''State->Status'' enumeration type shall consist of the following enumeration values (see `tab_3a_E2EP07CheckStatusEnumeration`_\ ) except for E2E_P07STATUS_OKSOMELOST.

   .. verify:: The E2E_P07Check function ''State->Status'' enumeration type shall consist of the following enumeration values except for E2E_P07STATUS_OKSOMELOST.
      :id: VC_PRS_E2E_EXT_00593_00001

      The E2E_P07Check function ''State->Status'' enumeration type shall consist of the following enumeration values (see `tab_3a_E2EP07CheckStatusEnumeration`_\ ) except for E2E_P07STATUS_OKSOMELOST.


.. _tab_3a_E2EP07CheckStatusEnumeration:

   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Name**                    | **State Type** | **Description**                                                                                                                                                                                                                                                        |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P07STATUS_OK            | OK             | The checks of the Data in this cycle were successful (including counter check, which was incremented by 1).                                                                                                                                                            |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P07STATUS_NONEWDATA     | Error          | The Check function has been invoked but no new Data is available since the last call, according to communication medium (e.g. RTE, COM). As a result, no E2E checks of Data have been consequently executed. This may be considered similar to E2E_P07STATUS_REPEATED. |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P07STATUS_ERROR         | Error          | Error not related to counters occurred (e.g. wrong crc, wrong length, wrong options, wrong Data ID).                                                                                                                                                                   |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P07STATUS_REPEATED      | Error          | The checks of the Data in this cycle were successful, with the exception of the repetition.                                                                                                                                                                            |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P07STATUS_OKSOMELOST    | OK             | The checks of the Data in this cycle were successful (including counter check, which was incremented within the allowed configured delta).                                                                                                                             |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | E2E_P07STATUS_WRONGSEQUENCE | Error          | The checks of the Data in this cycle were successful, with the exception of counter jump, which changed more than the allowed delta                                                                                                                                    |
   +-----------------------------+----------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: The E2E_P07Check function ''State->Status'' enumeration type shall contain the enumeration value E2E_P07STATUS_OKSOMELOST.
   :id: PRS_E2E_EXT_00593_00002
   :status: rejected
   :reject_reason: COM treats E2E_P07STATUS_OKSOMELOST as kOk, so E2E_P07STATUS_OKSOMELOST is not needed.
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P07Check function ''State->Status'' enumeration type shall contain the enumeration value E2E_P07STATUS_OKSOMELOST(see `tab_3a_E2EP07CheckStatusEnumeration`_\ ).

   .. verify:: The E2E_P07Check function ''State->Status'' enumeration type shall contain the enumeration value E2E_P07STATUS_OKSOMELOST
      :id: VC_PRS_E2E_EXT_00593_00002

      The E2E_P07Check function ''State->Status'' enumeration type shall contain the enumeration value E2E_P07STATUS_OKSOMELOST(see `tab_3a_E2EP07CheckStatusEnumeration`_\ ).

.. sw_req:: Members of ''Config'' in E2E_P07Protect()
   :id: PRS_E2E_EXT_00660_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P07Protect functions 'Config' shall have the following members defined in (see `tab_3a_E2EP07ConfigurationType`_\ ).

   .. verify:: Check members of E2E Profile 7 Configuration Type
      :id: VC_PRS_E2E_EXT_00660_00001
      
      The E2E_P07Protect functions "Config" shall have the members defined.

      - DataID
      - Offset
      - MinDataLength
      - MaxDataLength
      - MaxDeltaCounter
   
.. _tab_3a_E2EP07ConfigurationType:
   
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Member Name** | **Type**         | **Description**                                                                                                                                                                                                                                                                                                                                           |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | DataID          | Unsigned Integer | A system-unique identifier of the Data.                                                                                                                                                                                                                                                                                                                   |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Offset          | Unsigned Integer | Bit offset of the first bit of the E2E header from the beginning of the Data (bit numbering: bit 0 is the least important). The offset shall be a multiple of 8 and 0 <= Offset <= MaxDataLength-(20\*8). Example: If Offset equals 8, then the first byte of the E2E Length (32 bit) is written to byte 1, the next byte is written to byte 2 and so on. |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | MinDataLength   | Unsigned Integer | Minimal length of Data, in bits. E2E checks that Length is >= MinDataLength. The value shall be >= 20\*8 and <= MaxDataLength.                                                                                                                                                                                                                            |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | MaxDataLength   | Unsigned Integer | Maximal length of Data, in bits. E2E checks that DataLength is <= MinDataLength. The value shall be >= MinDataLengthMaximal length of Data, in bits. E2E checks that DataLength is <= MinDataLength. The value shall be >= MinDataLength                                                                                                                  |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | MaxDeltaCounter | Unsigned Integer | Maximum allowed gap between two counter values of two consecutively received valid Data.                                                                                                                                                                                                                                                                  |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Members of ''Config'' in E2E_P07Check()
   :id: PRS_E2E_EXT_00660_00002
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P07Check functions 'Config' shall have the following members defined in (see `tab_3a_E2EP07ConfigurationType`_\ ).

   .. verify:: Check members of E2E Profile 7 Configuration Type
      :id: VC_PRS_E2E_EXT_00660_00002
      
      The E2E_P07Check functions "Config" shall have the members defined.

      - DataID
      - Offset
      - MinDataLength
      - MaxDataLength
      - MaxDeltaCounter
   
.. sw_req:: Members of ''Config'' in E2E_P07Forward()
   :id: PRS_E2E_EXT_00660_00003
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The E2E_P07Forward functions 'Config' shall have the following members defined in (see `tab_3a_E2EP07ConfigurationType`_\ ).

   .. verify:: Check members of E2E Profile 7 Configuration Type
      :id: VC_PRS_E2E_EXT_00660_00003
      
      The E2E_P07Forward functions "Config" shall have the members defined.

      - DataID
      - Offset
      - MinDataLength
      - MaxDataLength
      - MaxDeltaCounter

Specification of E2E Profile 11
-------------------------------

.. sw_req:: The step ''Write CRC'' in E2E_P11Protect()
   :id: PRS_E2E_EXT_00514_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
      
   The step ''Write CRC'' in E2E_P11Protect() shall behave as shown in :ref:`E2E Profile 11 Protect and Forward step ''Write CRC''`.

   .. verify:: Step ''Write CRC'' in E2E_P11Protect() behaves correctly
      :id: VC_PRS_E2E_EXT_00514_00001
         
      Provide an input with an expected CRC to the protect function and check that the output has the CRC set correctly.

.. sw_req:: The step ''Write CRC'' in E2E_P11Forward()
   :id: PRS_E2E_EXT_00514_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
      
   The step ''Write CRC'' in E2E_P11Forward() shall behave as shown in :ref:`E2E Profile 11 Protect and Forward step ''Write CRC''`.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00514_00002
         
      <Verification criteria text>

.. sw_req:: The step ''Increment Counter'' in E2E_P11Protect()
   :id: PRS_E2E_EXT_00515_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Increment Counter'' in E2E_P11Protect() shall behave as shown in :ref:`E2E Profile 11 Protect and Forward step ''Increment Counter''`.

   .. verify:: Step ''Increment Counter'' in E2E_P11Protect() behaves correctly
      :id: VC_PRS_E2E_EXT_00515_00001
      
      Provide different inputs to the protector to cover all of the branches mentioned in the requirement diagram.
      Check that the counter is incremented when calling the protect function.Check that if counter is 0xE, the next value is 0.

.. sw_req:: The step ''Increment Counter'' in E2E_P11Forward()
   :id: PRS_E2E_EXT_00515_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Increment Counter'' in E2E_P11Forward() shall behave as shown in :ref:`E2E Profile 11 Protect and Forward step ''Increment Counter''`.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00515_00002
      
      <Verification criteria text>

.. sw_req:: Members of 'state' functions in the E2E_P11Protect
   :id: PRS_E2E_EXT_00661_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P11Protect functions 'State' shall have the members defined in (see `tab_3a_E2EP011ProtectStateType`_\ ).
   
   .. verify:: E2E_P11Protect functions 'state' members are correct
      :id: VC_PRS_E2E_EXT_00661_00001
      
      The E2E_P11Protect functions 'state' members are correct as specified in this requirement.
   

.. _tab_3a_E2EP011ProtectStateType:
   
   +----------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Name** | **Type**         | **Description**                                                                                                                                                                                         |
   +----------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Counter  | Unsigned Integer | Counter to be used for protecting the next Data. The initial value is 0, which means that in the first cycle, Counter is 0. Each time E2E_P11Protect() is called, it increments the counter up to 0xFF. |
   +----------+------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Members of 'state' functions in the E2E_P11Forward
   :id: PRS_E2E_EXT_00661_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P11Forward functions 'State' shall have the members defined in (see `tab_3a_E2EP011ProtectStateType`_\ ).
   
   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00661_00002
      
      <Verification criteria text>

.. sw_req:: Members of 'Config' functions in the E2E_P11Protect
   :id: PRS_E2E_EXT_00663_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P11Protect functions 'Config' shall have the following members defined in (see `tab_3a_E2EP011ConfigurationType`_\ ).
   
   .. verify:: E2E_P11Protect functions 'Config' members are correct
      :id: VC_PPRS_E2E_EXT_00663_00001
      
      Check if the E2E_P11Protect functions 'Config' members are correct as specified in this requirement.
   

.. _tab_3a_E2EP011ConfigurationType:
   
   +--------------------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Member Name**    | **Type**         | **Description**                                                                                                                                                                                                                                             |
   +--------------------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | CounterOffset      | Unsigned Integer | Bit offset of Counter in MSB first order. In variants 1A and 1B, CounterOffset is 8. The offset shall be a multiple of 4.                                                                                                                                   |
   +--------------------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | CRCOffset          | Unsigned Integer | Bit offset of CRC (i.e. since \*Data) in MSB first order. The offset shall be a multiple of 8. In variants 11A and 11C, CRCOffset is 0.                                                                                                                     |
   +--------------------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | DataID             | Unsigned Integer | A unique identifier, for protection against masquerading. There are some constraints on the selection of ID values, described in section "Configuration constraints on Data IDs".                                                                           |
   +--------------------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | DataIDNibbleOffset | Unsigned Integer | Bit offset of the low nibble of the high byte of Data ID.                                                                                                                                                                                                   |
   +--------------------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | DataIDMode         | Enumeration      | Inclusion mode of ID in CRC computation (both bytes, alternating, or low byte only of ID included).                                                                                                                                                         |
   +--------------------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | MaxDeltaCounter    | Unsigned Integer | Maximum allowed gap between two counter values of two consecutively received valid Data. For example, if the receiver gets Data with counter 1 and MaxDeltaCounter is 3, then at the next reception the receiver can accept Counters with values 2, 3 or 4. |
   +--------------------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | DataLength         | Unsigned Integer | Length of data, in bits. The value shall be a multiple of 8 and shall be <= 240.                                                                                                                                                                            |
   +--------------------+------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Members of 'Config' functions in the E2E_P11Forward
   :id: PRS_E2E_EXT_00663_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P11Forward functions 'Config' shall have the following members defined in (see `tab_3a_E2EP011ConfigurationType`_\ ).
   
   .. verify:: <VC Head>
      :id: VC_PPRS_E2E_EXT_00663_00002
      
      <Verification criteria text>

.. sw_req:: Members of 'Config' functions in the E2E_P11Check
   :id: PRS_E2E_EXT_00663_00003
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P11Check functions 'Config' shall have the following members defined in (see `tab_3a_E2EP011ConfigurationType`_\ ).
   
   .. verify:: E2E_P11Check functions 'Config' members are correct
      :id: VC_PPRS_E2E_EXT_00663_00003
      
      Check if the E2E_P11Check functions 'Config' members are correct as specified in this requirement.


Specification of E2E Profile 4m
-------------------------------

.. sw_req:: Message Type field in case of request, normal response and application error response
   :id: PRS_E2E_EXT_00746_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   In the E2E Profile 4m the Message Type field shall be explicitly transmitted in case of request, normal response and application error response, i.e. it shall be the part of the transmitted E2E header.

   (`RS_E2E_08528`_, `RS_E2E_08539`_)
   
   .. verify:: For E2E Profile 4m, the Message Type field is explicitly transmitted in case of request, normal response and application error response
      :id: VC_PRS_E2E_EXT_00746_00001
      
      Check Message Type of the packet of request, normal response and application error response.

.. sw_req:: Message Type field in case of error response except for application error
   :id: PRS_E2E_EXT_00746_00002
   :status: new/changed
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   In the E2E Profile 4m the Message Type field shall be explicitly transmitted in case of error response except for application error, i.e. it shall be the part of the transmitted E2E header.

   (`RS_E2E_08528`_, `RS_E2E_08539`_)
   
   .. verify:: For E2E Profile 4m, the Message Type field is explicitly transmitted in case of error response except for application error
      :id: VC_PRS_E2E_EXT_00746_00002
      
      Check Message Type of the packet of error response except for application error.

.. sw_req:: The value of Message Type in case of normal response and application error response
   :id: PRS_E2E_EXT_00748_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   In case of normal response and application error response, Message Type field value is 1.

   (`RS_E2E_08528`_, `RS_E2E_08539`_)
   
   .. verify:: In case of normal response and application error response, Message Type field should be 1
      :id: VC_PRS_E2E_EXT_00748_00001
      
      Check Message Type of the packet of normal response and application error response.

.. sw_req:: The value of Message Type in case of error response except for application error
   :id: PRS_E2E_EXT_00748_00002
   :status: new/changed
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   In case of error response except for application error, Message Type field value is 1.

   (`RS_E2E_08528`_, `RS_E2E_08539`_)
   
   .. verify:: In case of error response except for application error, Message Type field should be 1
      :id: VC_PRS_E2E_EXT_00748_00002
      
      Check Message Type of the packet of error response except for application error.

.. sw_req:: Message Result in case of request, normal response and application error response
   :id: PRS_E2E_EXT_00749_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   In the E2E Profile 4m the Message Result field shall be explicitly transmitted in case of request, normal response and application error response, i.e. it shall be the part of the transmitted E2E header.

   (`RS_E2E_08528`_, `RS_E2E_08539`_)
   
   .. verify:: For E2E Profile 4m, the Message Result field is explicitly transmitted in case of request, normal response and application error response
      :id: VC_PRS_E2E_EXT_00749_00001
      
      Check Message Result of the packet of request, normal response and application error response.

.. sw_req:: Message Result in case of error response except for application error
   :id: PRS_E2E_EXT_00749_00002
   :status: new/changed
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   In the E2E Profile 4m the Message Result field shall be explicitly transmitted in case of error response except for application error, i.e. it shall be the part of the transmitted E2E header.

   (`RS_E2E_08528`_, `RS_E2E_08539`_)
   
   .. verify:: For E2E Profile 4m, the Message Result field is explicitly transmitted in case of error response except for application error
      :id: VC_PRS_E2E_EXT_00749_00002
      
      Check Message Result of the packet of error response except for application error.

.. sw_req:: Error response message of Message Result field in case of application error
   :id: PRS_E2E_EXT_00751_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   In case of application error, Message Result field value is 1.

   (`RS_E2E_08528`_, `RS_E2E_08539`_)
   
   .. verify:: In case of application error, Message Result field should be 1
      :id: VC_PRS_E2E_EXT_00751_00001
      
      Check Message Result of the packet of application error response.

.. sw_req:: Error response message of Message Result field in case of error except for application error
   :id: PRS_E2E_EXT_00751_00002
   :status: new/changed
   :safety_level: QM
   :satisfied_by: SC_COM_E2E, SC_COM_BINDING
   :securityrelevant: False
   
   In case of error response except for application error, Message Result field value is 1.

   (`RS_E2E_08528`_, `RS_E2E_08539`_)
   
   .. verify:: In case of error response except for application error, Message Result field should be 1
      :id: VC_PRS_E2E_EXT_00751_00002
      
      Check Message Result of the packet of error response except for application error.

.. sw_req:: The step ''Compute offset'' in E2E_P04mProtect()
   :id: PRS_E2E_EXT_00758_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Compute offset'' in E2E_P04mProtect() shall behave as shown in :ref:`E2E Profile 4m Protect and Forward step ''Compute offset''`.

   .. verify:: Step ''Compute offset'' in E2E_P04mProtect() behaves correctly
      :id: VC_PRS_E2E_EXT_00758_00001
      
      Set an specific offset for the protector and provide to it an input with that offset to check that the offset is computed as specifed in the requirement diagram.

.. sw_req:: The step ''Compute offset'' in E2E_P04mForward()
   :id: PRS_E2E_EXT_00758_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Compute offset'' in E2E_P04mForward() shall behave as shown in :ref:`E2E Profile 4m Protect and Forward step ''Compute offset''`.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00758_00002
      
      <Verification criteria text>

.. sw_req:: The step ''Compute offset'' in E2E_P04mCheck()
   :id: PRS_E2E_EXT_00758_00003
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Compute offset'' in E2E_P04mCheck() shall behave as shown in :ref:`E2E Profile 4m Protect and Forward step ''Compute offset''`.

   .. verify:: Step ''Compute offset'' in E2E_P04mCheck() behaves correctly
      :id: VC_PRS_E2E_EXT_00758_00003
      
      Set an specific offset for the checker and provide to it an input with that offset to check that the offset is computed as specifed in the requirement diagram.

.. sw_req:: The step ''Write Length'' in E2E_P04mProtect()
   :id: PRS_E2E_EXT_00759_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Write Length'' in E2E_P04mProtect() shall behave as shown in :ref:`E2E Profile 4m Protect and Forward step ''Write Length''`.

   .. verify:: Step ''Write Length'' in E2E_P04mProtect() behaves correctly
      :id: VC_PRS_E2E_EXT_00759_00001
      
      Provide an input with an expected length to the protect function and check that the output has the length set correctly.

.. sw_req:: The step ''Write Length'' in E2E_P04mForward()
   :id: PRS_E2E_EXT_00759_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Write Length'' in E2E_P04mForward() shall behave as shown in :ref:`E2E Profile 4m Protect and Forward step ''Write Length''`.
   
   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00759_00002
      
      <Verification criteria text>

.. sw_req:: The step ''Compute CRC'' in E2E_P04mProtect()
   :id: PRS_E2E_EXT_00765_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Compute CRC'' in E2E_P04mProtect() shall behave as shown in :ref:`E2E Profile 4m Protect, Forward and Check step ''Compute CRC''`.

   .. verify:: Step ''Compute CRC'' in E2E_P04mProtect() behaves correctly
      :id: VC_PRS_E2E_EXT_00765_00001
      
      Provide different inputs to the protector to cover all of the branches mentioned in the requirement diagram.

.. sw_req:: The step ''Compute CRC'' in E2E_P04mForward()
   :id: PRS_E2E_EXT_00765_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Compute CRC'' in E2E_P04mForward() shall behave as shown in :ref:`E2E Profile 4m Protect, Forward and Check step ''Compute CRC''`.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00765_00002
      
      <Verification criteria text>

.. sw_req:: The step ''Compute CRC'' in E2E_P04mCheck()
   :id: PRS_E2E_EXT_00765_00003
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Compute CRC'' in E2E_P04mCheck() shall behave as shown in :ref:`E2E Profile 4m Protect, Forward and Check step ''Compute CRC''`.

   .. verify:: Step ''Compute CRC'' in E2E_P04mCheck() behaves correctly
      :id: VC_PRS_E2E_EXT_00765_00003
      
      Provide different inputs to the checker to cover all of the branches mentioned in the requirement diagram.

.. sw_req:: The step ''Write CRC''in E2E_P04mProtect()
   :id: PRS_E2E_EXT_00766_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Write CRC''in E2E_P04mProtect() shall behave as shown in :ref:`E2E Profile 4m Protect and Forward step ''Write CRC''`.

   .. verify:: Step ''Write CRC'' in E2E_P04mProtect() behaves correctly
      :id: VC_PRS_E2E_EXT_00766_00001
      
      Provide an input with an expected CRC to the protect function and check that the output has the CRC set correctly.

.. sw_req:: The step ''Write CRC''in E2E_P04mForward()
   :id: PRS_E2E_EXT_00766_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The step ''Write CRC''in E2E_P04mForward() shall behave as shown in :ref:`E2E Profile 4m Protect and Forward step ''Write CRC''`.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00766_00002
      
      <Verification criteria text>

.. sw_req:: The step ''Increment Counter'' in E2E_P04mProtect()
   :id: PRS_E2E_EXT_00767_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Increment Counter'' in E2E_P04mProtect() shall behave as shown in :ref:`E2E Profile 4m Protect and Forward step ''Increment Counter''`.

   .. verify:: Step ''Increment Counter'' in E2E_P04mProtect() behaves correctly
      :id: VC_PRS_E2E_EXT_00767_00001
      
      Provide an input with an expected counter to the protect function and check that the output has the counter set correctly.

.. sw_req:: The step ''Increment Counter'' in E2E_P04mForward()
   :id: PRS_E2E_EXT_00767_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The step ''Increment Counter'' in E2E_P04mForward() shall behave as shown in :ref:`E2E Profile 4m Protect and Forward step ''Increment Counter''`.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00767_00002
      
      <Verification criteria text>

.. sw_req:: Members of the E2E_P04mProtect's 'state'
   :id: PRS_E2E_EXT_00829_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P04mProtect functions' ''state'' shall have the members defined in (see `tab_3a_E2EP04mProtectStateType`_\ ).

   .. verify:: The Profile04m Protector class has a counter member
      :id: VC_PRS_E2E_EXT_00829_00001
      
      The Profile04m Protector class has a counter member.

.. _tab_3a_E2EP04mProtectStateType:
   
   +----------+------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Name** | **Type**         | **Description**                                                                                                                                                                                                                                                                                                    |
   +----------+------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Counter  | Unsigned Integer | Counter to be used for protecting the next Data. The initial value is 0, which means that in the first cycle, Counter is 0. Each time E2E_P04mProtect() is called, it increments the counter up to 0xFF'FF. After the maximum value is reached, the next value is 0x0. The overflow is not reported to the caller. |
   +----------+------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Members of the E2E_P04mForward's 'state'
   :id: PRS_E2E_EXT_00829_00002
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P04mForward functions' ''state'' shall have the members defined in (see `tab_3a_E2EP04mProtectStateType`_\ ).

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00829_00002
      
      <Verification criteria text>

.. sw_req:: Members of the E2E_P04mProtect's 'Config'
   :id: PRS_E2E_EXT_00831_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P04mProtect functions \`\`Config'' shall have the following members defined in (see `tab_3a_E2EP04mConfigType`_\ ).

   .. verify:: The Profile04m Config class has the required members
      :id: VC_PRS_E2E_EXT_00831_00001
      
      The Profile04m Config class has all members as required:
      
      - DataID
      - Offset
      - MinDataLength
      - MaxDataLength
      - MaxDeltaCounter
   

.. _tab_3a_E2EP04mConfigType:
   
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Name**        | **Type**         | **Description**                                                                                                                                                                                                                                                                                                                               |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | DataID          | Unsigned Integer | A system-unique identifier of the Data.                                                                                                                                                                                                                                                                                                       |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Offset          | Unsigned Integer | Bit offset of the first bit of the E2E header from the beginning of the Data (bit numbering: bit 0 is the least important). The offset shall be a multiple of 8 and 0 <= Offset <= MaxDataLength-(14\*8). Example: If Offset equals 8, then the high byte of the E2E Length (16 bit) is written to Byte 1, the low Byte is written to Byte 2. |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | MinDataLength   | Unsigned Integer | Minimal length of Data, in bits. E2E checks that DataLength is >= MinDataLength. The value shall be <= 4096\*8 (4kB) and shall be >= 14\*8                                                                                                                                                                                                    |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | MaxDataLength   | Unsigned Integer | Maximal length of Data, in bits. E2E checks that DataLength is <= MaxDataLength. The value shall be <= 4096\*8 (4kB) and it shall be >= MinDataLength                                                                                                                                                                                         |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | MaxDeltaCounter | Unsigned Integer | Maximum allowed gap between two counter values of two consecutively received valid Data.                                                                                                                                                                                                                                                      |
   +-----------------+------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

.. sw_req:: Members of the E2E_P04mCheck's 'Config'
   :id: PRS_E2E_EXT_00831_00002
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P04mCheck functions \`\`Config'' shall have the following members defined in (see `tab_3a_E2EP04mConfigType`_\ ).

   .. verify:: The Profile04m Config class has the required members
      :id: VC_PRS_E2E_EXT_00831_00002
      
      The Profile04m Config class has all members as required:
      
      - DataID
      - Offset
      - MinDataLength
      - MaxDataLength
      - MaxDeltaCounter

.. sw_req:: Members of the E2E_P04mForward's 'Config'
   :id: PRS_E2E_EXT_00831_00003
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The E2E_P04mForward functions \`\`Config'' shall have the members defined in (see `tab_3a_E2EP04mConfigType`_\ ).

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00831_00003

      <Verification criteria text>

.. sw_req:: The data flow of step ''Do Checks'' in E2E_P04mCheck() for the client side, except for judgment of DeltaCounter == 1
   :id: PRS_E2E_EXT_00781_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The data flow of step ''Do Checks'' in E2E_P04mCheck() for the client side, except for judgment of DeltaCounter == 1 shall behave as shown in :ref:`E2E Profile 4m Check step ''Do Checks'' - client overload`.

   .. note:: When the judgment of DeltaCounter > 0 is true, E2E returns E2E_P04MSTATUS_OK.

   .. note:: The implementation renames the state status as follows

      - E2E_P04MSTATUS_OK -> InternalProfileCheckStatus::kOk
      - E2E_P04MSTATUS_NONEWDATA -> InternalProfileCheckStatus::kNoNewData
      - E2E_P04MSTATUS_ERROR -> InternalProfileCheckStatus::kError
      - E2E_P04MSTATUS_REPEATED -> InternalProfileCheckStatus::kRepeated
      - E2E_P04MSTATUS_WRONGSEQUENCE -> InternalProfileCheckStatus::kWrongSequence
      - E2E_P04MSTATUS_OKSOMELOST -> This state is never set

   .. verify:: The data flow of step ''Do Checks'' in E2E_P04mCheck() except for judgment of DeltaCounter == 1 behaves correctly
      :id: VC_PRS_E2E_EXT_00781_00001
      
      Provide different inputs for the checker to cover all of the branches except for judgment of DeltaCounter == 1 mentioned in the requirement diagram. The state will never be E2E_P04MSTATUS_OKSOMELOST.

.. sw_req:: The judgment of DeltaCounter == 1 in step ''Do Checks'' in E2E_P04mCheck() for the client side
   :id: PRS_E2E_EXT_00781_00002
   :status: rejected
   :reject_reason: Due to PRS_E2E_CONSTR_06300, it is necessary to check that the send and receive counters are equal on the client side. So the state will never be E2E_P04MSTATUS_OKSOMELOST.
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The judgment of DeltaCounter == 1 in the client side shall behave as shown in :ref:`E2E Profile 4m Check step ''Do Checks'' - client overload`.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00781_00002
      
      <Verification criteria text>

.. sw_req:: The data flow of step ''Do Checks'' in E2E_P04mCheck() for the server side, except for judgment of DeltaCounter
   :id: PRS_E2E_EXT_00840_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The data flow of step ''Do Checks'' in E2E_P04mCheck() for the server side, except for judgment of DeltaCounter shall behave as shown in :ref:`E2E Profile 4m Check step ''Do Checks'' - server overload`.

   .. note:: When the judgment of ReceivedLength == Length is true, E2E returns E2E_P04MSTATUS_OK.

   .. note:: The implementation renames the state status as follows

      - E2E_P04MSTATUS_OK -> InternalProfileCheckStatus::kOk
      - E2E_P04MSTATUS_NONEWDATA -> InternalProfileCheckStatus::kNoNewData
      - E2E_P04MSTATUS_ERROR -> InternalProfileCheckStatus::kError
      - E2E_P04MSTATUS_REPEATED -> This state is never set
      - E2E_P04MSTATUS_WRONGSEQUENCE -> This state is never set
      - E2E_P04MSTATUS_OKSOMELOST -> This state is never set

   .. verify:: The data flow of step ''Do Checks'' in E2E_P04mCheck() except for judgment of DeltaCounter behaves correctly
      :id: VC_PRS_E2E_EXT_00840_00001
      
      Provide different inputs for the checker to cover all of the branches except for judgment of DeltaCounter mentioned in the requirement diagram.

.. sw_req:: The judgment of DeltaCounter in step ''Do Checks'' in E2E_P04mCheck() for the server side
   :id: PRS_E2E_EXT_00840_00002
   :status: rejected
   :reject_reason: Due to PRS_E2E_CONSTR_06300, no counter check is performed on the server side. So the state will never be E2E_P04MSTATUS_REPEATED, E2E_P04MSTATUS_WRONGSEQUENCE, or E2E_P04MSTATUS_OKSOMELOST.
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   The judgment of DeltaCounter in the server side shall behave as shown in :ref:`E2E Profile 4m Check step ''Do Checks'' - server overload`.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00840_00002
      
      <Verification criteria text>

E2E API specification
=====================

API of middleware to applications
---------------------------------

API of E2E
----------

.. sw_req:: E2E protocol shall provide the interface "E2E_check" and "E2E_protect" for Profile 4, 5, 6, 7 and 11.
   :id: PRS_E2E_EXT_00323_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   E2E protocol shall provide the following interface for Profile 4, 5, 6, 7 and 11:

   - E2E_check(in dataID, inout serializedData): e2eResult
   - E2E_protect(in dataID, inout serializedData)

   where:

   - dataID is a unique identifier of the exchanged data/information. In case of multiple instantiation, each single instance gets typically a separate dataID, even if the same type of information is transmitted
   - serializedData - vector/array of serialized data, where E2E header is located, next to serialized data
   - e2eResult - result of E2E checks, see previous section for the definition.

   .. note:: The check and protect functions have different API name and different arguments

   .. verify:: The checker/protector classes for each Profile have check/protect functions.
      :id: VC_PRS_E2E_EXT_00323_00001

      The checker classes for Profile 4, 5, 6, 7 and 11 have a check function.
      The protector classes for Profile 4, 5, 6, 7 and 11 have a protect function.

.. sw_req:: E2E protocol shall provide the interface "E2E_check" and "E2E_protect" for Profile 1, 2, 8, 22 and 44.
   :id: PRS_E2E_EXT_00323_00002
   :status: new/changed
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   E2E protocol shall provide the following interface for Profile 1, 2, 8, 22 and 44:

   - E2E_check(in dataID, inout serializedData): e2eResult
   - E2E_protect(in dataID, inout serializedData)

   where:

   - dataID is a unique identifier of the exchanged data/information. In case of multiple instantiation, each single instance gets typically a separate dataID, even if the same type of information is transmitted
   - serializedData - vector/array of serialized data, where E2E header is located, next to serialized data
   - e2eResult - result of E2E checks, see previous section for the definition.

   .. note:: The E2E Profile 1, 2, 8, 22 and 44 are not implemented.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00323_00002

      <Verification criteria text>

.. sw_req:: E2E protocol shall provide the interface "E2E_forward".
   :id: PRS_E2E_EXT_00323_00003
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   E2E protocol shall provide the following interface:

   - E2E_forward(in dataID, inout serializedData)

   where:

   - dataID is a unique identifier of the exchanged data/information. In case of multiple instantiation, each single instance gets typically a separate dataID, even if the same type of information is transmitted
   - serializedData - vector/array of serialized data, where E2E header is located, next to serialized data

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00323_00003

      <Verification criteria text>

.. sw_req:: For C/S (method) communication the E2E protocol shall provide the interface "E2E_check(for server)", "E2E_check(for client)" and "E2E_protect" for Profile 4m.
   :id: PRS_E2E_EXT_00828_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For C/S (method) communication the E2E protocol shall provide the following interface for Profile 4m:

   - E2E_check(in dataID, in messageType, in messageResult, in sourceID, in serializedData): e2eResult
   - E2E_check(in dataID, in messageType, in messageResult, out sourceID, in serializedData): e2eResult
   - E2E_protect(in dataID, in messageType, in messageResult, in sourceID, inout serializedData)

   where:

   - dataID is a unique identifier of the exchanged data/information. In case of multiple instantiation, each single instance gets typically a separate dataID, even if the same type of information is transmitted
   - messageType is used to distinguish between request and response messages
   - messageResult is used to distinguish between normal response and error response messages
   - sourceID is a unique identifier of the source of the exchanged data/information. In case C/S (method) communication, each single client gets a separate sourceID.
   - serializedData - vector/array of serialized data, where E2E header is located, next to serialized data
   - e2eResult - result of E2E checks, see previous section for the definition.

   Note that there are two overloads for E2E_check() that differ w.r.t. the direction of the sourceID. On the source side (i.e., the client side in case of C/S communication) the sourceID shall be provided by the caller to the E2E_check() in order to have the sourceID in the E2E header verified against the passed one. On the sink side (i.e., the server side in case of C/S communication) the sourceID shall be extracted from the E2E header by E2E_check() and shall be provided to caller.

   .. note:: The check and protect functions have different API name and different arguments

   .. verify:: The checker/protector classes for Profile 4m have check/protect functions.
      :id: VC_PRS_E2E_EXT_00828_00001

      The checker classes for Profile 4m have two check functions.
      The protector classes for Profile 4m have a protect function.

.. sw_req:: For C/S (method) communication the E2E protocol shall provide the interface "E2E_check(for server)", "E2E_check(for client)" and "E2E_protect" for Profile 7m, 8m and 44m.
   :id: PRS_E2E_EXT_00828_00002
   :status: new/changed
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For C/S (method) communication the E2E protocol shall provide the following interface for Profile 7m, 8m and 44m:

   - E2E_check(in dataID, in messageType, in messageResult, in sourceID, in serializedData): e2eResult
   - E2E_check(in dataID, in messageType, in messageResult, out sourceID, in serializedData): e2eResult
   - E2E_protect(in dataID, in messageType, in messageResult, in sourceID, inout serializedData)

   where:

   - dataID is a unique identifier of the exchanged data/information. In case of multiple instantiation, each single instance gets typically a separate dataID, even if the same type of information is transmitted
   - messageType is used to distinguish between request and response messages
   - messageResult is used to distinguish between normal response and error response messages
   - sourceID is a unique identifier of the source of the exchanged data/information. In case C/S (method) communication, each single client gets a separate sourceID.
   - serializedData - vector/array of serialized data, where E2E header is located, next to serialized data
   - e2eResult - result of E2E checks, see previous section for the definition.

   Note that there are two overloads for E2E_check() that differ w.r.t. the direction of the sourceID. On the source side (i.e., the client side in case of C/S communication) the sourceID shall be provided by the caller to the E2E_check() in order to have the sourceID in the E2E header verified against the passed one. On the sink side (i.e., the server side in case of C/S communication) the sourceID shall be extracted from the E2E header by E2E_check() and shall be provided to caller.

   .. note:: The E2E Profile 7m, 8m and 44m are not implemented.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00828_00002

      <Verification criteria text>

.. sw_req:: For C/S (method) communication the E2E protocol shall provide the interface "E2E_forward".
   :id: PRS_E2E_EXT_00828_00003
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For C/S (method) communication the E2E protocol shall provide the following interface:

   - E2E_forward(in dataID, in messageType, in messageResult, in sourceID, inout serializedData)

   where:

   - dataID is a unique identifier of the exchanged data/information. In case of multiple instantiation, each single instance gets typically a separate dataID, even if the same type of information is transmitted
   - messageType is used to distinguish between request and response messages
   - messageResult is used to distinguish between normal response and error response messages
   - sourceID is a unique identifier of the source of the exchanged data/information. In case C/S (method) communication, each single client gets a separate sourceID.
   - serializedData - vector/array of serialized data, where E2E header is located, next to serialized data

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00828_00003

      <Verification criteria text>

.. sw_req:: Check that DataID, Message Type, Message Result and SourceID in the packets of events, method requests and method responses are correct for Profile 4, 5, 6, 7, 11 and 4m
   :id: PRS_E2E_EXT_00318_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The middleware shall determine the DataID, the Message Type, the Message Result and the SourceID of the currently exchanged information for Profile 4, 5, 6, 7, 11 and 4m.

   .. verify:: Check that DataID, Message Type, Message Result and SourceID in the packets of events, method requests and method responses are correct for Profile 4, 5, 6, 7, 11 and 4m
      :id: VC_PRS_E2E_EXT_00318_00001

      Check that DataID, Message Type, Message Result and SourceID in the packets of events, method requests and method responses are correct for Profile 4, 5, 6, 7, 11 and 4m

.. sw_req:: Check that DataID, Message Type, Message Result and SourceID in the packets of events, method requests and method responses are correct for Profile 1, 2, 8, 22, 44, 7m, 8m and 44m
   :id: PRS_E2E_EXT_00318_00002
   :status: new/changed
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   The middleware shall determine the DataID, the Message Type, the Message Result and the SourceID of the currently exchanged information for Profile 1, 2, 8, 22, 44, 7m, 8m and 44m.

   .. note:: The E2E Profile 1, 2, 8, 22, 44, 7m, 8m and 44m are not implemented.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00318_00002
      
      <Verification criteria text>


.. sw_req:: The middleware invokes E2E check function of Profile 4, 5, 6, 7, 11 and 4m
   :id: PRS_E2E_EXT_00319_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For E2E profiles 4, 5, 6, 7, 11 and 4m, the middleware calls the E2E check function providing the DataID, Message Type, Message Result and SourceID along with the data.

   .. note:: The data is provided as follows when calling the E2E functions for each profile.

     - Profile 4, 5, 6, 7 and 11

       - DataID is not provided as an argument of E2E function, but E2E function can get DataID from member variable of class.
       - Message Type, Message Result and SourceID are not provided because they are not used.

     - Profile 4m(Client)

       - DataID and SourceID are not provided as arguments to the E2E function, but E2E function can get DataID and SourceID from member variable of class.

     - Profile 4m(Server)

       - None

   .. verify:: Provide the data required when calling E2E functions
      :id: VC_PRS_E2E_EXT_00319_00001
      
      Check the call of the E2E check function with the arguments from COM.
      Check the existence of data as class member variables.

.. sw_req:: The middleware invokes E2E protect function of Profile 4, 5, 6, 7, 11 and 4m
   :id: PRS_E2E_EXT_00319_00002
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For E2E profiles 4, 5, 6, 7, 11 and 4m, the middleware calls the E2E protect function providing the DataID, Message Type, Message Result and SourceID along with the data.

   .. note:: The data is provided as follows when calling the E2E functions for each profile.

     - Profile 4, 5, 6, 7 and 11

       - DataID is not provided as an argument of E2E function, but E2E function can get DataID from member variable of class.
       - Message Type, Message Result and SourceID are not provided because they are not used.

     - Profile 4m(Client)

       - DataID and SourceID are not provided as arguments to the E2E function, but E2E function can get DataID and SourceID from member variable of class.

     - Profile 4m(Server)
       
       - DataID is not provided as an argument of E2E function, but E2E function can get DataID from member variable of class.

   .. verify:: Provide the data required when calling E2E functions
      :id: VC_PRS_E2E_EXT_00319_00002
      
      Check the call of the E2E protect function with the arguments from COM.
      Check the existence of data as class member variables.

.. sw_req:: The middleware invokes E2E forward function of Profile 4, 5, 6, 7, 11 and 4m
   :id: PRS_E2E_EXT_00319_00003
   :status: rejected
   :reject_reason: Since the Forward function is not used in COM, it is "rejected".
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For E2E profiles 4, 5, 6, 7, 11 and 4m, the middleware calls the E2E forward function providing the DataID, Message Type, Message Result and SourceID along with the data.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00319_00003
      
      <Verification criteria text>

.. sw_req:: The middleware invokes E2E functions of Profile 1, 2, 8, 22, 44, 7m, 8m and 44m
   :id: PRS_E2E_EXT_00319_00004
   :status: new/changed
   :safety_level: QM
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   For E2E profiles 1, 2, 8, 22, 44, 7m, 8m and 44m, the middleware calls the E2E function and provides the DataID, Message type, Message result, and SourceID along with the data.

   .. note:: The E2E Profile 1, 2, 8, 22, 44, 7m, 8m and 44m are not implemented.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00319_00004
      
      <Verification criteria text>


.. sw_req:: The middleware shall provide the e2eResult to the receiver for Profile 4, 5, 6, 7, 11 and 4m.
   :id: PRS_E2E_EXT_00320_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   On the receiver side, the middleware shall provide the e2eResult determined by E2E to the receiver for Profile 4, 5, 6, 7, 11 and 4m.

   .. verify:: Check the e2eStatus and e2eState on the receiver side.
      :id: VC_PRS_E2E_EXT_00320_00001

      Check the e2eStatus and e2eState on the receiver side.

.. sw_req:: The middleware shall provide the e2eResult to the receiver for Profile 1, 2, 8, 22, 44, 7m, 8m and 44m.
   :id: PRS_E2E_EXT_00320_00002
   :status: new/changed
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False

   On the receiver side, the middleware shall provide the e2eResult determined by E2E to the receiver for Profile 1, 2, 8, 22, 44, 7m, 8m and 44m.

   .. note:: The E2E Profile 1, 2, 8, 22, 44, 7m, 8m and 44m are not implemented.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_EXT_00320_00002

      <Verification criteria text>

Configuration Parameters
========================

Protocol usage and guidelines
=============================

E2E and SOME/IP
---------------

Client-Server Communication
---------------------------

.. sw_req:: Using received counter as sequence counter in profile 4m.
   :id: PRS_E2E_UC_EXT_00606_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   In the E2E Profile 4m, when a client sends a request to the server, the server should use the received counter as sequence counter for the response, no matter if regular response or error response.

   .. verify:: Check that the counter of response is same as the counter of request.
      :id: VC_PRS_E2E_UC_EXT_00606_00001
      
      Check that the counter of response is same as the counter of request.

.. sw_req:: Using received counter as sequence counter in profile 7m, 8m and 44m.
   :id: PRS_E2E_UC_EXT_00606_00002
   :status: new/changed
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   In the E2E Profile 7m, 8m and 44m, when a client sends a request to the server, the server should use the received counter as sequence counter for the response, no matter if regular response or error response.
      
   .. note:: The E2E Profile 7m, 8m and 44m are not implemented.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_UC_EXT_00606_00002
      
      <Verification criteria text>

.. sw_req:: MaxDeltaCounter on the server-side for profile 4m.
   :id: PRS_E2E_CONSTR_EXT_06300_00001
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   In the E2E Profile 4m, for Client-Server Communication the MaxDeltaCounter on server-side shall be set to the maximum of the value range of the sequence counter.

   .. verify:: Confirming that there are no errors.
      :id: VC_PRS_E2E_CONSTR_EXT_06300_00001
      
      The method is called without invoking the callback, and the response is sent.

.. sw_req:: MaxDeltaCounter on the server-side for profiles 7m, 8m and 44m.
   :id: PRS_E2E_CONSTR_EXT_06300_00002
   :status: new/changed
   :safety_level: ASIL-B
   :satisfied_by: SC_COM_E2E
   :securityrelevant: False
   
   In the E2E Profile 7m, 8m and 44m, for Client-Server Communication the MaxDeltaCounter on server-side shall be set to the maximum of the value range of the sequence counter.
      
   .. note:: The E2E Profile 7m, 8m and 44m are not implemented.

   .. verify:: <VC Head>
      :id: VC_PRS_E2E_CONSTR_EXT_06300_00002
      
      <Verification criteria text>

Periodic use of E2E check
-------------------------

Error handling
--------------

Maximal lengths of Data, communication buses
--------------------------------------------

Functional Safety Requirements
------------------------------

Message Layout
--------------

Configuration constraints on Data IDs
-------------------------------------

Appendix
========
