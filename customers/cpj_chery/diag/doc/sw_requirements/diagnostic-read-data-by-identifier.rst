
.. _CPJ_CHERY_Diagnostic_read_data_by_identifier:

`CPJ_CHERY Diagnostic Read data by identifier`
------------------------------------
The ReadDataByIdentifier service allows the tester to request data record values from the ECU identified by recordDataIdentifiers.
The tester request message contains recordDataIdentifier(2 byte) value that identify data record maintained by the ECU.
Upon receiving a ReadDataByIdentifier request, the ECU will access the data elements of the records specified by the recordDataIdentifier parameter(s) and
transmit their value in one single ReadDataByIdentifier positive response containing the associated dataRecord parameter(s).

The following chapter describes all requirements for `CPJ_CHERY Diagnostic read data by identifier`.

This service is supported only in default session and extended session.

    .. note::
         If all the sessions are enabled for the DID, then Invalid session cannot be tested.

    .. table:: List of DIDs

      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | DIDs       | Requirement ID                      | Length(Bytes) | Description                                                   |
      +============+=====================================+===============+===============================================================+
      | F031       | REQ_SW_CPJ_CHERY_DIAG_RDBI_01       | 16            | Vehicle Manufacturer Calibration Data Part Number             |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | F032       | REQ_SW_CPJ_CHERY_DIAG_RDBI_02       | 24            | Vehicle manufacturer calibration version number               |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | F189       | REQ_SW_CPJ_CHERY_DIAG_RDBI_03       | 24            | vehicleManufacturerECUSoftwareVersionNumberDataIdentifier     |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | F013       | REQ_SW_CPJ_CHERY_DIAG_RDBI_04       | 16            | vehicleManufacturerLogisticSoftwarePartNumberDataIdentifier   |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | F190       | REQ_SW_CPJ_CHERY_DIAG_RDBI_05       | 17            | VINDataIdentifier                                             |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | F011       | REQ_SW_CPJ_CHERY_DIAG_RDBI_06       | 900           | Vehicle Configuration                                         |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | F186       | REQ_SW_CPJ_CHERY_DIAG_RDBI_07       | 1             | ActiveDiagnosticSession                                       |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 4000       | REQ_SW_CPJ_CHERY_DIAG_RDBI_08       | 4             | ADCC parameter configuration1                                 |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 4080       | REQ_SW_CPJ_CHERY_DIAG_RDBI_09       | 4             | ADCC parameter configuration2                                 |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 4001       | REQ_SW_CPJ_CHERY_DIAG_RDBI_10       | 1             | Battery Voltage                                               |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 4002       | REQ_SW_CPJ_CHERY_DIAG_RDBI_11       | 2             | Vehicle Speed                                                 |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 4003       | REQ_SW_CPJ_CHERY_DIAG_RDBI_12       | 3             | Odometer                                                      |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 4004       | REQ_SW_CPJ_CHERY_DIAG_RDBI_13       | 6             | Global real time                                              |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 4005       | REQ_SW_CPJ_CHERY_DIAG_RDBI_14       | 1             | Production Mode                                               |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 4008       | REQ_SW_CPJ_CHERY_DIAG_RDBI_15       | 1             | ETH port link status                                          |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 4009       | REQ_SW_CPJ_CHERY_DIAG_RDBI_16       | 6             | Minimum SQI of the Ethernet port                              |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 400B       | REQ_SW_CPJ_CHERY_DIAG_RDBI_17       | 6             | Current port SQI                                              |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 400C       | REQ_SW_CPJ_CHERY_DIAG_RDBI_18       | 1             | Master/Slave status                                           |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 400D       | REQ_SW_CPJ_CHERY_DIAG_RDBI_19       | 6             | Test mode status                                              |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | F193       | REQ_SW_CPJ_CHERY_DIAG_RDBI_20       | 9             | System Supplier ECU Hardware Version Number                   |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | F195       | REQ_SW_CPJ_CHERY_DIAG_RDBI_21       | 9             | System Supplier ECU Software Version Number                   |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | F18C       | REQ_SW_CPJ_CHERY_DIAG_RDBI_22       | 36            | ECU Serial Number                                             |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | F197       | REQ_SW_CPJ_CHERY_DIAG_RDBI_23       | 10            | System Name                                                   |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 4007       | REQ_SW_CPJ_CHERY_DIAG_RDBI_24       | 204           | Read EOL Parameter                                            |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 4C0F       | REQ_SW_CPJ_CHERY_DIAG_RDBI_25       | 204           | Read IOCAL Parameter                                          |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 470B       | REQ_SW_CPJ_CHERY_DIAG_RDBI_26       | 14            | Config Code In Dataset                                        |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 400F       | REQ_SW_CPJ_CHERY_DIAG_RDBI_27       | 12            | Aftersales Calibration Precondition Status                    |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 4010       | REQ_SW_CPJ_CHERY_DIAG_RDBI_28       | 12            | Aftersales Calibration Result                                 |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 4011       | REQ_SW_CPJ_CHERY_DIAG_RDBI_29       | 264           | Aftersales Calibration Result Delta                           |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | 0102       | REQ_SW_CPJ_CHERY_DIAG_RDBI_30       | 19            | Front Camera Calibration Result                               |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+
      | F091       | REQ_SW_CPJ_CHERY_DIAG_RDBI_31       | Dynamic       | DTC Fault Number Mapping                                      |
      +------------+-------------------------------------+---------------+---------------------------------------------------------------+

.. req-sw:: CPJ_CHERY Read data by identifier service of DID F031 - Vehicle Manufacturer Calibration Data Part Number
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 F0 31
                              d)Expected response is 62 F0 31 + 16 Bytes Vehicle Manufacturer Calibration Data Part Number
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : F031
   2. DID_description              : Vehicle Manufacturer Calibration Data Part Number
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 16 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 F0 31
   10. Response_Message            : 62 F0 31 + 16 Bytes Vehicle Manufacturer Calibration Data Part Number
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID F032 - Vehicle manufacturer calibration version number
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 F0 32
                              d)Expected response is 62 F0 32 + 24 Bytes Vehicle manufacturer calibration version number
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : F032
   2. DID_description              : Vehicle manufacturer calibration version number
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 24 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 F0 32
   10. Response_Message            : 62 F0 32 + 24 Bytes Vehicle manufacturer calibration version number
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID F189 - vehicleManufacturerECUSoftwareVersionNumberDataIdentifier
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 F1 89
                              d)Expected response is 62 F1 89 + 24 Bytes vehicleManufacturerECUSoftwareVersionNumberDataIdentifier
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : F189
   2. DID_description              : vehicleManufacturerECUSoftwareVersionNumberDataIdentifier
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 24 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 F1 89
   10. Response_Message            : 62 F1 89 + 24 Bytes vehicleManufacturerECUSoftwareVersionNumberDataIdentifier
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID F013 - vehicleManufacturerLogisticSoftwarePartNumberDataIdentifier
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 F0 13
                              d)Expected response is 62 F0 13 + 16 Bytes vehicleManufacturerLogisticSoftwarePartNumberDataIdentifier
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : F013
   2. DID_description              : vehicleManufacturerLogisticSoftwarePartNumberDataIdentifier
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 16 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 F0 13
   10. Response_Message            : 62 F0 13 + 16 Bytes vehicleManufacturerLogisticSoftwarePartNumberDataIdentifier
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID F190 - VINDataIdentifier
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_05
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 F1 90
                              d)Expected response is 62 F1 90 + 17 Bytes VIN
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : F190
   2. DID_description              : VINDataIdentifier
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 17 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : ov_pdm
   9. Request_Message              : 22 F1 90
   10. Response_Message            : 62 F1 90 + 17 Bytes VIN
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID F011 - Vehicle Configuration
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_06
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 F0 11
                              d)Expected response is 62 F0 11 + 900 Bytes Vehicle Configuration
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : F011
   2. DID_description              : Vehicle Configuration
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 900 Bytes
   7. data_type                    : HEX
   8. transmitter_component        : ov_pdm
   9. Request_Message              : 22 F0 11
   10. Response_Message            : 62 F0 11 + 900 Bytes Vehicle Configuration
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID F186 - ActiveDiagnosticSession
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_07
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 F1 86
                              d)Expected response is 62 F1 86 + 1 Byte ActiveDiagnosticSession
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : F186
   2. DID_description              : DependecyCheckSuccessCounter
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 1 Byte
   7. data_type                    : HEX
   8. transmitter_component        : NA
   9. Request_Message              : 22 F1 86
   10. Response_Message            : 62 F1 86 + 1 Byte ActiveDiagnosticSession
   .. note::
        The response value for ActiveDiagnosticSession is as below:
        0x01: Default session
        0x02: Programming session
        0x03: Extended session


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 4000 - ADCC parameter configuration1
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_08
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 40 00
                              d)Expected response is 62 40 00 + 4 Bytes ADCC parameter configuration1
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 4000
   2. DID_description              : ADCC parameter configuration1
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 4 Bytes
   7. data_type                    : HEX
   8. transmitter_component        : NA
   9. Request_Message              : 22 40 00
   10. Response_Message            : 62 40 00 + 4 Bytes ADCC parameter configuration1
   .. note::
        The response value for ADCC parameter configuration1 is as below:
        +-------+------+------+------+------+------+------+------+------+
        | Byte  | Bit7 | Bit6 | Bit5 | Bit4 | Bit3 | Bit2 | Bit1 | Bit0 |
        +=======+======+======+======+======+======+======+======+======+
        | Byte0 | 4001 | 4002 | 4003 | 4004 | 4005 | 4006 | 4007 | 4008 |
        +-------+------+------+------+------+------+------+------+------+
        | Byte1 | 4009 | 400A | 400B | 400C | 400D | 400E | 400F | 4010 |
        +-------+------+------+------+------+------+------+------+------+
        | Byte2 | 4011 | 4012 | 4013 | 4014 | 4015 | 4016 | 4017 | 4018 |
        +-------+------+------+------+------+------+------+------+------+
        | Byte3 | 4019 | 401A | 401B | 401C | 401D | 401E | 401F | 4020 |
        +-------+------+------+------+------+------+------+------+------+
        0: Not Supported
        1: Supported

        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 4080 - ADCC parameter configuration2
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_09
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 40 80
                              d)Expected response is 62 40 80 + 4 Bytes ADCC parameter configuration2
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 4080
   2. DID_description              : ADCC parameter configuration2
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 4 Bytes
   7. data_type                    : HEX
   8. transmitter_component        : NA
   9. Request_Message              : 22 40 80
   10. Response_Message            : 62 40 80 + 4 Bytes ADCC parameter configuration2
   .. note::
        The response value for ADCC parameter configuration2 is as below:
        +-------+------+------+------+------+------+------+------+------+
        | Byte  | Bit7 | Bit6 | Bit5 | Bit4 | Bit3 | Bit2 | Bit1 | Bit0 |
        +=======+======+======+======+======+======+======+======+======+
        | Byte0 | 4081 | 4082 | 4083 | 4084 | 4085 | 4086 | 4087 | 4088 |
        +-------+------+------+------+------+------+------+------+------+
        | Byte1 | 4089 | 408A | 408B | 408C | 408D | 408E | 408F | 4090 |
        +-------+------+------+------+------+------+------+------+------+
        | Byte2 | 4091 | 4092 | 4093 | 4094 | 4095 | 4096 | 4097 | 4098 |
        +-------+------+------+------+------+------+------+------+------+
        | Byte3 | 4099 | 409A | 409B | 409C | 409D | 409E | 409F | 40A0 |
        +-------+------+------+------+------+------+------+------+------+
        0: Not Supported
        1: Supported

        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 4001 - Battery Voltage
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_10
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 40 01
                              d)Expected response is 62 40 01 + 1 Byte Battery Voltage
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 4001
   2. DID_description              : Battery Voltage
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 1 Byte
   7. data_type                    : Unsigned
   8. transmitter_component        : ssm
   9. Request_Message              : 22 40 01
   10. Response_Message            : 62 40 01 + 1 Byte Battery Voltage
   .. note::
        The response value for Battery Voltage is as below:
        - **Factor**: 0.1
        - **Offset**: 0
        - **Unit**: V
        - **Conversion Formula**:: PhysicalValue (V) = (RawValue * 0.1) + 0

        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 4002 - Vehicle Speed
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_11
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 40 02
                              d)Expected response is 62 40 02 + 2 Bytes Vehicle Speed
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 4002
   2. DID_description              : Vehicle Speed
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 2 Bytes
   7. data_type                    : Unsigned
   8. transmitter_component        : ov_valin
   9. Request_Message              : 22 40 02
   10. Response_Message            : 62 40 02 + 2 Bytes Vehicle Speed
   .. note::
        The response value for Vehicle Speed is as below:
        - **Factor**: 0.0625
        - **Offset**: 0
        - **Unit**: km/h
        - **Conversion Formula**:: PhysicalValue (km/h) = (RawValue * 0.0625) + 0

        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 4003 - Odometer
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_12
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 40 03
                              d)Expected response is 62 40 03 + 3 Bytes Odometer
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 4003
   2. DID_description              : Odometer
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 3 Bytes
   7. data_type                    : Unsigned
   8. transmitter_component        : ov_valin
   9. Request_Message              : 22 40 03
   10. Response_Message            : 62 40 03 + 3 Bytes Odometer
   .. note::
        The response value for Odometer is as below:
        - **Factor**: 0.1
        - **Offset**: 0
        - **Unit**: km
        - **Conversion Formula**:: PhysicalValue (km) = (RawValue * 0.1) + 0

        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 4004 - Global real time
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_13
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 40 04
                              d)Expected response is 62 40 04 + 6 Bytes Global real time
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 4004
   2. DID_description              : Global real time
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 6 Bytes
   7. data_type                    : Unsigned
   8. transmitter_component        : ov_valin
   9. Request_Message              : 22 40 04
   10. Response_Message            : 62 40 04 + 6 Bytes Global real time
   .. note::
        The response value for Global real time is as below:
        Byte 0: Year, phy = raw + 2000, default raw value 0
        Byte 1: Month, phy = raw, default raw value 1
        Byte 2: Day, phy = raw, default raw value 1
        Byte 3: Hour, phy = raw, default raw value 0
        Byte 4: Minute, phy = raw, default raw value 0
        Byte 5: Second, phy = raw, default raw value 0

        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 4005 - Production Mode
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_14
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 40 05
                              d)Expected response is 62 40 05 + 1 Byte Production Mode
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 4005
   2. DID_description              : Production Mode
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 1 Byte
   7. data_type                    : Unsigned
   8. transmitter_component        : ov_pdm
   9. Request_Message              : 22 40 05
   10. Response_Message            : 62 40 05 + 1 Byte Production Mode
   .. note::
        The response value for Production Mode is as below:
        0x00: Normal Mode
        0x01: Production Mode

        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 4008 - ETH port link status
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_15
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 40 08
                              d)Expected response is 62 40 08 + 1 Byte ETH port link status
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 4008
   2. DID_description              : ETH port link status
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 1 Byte
   7. data_type                    : Unsigned
   8. transmitter_component        : ethernet
   9. Request_Message              : 22 40 08
   10. Response_Message            : 62 40 08 + 1 Byte ETH port link status
   .. note::
        The response value for ETH port link status is as below:
        Bit 7-6: Reserved
        Bit 5: FRM link status
        Bit 4: FLM link status
        Bit 3: ICC link status
        Bit 2: FCM link status
        Bit 1: LCM link status
        Bit 0: VCC/FLZCU link status

        0: link down
        1: link up


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 4009 - Minimum SQI of the Ethernet port
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_16
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 40 09
                              d)Expected response is 62 40 09 + 6 Bytes Minimum SQI of the Ethernet port
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 4009
   2. DID_description              : Minimum SQI of the Ethernet port
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 6 Bytes
   7. data_type                    : HEX
   8. transmitter_component        : ethernet
   9. Request_Message              : 22 40 09
   10. Response_Message            : 62 40 09 + 6 Bytes Minimum SQI of the Ethernet port
   .. note::
        The response value for Minimum SQI of the Ethernet port is as below:
        Byte 0: VCC/FLZCU minimum SQI
        Byte 1: LCM minimum SQI
        Byte 2: FCM minimum SQI
        Byte 3: ICC minimum SQI
        Byte 4: FLM minimum SQI
        Byte 5: FRM minimum SQI


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 400B - Current port SQI
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_17
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 40 0B
                              d)Expected response is 62 40 0B + 6 Bytes Current port SQI
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 400B
   2. DID_description              : Current port SQI
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 6 Bytes
   7. data_type                    : HEX
   8. transmitter_component        : ethernet
   9. Request_Message              : 22 40 0B
   10. Response_Message            : 62 40 0B + 6 Bytes Current port SQI
   .. note::
        The response value for Current port SQI is as below:
        Byte 0: VCC/FLZCU current SQI
        Byte 1: LCM current SQI
        Byte 2: FCM current SQI
        Byte 3: ICC current SQI
        Byte 4: FLM current SQI
        Byte 5: FRM current SQI


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 400C - Master/Slave status
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_18
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 40 0C
                              d)Expected response is 62 40 0C + 1 Byte Master/Slave status
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 400C
   2. DID_description              : Master/Slave status
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 1 Byte
   7. data_type                    : HEX
   8. transmitter_component        : ethernet
   9. Request_Message              : 22 40 0C
   10. Response_Message            : 62 40 0C + 1 Byte Master/Slave status
   .. note::
        The response value for Master/Slave status is as below:
        Bit 7-6: Reserved
        Bit 5: FRM Master/Slave status
        Bit 4: FLM Master/Slave status
        Bit 3: ICC Master/Slave status
        Bit 2: FCM Master/Slave status
        Bit 1: LCM Master/Slave status
        Bit 0: VCC/FLZCU Master/Slave status

        0: Slave mode
        1: Master mode


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 400D - Test mode status
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_19
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 40 0D
                              d)Expected response is 62 40 0D + 6 Bytes Test mode status
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 400D
   2. DID_description              : Test mode status
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 6 Bytes
   7. data_type                    : HEX
   8. transmitter_component        : ethernet
   9. Request_Message              : 22 40 0D
   10. Response_Message            : 62 40 0D + 6 Bytes Test mode status
   .. note::
        The response value for Test mode status is as below:
        Byte 0: VCC/FLZCU test mode status
        Byte 1: LCM test mode status
        Byte 2: FCM test mode status
        Byte 3: ICC test mode status
        Byte 4: FLM test mode status
        Byte 5: FRM test mode status


.. req-sw:: CPJ_CHERY Read data by identifier service of DID F193 - System Supplier ECU Hardware Version Number
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_20
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 F1 93
                              d)Expected response is 62 F1 93 + 9 Bytes System Supplier ECU Hardware Version Number
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : F193
   2. DID_description              : System Supplier ECU Hardware Version Number
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 9 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 F1 93
   10. Response_Message            : 62 F1 93 + 9 Bytes System Supplier ECU Hardware Version Number
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID F195 - System Supplier ECU Software Version Number
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_21
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 F1 95
                              d)Expected response is 62 F1 95 + 9 Bytes System Supplier ECU Software Version Number
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : F195
   2. DID_description              : System Supplier ECU Software Version Number
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 9 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 F1 95
   10. Response_Message            : 62 F1 95 + 9 Bytes System Supplier ECU Software Version Number
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID F18C - ECU Serial Number
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_22
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 F1 8C
                              d)Expected response is 62 F1 8C + 36 Bytes ECU Serial Number
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : F18C
   2. DID_description              : ECU Serial Number
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 36 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 F1 8C
   10. Response_Message            : 62 F1 8C + 36 Bytes ECU Serial Number
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID F197 - System Name
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_23
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 F1 97
                              d)Expected response is 62 F1 97 + 10 Bytes System Name
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : F197
   2. DID_description              : System Name
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 10 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 F1 97
   10. Response_Message            : 62 F1 97 + 10 Bytes System Name
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 4007 - Read EOL Parameter
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_24
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 40 07
                              d)Expected response is 62 40 07 + 204 Bytes EOL Parameter
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 4007
   2. DID_description              : Read EOL Parameter
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 204 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 40 07
   10. Response_Message            : 62 40 07 + 204 Bytes EOL Parameter
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 4C0F - Read IOCAL Parameter
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_25
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 4C 0F
                              d)Expected response is 62 4C 0F + 204 Bytes IOCAL Parameter
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 4C0F
   2. DID_description              : Read IOCAL Parameter
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 204 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 4C 0F
   10. Response_Message            : 62 4C 0F + 204 Bytes IOCAL Parameter
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 470B - Config Code In Dataset
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_26
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 47 0B
                              d)Expected response is 62 47 0B + 14 Bytes Config Code In Dataset
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 470B
   2. DID_description              : Config Code In Dataset
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 14 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 47 0B
   10. Response_Message            : 62 47 0B + 14 Bytes Config Code In Dataset
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 400F - Aftersales Calibration Precondition Status
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_27
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 40 0F
                              d)Expected response is 62 40 0F + 12 Bytes Aftersales Calibration Precondition Status
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 400F
   2. DID_description              : Aftersales Calibration Precondition Status
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 12 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 40 0F
   10. Response_Message            : 62 40 0F + 12 Bytes Aftersales Calibration Precondition Status
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 4010 - Aftersales Calibration Result
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_28
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 41 00
                              d)Expected response is 62 41 00 + 12 Bytes Aftersales Calibration Result
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 4010
   2. DID_description              : Aftersales Calibration Result
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 12 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 41 00
   10. Response_Message            : 62 41 00 + 12 Bytes Aftersales Calibration Result
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 4011 - Aftersales Calibration Result Delta
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_29
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 40 11
                              d)Expected response is 62 40 11 + 264 Bytes Aftersales Calibration Result Delta
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 4011
   2. DID_description              : Aftersales Calibration Result Delta
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 264 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 40 11
   10. Response_Message            : 62 40 11 + 264 Bytes Aftersales Calibration Result Delta
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID 0102 - Front Camera Calibration Result
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_30
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 01 02
                              d)Expected response is 62 01 02 + 264 Bytes Front Camera Calibration Result
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : 0102
   2. DID_description              : Front Camera Calibration Result
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : 264 Bytes
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 01 02
   10. Response_Message            : 62 01 02 + 264 Bytes Front Camera Calibration Result
   .. note::
        The value is handled by MCU side.


.. req-sw:: CPJ_CHERY Read data by identifier service of DID F091 - DTC Fault Number Mapping
   :id: REQ_SW_CPJ_CHERY_DIAG_RDBI_31
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: reviewed with tester team
   :da_test_platform: BSW_HoL
   :da_feature_name: Read DID
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a)Flash memory has to be erased or flash all image(MCU and MPU)
                              b)Enter into Default/Extended session
                              c)Enter 22 F0 91
                              d)Expected response is 62 F0 91 + DTC Fault Number Mapping
   :da_cfr_index: Low
   :da_req_category: REQ

   DID requirement description-

   1. DID                          : F091
   2. DID_description              : DTC Fault Number Mapping
   3. DID_read/write               : Read
   4. read session                 : Default session, extended session
   5. security_level               : NA
   6. data_size                    : Dynamic, depends on the number of DTCs
   7. data_type                    : ASCII
   8. transmitter_component        : NA
   9. Request_Message              : 22 F0 91
   10. Response_Message            : 62 F0 91 + DTC Fault Number Mapping
   .. note::
        The value is handled by MCU side.

