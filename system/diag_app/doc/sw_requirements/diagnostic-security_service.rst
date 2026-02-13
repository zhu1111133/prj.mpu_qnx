.. _secure_access:

`Secure access service`
-----------------------
The following chapter describes all requirements for `Secure Access Service`.

.. req-sw:: Secure access service for diagnostics
   :id: REQ_SW_DIAG_SECURE_ACCESS_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_SoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a) Flash memory has to be erased or flash all image
                              b) Enter extended session
                              c) Send valid length request seed and positive response is expected
                              d) Send valid key and positive response for send key request
   :da_cfr_index: Low
   
   The SW shall send positive response for request seed of valid length request and positive response for send key if tester sends valid key.
   Seed and key are hardcoded in the software as 2 bytes Seed : 0x3657 and 2 bytes key : 0xC9A9

.. req-sw:: Secure access service in an unsupported session
   :id: REQ_SW_DIAG_SECURE_ACCESS_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a) Flash memory has to be erased or flash all image
                              b) Send valid length request seed in unsupported session(valid is extended)
                              c) NRC 7F(Response code : 7F 27 7F) is expected.
   :da_cfr_index: Low

   The SW shall send NRC 7F(service not supported in active diagnostic session) for invalid session.

.. req-sw:: Secure access service in invalid subfunction
   :id: REQ_SW_DIAG_SECURE_ACCESS_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_SoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a) Flash memory has to be erased or flash all image
                              b) Enter into extended session
                              c) Send invalid length(valid are 2 byte seed and 2 byte key)
                              d) NRC 13(Response code : 7F 27 12) is expected.
   :da_cfr_index: Low

   The SW shall send NRC 12 for any other subfunctions sent.

.. req-sw:: Secure access service with an invalid length.
   :id: REQ_SW_DIAG_SECURE_ACCESS_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_SoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a) Flash memory has to be erased or flash all image
                              c) Enter into extended session
                              d) Send invalid length(valid are 2 byte seed and 2 byte key)
                              e) NRC 13(Response code : 7F 27 13) is expected.
   :da_cfr_index: Low

   The SW shall send NRC 13 for invalid length for request seed and send key request.

.. req-sw:: Secure access service in incorrect sequence
   :id: REQ_SW_DIAG_SECURE_ACCESS_05
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_SoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a) Flash memory has to be erased or flash all image
                              b) Enter into extended session
                              c) Send key before requesting for seed
                              d) NRC 24(Response code : 7F 27 24) is expected.
   :da_cfr_index: Low

   The SW shall send NRC 24 if 'sendkey' subfunction value is received without first receiving a 'requestSeed' request message.

.. req-sw:: Secure access service using an invalid key
   :id: REQ_SW_DIAG_SECURE_ACCESS_06
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_SoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a) Flash memory has to be erased or flash all image
                              b) Enter into extended session
                              c) Send invalid key
                              d) NRC 35(Response code : 7F 27 35) is expected for 2 invalid attempts.
   :da_cfr_index: Low

   The SW shall send NRC 35 for an invalid key and security access failure counter shall be incremented by 1.

.. req-sw:: Secure access service with exceeded number of attempts
   :id: REQ_SW_DIAG_SECURE_ACCESS_07
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_SoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a) Flash memory has to be erased or flash all image
                              b) Enter into extended session
                              c) Send invalid key 2 times then in 3rd attempt response is NRC 36(7F 27 36)
   :da_cfr_index: Low

   The SW shall send NRC 36 when security failure count reaches 3 and also inserts a 10 seconds delay.

.. req-sw:: Secure access service with required time delay not expired
   :id: REQ_SW_DIAG_SECURE_ACCESS_08
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_SoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a) Flash memory has to be erased or flash all image
                              b) Enter into extended session
                              c) Send invalid key 2 times then in 3rd attempt response is NRC 36 ( 7F 27 36)
                              d) NRC 37(7F 27 37) is expected when any request is send during this 10 seconds.
   :da_cfr_index: Low

   The SW shall reject any request send during 10 seconds delay with NRC 37(Required time delay not expired).

.. req-sw:: Secure access service for diagnostics
   :id: REQ_SW_DIAG_SECURE_ACCESS_09
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed by NJR5KOR-dev team
   :da_test_platform: BSW_SoL
   :da_safety_relevance: NO
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_cfr_index: Low
   :da_req_category: REQ
   :da_verification_criteria: a) Flash memory has to be erased or flash all image
                              b) Enter into extended session
                              c) Once delay timer is expired ,send valid key
                              d) Positive response is expected.
   :da_cfr_index: Low

   The SW shall send positive response for valid key send after delay timer is expired.
