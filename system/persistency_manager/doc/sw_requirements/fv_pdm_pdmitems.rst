.. _pdm_items:

`PDM Items`
-----------

The following chapter describes all requirements for `pdmitems`.

PDM_data_items                                      | PID  | Length  | Default_value
 1. NVM_fv_if_fv_sec_data_items_SecAccModeFlag      | 8198 | 4 byte  | 0xCAFEAFFE
 2. NVM_fv_if_fv_dia_data_itmes_SecAccRetryCounter  | 8201 | 1 byte  | 0x00

.. note::
   The PersistentID(PID) should be in used in hexadecimal format.

.. req-sw:: Functionality of fv_pdm - security access mode flag.
   :id: REQ_SW_FV_IF_PDM_PDMITEMS_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with UVH4KOR and UPP7KOR (System Test Team)
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: 1) Flash mcu application software.
                              2) Enter RBEOL.
                              3) Unlock Secure Access.
                              4) To write use 3D service with PID and its length and data(Ex-0x10203040).
                              5) With the 23 service read same PID and its length then expected value is 0x10203040.
                              7) Reboot the ECU.
                              8) Again read the value then expected is 0x10203040.
   :da_cfr_index: Low

    .. note::
        Software reflash is applicable.

.. req-sw:: Functionality of fv_pdm - RBEOL Security Attempt Counter.
   :id: REQ_SW_FV_IF_PDM_PDMITEMS_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with UVH4KOR and UPP7KOR (System Test Team)
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: 1) Flash mcu application software.
                              2) Enter RBEOL.
                              3) Unlock Secure Access.
                              4) To write use 3D service with PID and its length and data(Ex-0x09).
                              5) With the 23 service read same PID and its length then expected value is 0x09.
                              6) Reboot the ECU.
                              7) Again read the value then expected is 0x09.
   :da_cfr_index: Low

    .. note::
        note: Software reflash is applicable.

.. req-sw:: Functionality of fv_pdm - After Software Upgrade(re-flash), the before saved PDM data should be restored.
   :id: REQ_SW_FV_IF_PDM_PDMITEMS_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with UVH4KOR
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: 1) Flash mcu application software.
                              2) Enter RBEOL.
                              3) Unlock Secure Access.
                              4) To write use 3D service with any PID with its length and data
                              5) Reflash the mcu application software without EEPROM.
                              5) With the 23 service read same PID and its length.
                              6) Read value should be same as written value.
   :da_cfr_index: Low

   If Any change in Data item like Size, Persistent Id or New data item is added, PDM shall restore those data item with default values.

.. req-sw:: PDM Wrapper to Diagnostics - PDM shall be able to process write or read request of dataitem from Diagnostics.
   :id: REQ_SW_FV_IF_PDM_PDMITEMS_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with UVH4KOR and UPP7KOR (System Test Team)
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: 1)Flash mcu application software.
                              2)Enter RBEOL
                              3)Unlock Secure Access.
                              4)Write data Request -
                                Valid Persistent ID with corresponding block length is sent via Diagnostic request
                                Send request : 3D 22 XX XX YY YY DD DD DD ...
                                where,
                                    XX XX (in Two bytes) => Persistent ID
                                    YY YY (in Two bytes) => Block Size to be Write
                                    DD DD DD ... => Data to be Written
                                    Expected response : 7D 22 XX XX YY YY DD DD DD ...
                              5)Read data request -
                                Valid Persistent ID and Valid Persistent length is sent via Diagnostic request
                                Send request : 23 22 XX XX YY YY
                                Where,
                                    XX XX (in Two bytes) - Persistent ID
                                    YY YY (in Two bytes) - Block Size to be read
                                    Expected response : 63 22 XX XX YY YY ZZ ZZ ZZ ...
   :da_cfr_index: Low
