.. _10_IPC:

10. IPC
=========================

The following chapter describes all requirements for `IPC`.

.. req-sw:: IPC Instance 0
   :id: REQ_SW_QNXBSP_IPC_01
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :derives: CB_840782
   :da_verification_criteria: Verification through code review
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Instance 0 shall be configured with IPCF HAL and the parameters as below:
   
   1. User Component: NetCom
   
   2. Channel Number: 8
   
   3. Buffer Number: 8
   
   4. Buffer Size: 8192 (8KB)
   
   5. Mailbox: &mailbox0
   
   6. Receive MailboxID: 0
   
   7. Send MailboxID: 16
   
   8. Local Control Address: 0x40600000
   
   9. Remote Control Address: 0x40600A00
   
   10. Control Size (Per Side): 0xA00
   
   11. Local Data Address: 0x40700000
   
   12. Remote Data Address: 0x40780000
   
   13. Data Size (Per Side): 0x80000

.. req-sw:: IPC Instance 4
   :id: REQ_SW_QNXBSP_IPC_02
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :derives: CB_840786
   :da_verification_criteria: Verification through code review
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Instance 4 shall be configured with IPCF HAL and the parameters as below:
   
   1. User Component: VRTE
   
   2. Channel Number: 8
   
   3. Buffer Number: 8
   
   4. Buffer Size: 4096 (4KB)
   
   5. Mailbox: &mailbox0
   
   6. Receive MailboxID: 4
   
   7. Send MailboxID: 20
   
   8. Local Control Address: 0x40605000
   
   9. Remote Control Address: 0x40605A00
   
   10. Control Size (Per Side): 0xA00
   
   11. Local Data Address: 0x40B00000
   
   12. Remote Data Address: 0x40B80000
   
   13. Data Size (Per Side): 0x80000
