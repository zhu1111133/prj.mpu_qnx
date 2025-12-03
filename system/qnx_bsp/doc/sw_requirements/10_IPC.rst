.. _10_IPC:

10. IPC
=========================

The following chapter describes all requirements for `IPC`.

.. req-sw:: IPC Configuration - Public Instance 0
   :id: REQ_SW_QNXBSP_IPC_01
   :da_general_comment: This requirement is provided as a draft version and shall be updated after reviewing them with relevant stakeholders.
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Verification through code review.
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ

   Instance 0 shall be configured with IPCF HAL and the parameters as below:

   - **User Component**: NetCom
   - **Channel Number**: 8
   - **Buffer Number**: 8
   - **Buffer Size**: 8192 (8KB)
   - **Mailbox**: &mailbox0
   - **Receive MailboxID**: 0
   - **Send MailboxID**: 16
   - **Local Control Address**: 0x40600000
   - **Remote Control Address**: 0x40600A00
   - **Control Size (Per Side)**: 0xA00
   - **Local Data Address**: 0x40700000
   - **Remote Data Address**: 0x40780000
   - **Data Size (Per Side)**: 0x80000

.. req-sw:: IPC Configuration - Public Instance 4
   :id: REQ_SW_QNXBSP_IPC_02
   :da_general_comment: This requirement is provided as a draft version and shall be updated after reviewing them with relevant stakeholders.
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Verification through code review.
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ

   Instance 4 shall be configured with IPCF HAL and the parameters as below:

   - **User Component**: VRTE
   - **Channel Number**: 8
   - **Buffer Number**: 8
   - **Buffer Size**: 4096 (4KB)
   - **Mailbox**: &mailbox0
   - **Receive MailboxID**: 4
   - **Send MailboxID**: 20
   - **Local Control Address**: 0x40605000
   - **Remote Control Address**: 0x40605A00
   - **Control Size (Per Side)**: 0xA00
   - **Local Data Address**: 0x40B00000
   - **Remote Data Address**: 0x40B80000
   - **Data Size (Per Side)**: 0x80000
