
SecOC_CompleteFlow
=========================

.. test_spec:: SecOC_CompleteFlow
   :id: TS_BT_SecOC_CompleteFlow
   :status: accepted
   :tests: 
      SB_LIB_RB_SECOC,
      PRS_SECOC_00315,
      PRS_SECOC_00316,
      PRS_SECOC_00320        

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running

| **<Configuration>**
|  C1) :ref:`Complete Flow QT1 Config`
|  C2) :ref:`Complete Flow QT1 Message`
|  C3) :ref:`Complete Flow QT1 Expected Secured Message`
|  C4) :ref:`Complete Flow QT2 Config`
|  C5) :ref:`Complete Flow QT2 Message`
|  C6) :ref:`Complete Flow QT2 Expected Secured Message`
|  C7) :ref:`Complete Flow QT3 Config`
|  C8) :ref:`Complete Flow QT3 Message`
|  C9) :ref:`Complete Flow QT3 Expected Secured Message`
|  C10) :ref:`KeySlot Machine`

**<QT-1 : Complete SecOC flow with 64 Bit FV and Truncation to 8 Bit>**

| **<Objective>**
| Verify the complete SecOC flow from message generation to message verification with 64 Bit FV and no Truncation to 8 Bit.

| **<Summary>**
|  Generate a secured message via SecOCAuthenticateMessage
|  Validate the secured message as per expected output
|  Verify the message via SecOCVerifyMessage

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Construct a SecOCAuthenticate object with C1
      -  Successful construction
      -  -
   *  -  [TS2]
      -  Call SecOCAuthenticateMessage passing C2
      -  Shall return kSecOcVerificationSuccess
      -  PRS_SecOc_00316
   *  -  [TS3]
      -  Call SecOCGetAuthenticationLen with the DataId of C1
      -  Shall mathc the size of C2
      -  -
   *  -  [TS4]
      -  Compare the generated message with C3
      -  Both shall be identical
      -  PRS_SecOc_00316
   *  -  [TS5]
      -  Construct a SecOCVerify object with C1
      -  Successful construction
      -  -
   *  -  [TS6]
      -  Call SecOCVerifyMessage with the generated message and the DataId of C1
      -  Shall return kSecOcVerificationSuccess
      -  PRS_SECOC_00315, PRS_SECOC_00320

**<QT-2 : Complete SecOC flow with 64 Bit FV and no Truncation>**

| **<Objective>**
| Verify the complete SecOC flow from message generation to message verification with 64 Bit FV and no Truncation.

| **<Summary>**
|  Generate a secured message via SecOCAuthenticateMessage
|  Validate the secured message as per expected output
|  Verify the message via SecOCVerifyMessage

| **<Execution>**
|  Repeat all test steps of QT1, replacing C1 with C4, C2 with C5 and C3 with C6

**<QT-3 : Complete SecOC flow with 8 Bit FV and no Truncation>**

| **<Objective>**
| Verify the complete SecOC flow from message generation to message verification with 8 Bit FV and no Truncation.

| **<Summary>**
|  Generate a secured message via SecOCAuthenticateMessage
|  Validate the secured message as per expected output
|  Verify the message via SecOCVerifyMessage

| **<Execution>**
|  Repeat all test steps of QT1, replacing C1 with C7, C2 with C8 and C3 with C9

**<QT-4 : Complete SecOC flow with Implicit CryptoProvider>**

| **<Objective>**
| This QT follows QT-3, but the CryptoProvider is loaded from the KeySlot directly, without the need to explicitly spcify it.

| **<Summary>**
|  Generate a secured message via SecOCAuthenticateMessage
|  Validate the secured message as per expected output
|  Verify the message via SecOCVerifyMessage

| **<Execution>**
|  Repeat all test steps of QT1, replacing C1 with C7, C2 with C8 and C3 with C9. Use C10 as KeySlot InstanceSpecifier
