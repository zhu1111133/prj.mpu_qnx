Known Limitations
=================

This chapter describes known limitation of the `DM`_ in respect to general claimed goals of the module. The nature of
constraints can be a general exclusion of a certain domain / functionality or it can be that the provided standard has
not yet integrated this functionality and will do so in future releases.

- Only scheduler type 1 from `DOC_ISO_2d_14229_2d_1_2d_2020`_ is supported for service 0x2A
- Subfunction 'defineByMemoryAddress' for service 0x2C is not supported
- OBD ISO 15031 and WWH OBD ISO 27145 is not supported by the `DM`_.
- *Software Cluster*/*Diagnostic Server instances* are supported by `DM`_ interfaces but are not specified in detail.
- *DoIP edge node* is not supported by the `DM`_.
- The following `UDS service`_ are not implemented by the `DM`_:

  - 0x23 ReadMemoryByAddress
  - 0x24 ReadScalingDataByIdentifier
  - 0x2F InputOutputControlByIdentifier
  - 0x38 RequestFileTransfer
  - 0x3D WriteMemoryByAddress
  - 0x83 AccessTimingParameter
  - 0x84 SecuredDataTransmission
  - 0x87 LinkControl

- Sub-functions of `UDS service`_ are implemented according to ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_ unless
  explicitly stated.
- The UDS mirror event memory is not supported by the `DM`_. As a result of this, the `DM`_ does not support the `UDS
  service`_

  - 0x19 with subfunction 0x0F (reportMirrorMemoryDTCByStatusMask)
  - 0x19 with subfunction 0x10 (reportMirrorMemoryDTCExtDataRecordByDTCNumber)
  - 0x19 with subfunction 0x11 (reportNumberOfMirrorMemoryDTCByStatusMask)

- The OBD/WWH OBD is not supported by the `DM`_. As a result of this, the `DM`_ does not support the `UDS service`_

  - 0x19 with subfunction 0x05 (reportDTCStoredDataByRecordNumber)
  - 0x19 with subfunction 0x12 (reportNumberOfEmissionsOBDDTCByStatusMask)
  - 0x19 with subfunction 0x13 (reportEmissionsOBDDTCByStatusMask)
  - 0x19 with subfunction 0x42 (reportWWHOBDDTCByMaskRecord)
  - 0x19 with subfunction 0x55 (reportWWHOBDDTCWithPermanentStatus)

- The following general `UDS service`_ of *ReadDTCInformation* are not supported:

  - 0x19 with subfunction 0x03 (reportDTCSnapshotIdentification)
  - 0x19 with subfunction 0x08 (reportDTCBySeverityMaskRecord)
  - 0x19 with subfunction 0x09 (reportSeverityInformationOfDTC)
  - 0x19 with subfunction 0x0B (reportFirstTestFailedDTC)
  - 0x19 with subfunction 0x0C (reportFirstConfirmedDTC)
  - 0x19 with subfunction 0x0D (reportMostRecentTestFailedDTC)
  - 0x19 with subfunction 0x0E (reportMostRecentConfirmedDTC)
  - 0x19 with subfunction 0x15 (reportDTCWithPermanentStatus)
  - 0x19 with subfunction 0x16 (reportDTCExtDataRecordByRecordNumber)

- Event Memory: Variant handling at runtime for events/DTCs is not supported.
- Event Memory: Details for combined events are not specified.
- Persistent Storage of failed attempts to change security level : After each increment of the attempt counter, it shall
  be persisted to survive accidental or intended resets. Here the option to select the persistent storage is mandatory in
  Adaptive Autosar.
- Only Subfunction 0x01 (ON) and Subfunction 0x02 (OFF) is supported for service 0x85.
- For the `UDS service`_ 0x86 ResponseOnEvent the following applies:

  - Queuing of `event`_ is not supported.
  - Regarding the request message parameter eventWindowTime (refer to B.2 in `DOC_ISO_2d_14229_2d_1_2d_2020`_\ ), the only
    values supported are infiniteTimeToResponse and powerWindowTime.

- The Diagnostic Manager only implements the UDS Service Authentication (0x29) via PKI certificate exchange.
  Authentication with challenge-response (ACR) is currently out of scope of the Diagnostic Manager.

