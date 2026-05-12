.. _secure_access:

`Secure access service`
-----------------------
The following chapter describes all requirements for `Secure Access Service`.

.. req-sw:: Secure access service for diagnostics
   :id: REQ_SW_DIAG_SECURE_ACCESS_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria: a) SW is flashed and running
                              b) Enter extended session
                              c) Send valid length request seed and positive response is expected
                              d) Send valid key and positive response for send key request
   :da_cfr_index: Low
   
   VRTE shall forward secure access service 0x27 with subfunction 01 to Diag_App.
   Diag_App shall respond default seed to VRTE.
   VRTE shall forward secure access service 0x27 with subfunction 02 and key value  to Diag_App.
   The Diag_App shall send positive response if received key is valid key.
   Seed and key are hardcoded in the software as 2 bytes Seed : 0x3657 and 2 bytes key : 0xC9A9

.. req-sw:: Secure access service check session
   :id: REQ_SW_DIAG_SECURE_ACCESS_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria: a) SW is flashed and running
                              b) Send valid length request seed in unsupported session(valid is extended)
                              c) NRC 7F(Response code : 7F 27 7F) is expected.
   :da_cfr_index: Low

   VRTE shall send NRC 7F(service not supported in active diagnostic session) if session is not extended session for secure access service.

.. req-sw:: Secure access service check subfunction
   :id: REQ_SW_DIAG_SECURE_ACCESS_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria: a) SW is flashed and running
                              b) Enter into extended session
                              c) Send invalid subfunction(valid are 0x01 for seed and 0x02 for key)
                              d) NRC 12(Response code : 7F 27 12) is expected.
   :da_cfr_index: Low

   VRTE shall send NRC 12 if subfunctions other than than 01 and 02 for secure access service are received.

.. req-sw:: Secure access service check length.
   :id: REQ_SW_DIAG_SECURE_ACCESS_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria: a) SW is flashed and running
                              c) Enter into extended session
                              d) Send invalid length(valid are 2 byte seed and 2 byte key)
                              e) NRC 13(Response code : 7F 27 13) is expected.
   :da_cfr_index: Low

   VRTE shall send NRC 13 for invalid length for secure access service as configured in VRTE.

.. req-sw:: Secure access service check sequence
   :id: REQ_SW_DIAG_SECURE_ACCESS_05
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_HoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria: a) SW is flashed and running
                              b) Enter into extended session
                              c) Send key before requesting for seed
                              d) NRC 24(Response code : 7F 27 24) is expected.
   :da_cfr_index: Low

   VRTE shall send NRC 24 if 'sendkey' subfunction value(02) is received without first receiving a 'requestSeed'(01) request message.

.. req-sw:: Secure access service check valid key
   :id: REQ_SW_DIAG_SECURE_ACCESS_06
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_SoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria: a) SW is flashed and running
                              b) Enter into extended session
                              c) Send invalid key
                              d) NRC 35(Response code : 7F 27 35) is expected for 2 invalid attempts.
   :da_cfr_index: Low

   The Diag_App shall send NRC 35 if key is not valid and security access failure counter shall be incremented by 1.

.. req-sw:: Secure access service check exceeded number of attempts
   :id: REQ_SW_DIAG_SECURE_ACCESS_07
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_SoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria: a) SW is flashed and running
                              b) Enter into extended session
                              c) Send invalid key 2 times then in 3rd attempt response is NRC 36(7F 27 36)
   :da_cfr_index: Low

   The Diag_App shall send NRC 36 when security failure count reaches 3.
   Diag_App shall start a 10 seconds timer before accepting new request.

.. req-sw:: Secure access service check required time delay not expired
   :id: REQ_SW_DIAG_SECURE_ACCESS_08
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_SoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria: a) SW is flashed and running
                              b) Enter into extended session
                              c) Send invalid key 2 times then in 3rd attempt response is NRC 36 ( 7F 27 36)
                              d) NRC 37(7F 27 37) is expected when any request is send during this 10 seconds.
   :da_cfr_index: Low

   The Diag_App shall reject any request send during 10 seconds delay with NRC 37(Required time delay not expired).

.. req-sw:: Secure access service check after delay timer expires
   :id: REQ_SW_DIAG_SECURE_ACCESS_09
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_SoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_req_category: REQ
   :da_verification_criteria: a) SW is flashed and running
                              b) Enter into extended session
                              c) Once delay timer is expired ,send valid key
                              d) Positive response is expected.
   :da_cfr_index: Low

   The Diag_App shall send positive response for valid key after delay timer(10s) is expired.
