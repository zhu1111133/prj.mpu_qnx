SecOC_SCT
================


.. test_spec:: SecOC_Authenticate
    :id: TS_SCT_SecOCAuthenticate
    :status: accepted
    :links: 
        TS_BT_SecOC_Authenticate
    :tests: 
        SC_SECOC

    Justification:

    The SecOC component on the API side realizes the public SecOC interfaces as defined by AUTOSAR.
    These interfaces are already tested as part of the SecOC binary tests, which are linked in the test spec.
    Thus a component test would be a duplication of the already existing binary tests.
    Instead of creating these duplicates, we re-use the existing binary tests.

    Test cases
    =============

    **Test case: Freshness value Not available**

    Linked to test case : FreshnessFailure

    **Test case: Invalid Crypto Provider**

    Linked to test case : InvalidProvider

    **Test case: Invalid Key slot**

    Linked to test case : InvalidKeySlot

    **Test case: SecOCAuth_TruncationON**

    Linked to test case : SecOCTruncationON

    **Test case: SecOCAuth_AuthTruncation**

    Linked to test case : AuthTruncation

    **Test case: SecOCAuth_TruncationOFF** 

    Linked to test case : TruncationOFF

    **Test case: SecOCAuth_AttemptCounterExceed**

    Linked to test case : AttemptCounterExceed

    **Test case: SecOCAuth_NoFreshness**

    Linked to test case : NoFreshness

    **Test case: SecOCAuth_NoFreshnessAuthTrunc**

    Linked to test case : NoFreshnessAuthTrunc

    **Test case: SecOCAuth_FreshnessTruncation**

    Linked to test case : FreshnessTruncation

    **Test case: SecOCAuth_InvalidInstance**

    Linked to test case : InvalidInstance

    **Test case: SecOCAuth_InvalidAlgorithm**

    Linked to test case : InvalidAlgorithm

    **Test case: SecOCAuth_InvalidDataId**

    Linked to test case: InvalidDataId

.. test_spec:: SecOC_Verify
    :id: TS_SCT_SecOC_Verify
    :status: accepted
    :links: 
        TS_BT_SecOC_Verify
    :tests:
        SC_SECOC


    Justification:
    The SecOC component on the API side realizes the public SecOC interfaces as defined by AUTOSAR.
    These interfaces are already tested as part of the SecOC binary tests, which are linked in the test spec.
    Thus a component test would be a duplication of the already existing binary tests.
    Instead of creating these duplicates, we re-use the existing binary tests.

    Test cases
    =======================

    **Test case:  SecOCVerify_WrongDataId**

    linked to test case : WrongDataId

    **Test case: SecOCVerify_WrongFreshnessValue**

    linked to test case : WrongFreshnessValue

    **Test case : SecOCVerify_VerificationSuccess**

    Linked to test case : VerificationSuccess

    **Test case : SecOCVerify_WrongAuthenticator**

    Linked to test case :  WrongAuthenticator

    **Test case : SecOCVerify_Success_DropTillNotice**

    Linked to test case : Success_DropTillNotice

    **Test case : SecOCVerify_Success_PassTillNotice**

    Linked to test case : Success_PassTillNotice

    **Test case : SecOCVerify_WrongKeySlot**

    Linked to test case : WrongKeySlot

    **Test case : SecOCVerify_WrongAlgorithm**

    Linked to test case : WrongAlgorithm

    **Test case : SecOCVerify_WrongProvider**

    Linked to test case : WrongProvider

    **Test case : SecOCVerify_Success_kSecOcOverridePassUntilLimit**

    Linked to test case : Success_kSecOcOverridePassUntilLimit

    **Test case : SecOCVerify_Success_kSecOcOverrideDropUntilLimit**

    Linked to test case : Success_kSecOcOverrideDropUntilLimit  

    **Test case : SecOCVerify_Success_kSecOcOverrideSkipUntilLimit**

    Linked to test case :  Success_kSecOcOverrideSkipUntilLimit

    **Test case : SeOCVerify_Success_kSecOcOverrideSkipUntilNotice**

    Linked to test case : Success_kSecOcOverrideSkipUntilNotice

    **Test case : SeOCVerify_Success_kSecOcOverrideCancel**   

    Linked to test case : Success_kSecOcOverrideCancel

    **Test case : SecOCVerify_Failure_kSecOcOverridePassUntilLimit**  

    Linked to test case : Failure_kSecOcOverridePassUntilLimit

    **Test case : SecOCVerify_Failure_kSecOcOverrideDropUntilLimit**

    Linked to test case : Failure_kSecOcOverrideDropUntilLimit

    **Test case : SecOCVerify_Failure_kSecOcOverrideSkipUntilLimit**  

    Linked to  test case :  Failure_kSecOcOverrideSkipUntilLimit 

    **Test case :  SecOCVerify_Failure_kSecOcOverrideSkipUntilNotice**   

    Linked to test case : Failure_kSecOcOverrideSkipUntilNotice    



.. test_spec:: SecOC_Failures
    :id: TS_SCT_SecOC_Failures
    :status: accepted
    :tests:
        SC_SECOC
    

    **<Configuration>**
    
    * Create an object unordered_map that will contains all the message data ID and it's related SecOCAuthenticator config.
    * Map size should be 3 messages configuration and it's related SecOC configuration for the Authenticator.
    * First message parameters shall be as follows: dataID= 0x0025, authInfoTxLength= 64, freshnessValID=0, freshnessValueLength= 64, freshnessValueTxLength= 8
    * Second message Parameters: dataID= 0x0026, authInfoTxLength= 64, freshnessValID=0, freshnessValueLength= 64, freshnessValueTxLength= 8
    * Third message Parameters: dataID= 0x0027, authInfoTxLength= 64, freshnessValID=0x0013, freshnessValueLength= 64, freshnessValueTxLength= 8
    * Set the AuthenticationBuildAttempts to be 3 and the verifyAttempts to be 10.
    * Create two objects one from AuthCfg type using the map configured above and AuthenticationBuildAttempts variable.
    * Create the other object  from VerifyCfg type using the map configured above, AuthenticationBuildAttempts and verifyAttempts variables.


    Test cases
    =================

    **Test case: SecOCAuthFVNotAvailable**

    -------------------------
    Test steps
    -------------------------

    1. SecOCAuthenticate object is created with the FVM dummy component and other Crypto mocks.
    2. Call the the method SecOCAuthenticateMessage and pass a dataID 0x0027 that is Causes the FVM to return kFVNotAvailable error state.

    **Expected Result:** kSecOcVerificationFailure is returned from SecOCAuthenticateMessage function.

    **Test case: SecOCVerifyFVNotAvailable**

    ------------------------
    Test steps
    ------------------------

    1. SecOCVerify object is created with the FVM dummy component and other crypto mocks.
    2. Call the method SecOCVerifyMessage and pass data ID 0x0027 that causes the FVM to return kFVNotAvailable.

    **Expected Result:** kSecOcVerificationFailure is returned from SecOCVerifyMessage function.

    **Test case: SecOCAuthLoadKSPReturnedNull**

    -----------------------
    Test steps
    -----------------------

    1. Call EXPECT_CALL function from gtest and make the function LoadKeyStorageProvider returns null pointer.
    2. Create SecOCCryptoCfg structure with the following parameters: "CMAC/AES-128", "", "aes128/symKey" by emitting the crypto provider.
    3. Create SecOCAuthenticate object using crypto mocks, FVM lib and defected SecOC configuration.
    4. Create a message with any content like {10, 20, 30}, make dataID equal to 0x0026 and defined the message length to be 128.
    5. Call SecOCAuthenticateMessage with authentic message to process normally and pass the authenticMsgLength parameter to be 10.

    **Expected Result:** kSecOcVerificationFailure is returned from SecOCAuthenticateMessage function.

    **Test case: SecOCVerifyLoadKSPNull**
    
    ---------------------
    Test steps
    ---------------------

    1. Call EXPECT_CALL function from gtest and make the function LoadKeyStorageProvider returns null pointer.
    2. Create SecOCCryptoCfg structure with the following parameters: "CMAC/AES-128", "", "aes128/symKey" by emitting the crypto provider.
    3. Create SecOCVerify object using crypto mocks and FVM lib and defected SecOC configuration.
    4. From Test_utils.hpp file, create a pointer to the message secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440 , set the message length Parameter to be th size of secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440 and dataID to be 0x0025.
    5. Call SecOCVerifyMessage with authentic message to process normally.

    **Expected Result:** kSecOcVerificationFailure is returned from SecOCVerifyMessage function.  

    
    **Test case: SecOCAuthLoadSymmetricFails**

    ----------------------
    Test steps
    ----------------------

    1. Call EXPECT_CALL function from gtest and make LoadSymmetricKey return error kUnsupported and to be called one time.
    2. Create SecOCCryptoCfg structure with the following parameters: {"CMAC/AES-128", "wolfssl", "aes128/symKey"}.
    3. Call EXPECT_CALL function from gtest and make LoadKeySlotMock return address of key slot object and to be called one time.
    4. Call EXPECT_CALL function from gtest and make LoadKeyStorageProvider return address of key storage provider object and to be called one time.
    5. Call EXPECT_CALL function from gtest and make LoadCryptoProvider return address of the crypto provider object and to be called one time.
    6. From KeySlotMock, Call EXPECT_CALL function from gtest and make openMock function return address of IOInterface and to be called one time.
    7. Create SecOCAuthenticate object using Crypto mocks, FVM lib and defined SecOC configuration.
    8. Create a message with any content like {10, 20, 30}, make dataID equal to 0x0026 and defined the message length to be 128.
    9. Call SecOCAuthenticateMessage with authentic message to process normally and pass the authenticMsgLength parameter to be 10.

    **Expected result:** kSecOcVerificationFailure is returned from SecOCAuthenticateMessage function.

    **Test case: SecOCVerifyLoadSymmetricFails**

    ----------------------
    Test steps
    ----------------------

    1. Call EXPECT_CALL function from gtest and make LoadSymmetricKey return error kUnsupported and to be called one time.
    2. Create SecOCCryptoCfg structure with the following parameters: {"CMAC/AES-128", "wolfssl", "aes128/symKey"}.
    3. Call EXPECT_CALL function from gtest and make LoadKeySlotMock return address of key slot object and to be called one time.
    4. Call EXPECT_CALL function from gtest and make LoadKeyStorageProvider return address of key storage provider object and to be called one time.
    5. Call EXPECT_CALL function from gtest and make LoadCryptoProvider return address of the crypto provider object and to be called one time.
    6. From KeySlotMock, Call EXPECT_CALL function from gtest and make openMock function return address of IOInterface and to be called one time.
    7. Create SecOCVerify object using Crypto mocks, FVM lib, defined SecOC configuration and overrideStatusWithDataId to be true.
    8. From Test_utils.hpp file, create a pointer to the message secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440 , set the message length Parameter to be th size of secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440 and dataID to be 0x0025.
    9. Call SecOCVerifyMessage with authentic message to process normally.

    **Expected result:** kSecOcVerificationFailure is returned from SecOCVerifyMessage function.

    **Test case: SecOCMsgAuthEmptyDigest**

    --------------------
    Test steps
    --------------------

    1. Create SecOCCryptoCfg structure with the following parameters: {"CMAC/AES-128", "wolfssl", "aes128/symKey"}.
    2. Call EXPECT_CALL function from gtest and make LoadKeySlotMock return address of key slot object and to be called one time.
    3. Call EXPECT_CALL function from gtest and make LoadKeyStorageProvider return address of key storage provider object and to be called one time.
    4. Call EXPECT_CALL function from gtest and make LoadCryptoProvider return address of the crypto provider object and to be called one time.
    5. From KeySlotMock, Call EXPECT_CALL function from gtest and make openMock function return address of IOInterface and to be called one time.
    6. Create object from AlgId from CryptoProvider namespace and don't initialize it.
    7. Call EXPECT_CALL function from gtest and make ConvertToAlgIdMock from CryptoProvider object return the AlgId object created above.
    8. Call EXPECT_CALL function from gtest and make CreateMessageAuthCodeCtxMock from CryptoProvider object return address of MessageAuthnCodeCtx and to be called once.
    9. Create Result class using void value without any initialization.
    10. Call EXPECT_CALL function from gtest and make SetKeyMock function to return the Result object created.
    11. Call EXPECT_CALL function from gtest and make StartMock function to return the Result object created.
    12. Call EXPECT_CALL function from gtest and make UpdateMock function to return the Result object created.
    13. Call EXPECT_CALL function from gtest and make FinishMock function to return address of signature object.
    14. Call EXPECT_CALL function from gtest and make GetDigest method from MessageAuthnCodeCtxMock returns empty signature or empty buffer.
    15. Create SecOCAuthenticate object using Crypto mocks, FVM lib and defined configuration.
    16. Create a message with any content like {10, 20, 30}, make dataID equal to 0x0026 and defined the message length to be 128.
    17. Call SecOCAuthenticateMessage with authentic message to process normally and pass the authenticMsgLength parameter to be 10.

    **Expected result:** Return value of SecOCAuthenticateMessage should be kSecOcVerificationFailure.

    **Test case: SecOCMsgVerifyEmptyDigest**

    ----------------------
    Test steps
    ----------------------

    1. Create SecOCCryptoCfg structure with the following parameters: {"CMAC/AES-128", "wolfssl", "aes128/symKey"}.
    2. Call EXPECT_CALL function from gtest and make LoadKeySlotMock return address of key slot object and to be called one time.
    3. Call EXPECT_CALL function from gtest and make LoadKeyStorageProvider return address of key storage provider object and to be called one time.
    4. Call EXPECT_CALL function from gtest and make LoadCryptoProvider return address of the crypto provider object and to be called one time.
    5. From KeySlotMock, Call EXPECT_CALL function from gtest and make openMock function return address of IOInterface and to be called one time.
    6. Create object from AlgId from CryptoProvider namespace and don't initialize it.
    7. Call EXPECT_CALL function from gtest and make ConvertToAlgIdMock from CryptoProvider object return the AlgId object created above.
    8. Call EXPECT_CALL function from gtest and make CreateMessageAuthCodeCtxMock from CryptoProvider object return address of MessageAuthnCodeCtx and to be called once.
    9. Create Result class using void value without any initialization.
    10. Call EXPECT_CALL function from gtest and make SetKeyMock function to return the Result object created.
    11. Call EXPECT_CALL function from gtest and make StartMock function to return the Result object created.
    12. Call EXPECT_CALL function from gtest and make UpdateMock function to return the Result object created.
    13. Call EXPECT_CALL function from gtest and make FinishMock function to return address of signature object.
    14. Call EXPECT_CALL function from gtest and make GetDigest method from MessageAuthnCodeCtxMock returns empty signature or empty buffer.
    15. Create SecOCVerify object using Crypto mocks, FVM lib and defined configuration.
    16. From Test_utils.hpp file, create a pointer to the message secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440 , set the message length Parameter to be th size of secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440 and dataID to be 0x0025.
    17. Call SecOCVerifyMessage with authentic message to process normally.


    **Expected result:** Return value of SecOCVerifyMessage should be kSecOcVerificationFailure.

    **Test case: SecOCMsgAuthIncompleteDigestSize**

    ----------------------
    Test steps
    ----------------------

    1. Create SecOCCryptoCfg structure with the following parameters: {"CMAC/AES-128", "wolfssl", "aes128/symKey"}.
    2. Call EXPECT_CALL function from gtest and make LoadKeySlotMock return address of key slot object and to be called one time.
    3. Call EXPECT_CALL function from gtest and make LoadKeyStorageProvider return address of key storage provider object and to be called one time.
    4. Call EXPECT_CALL function from gtest and make LoadCryptoProvider return address of the crypto provider object and to be called one time.
    5. From KeySlotMock, Call EXPECT_CALL function from gtest and make openMock function return address of IOInterface and to be called one time.
    6. Create object from AlgId from CryptoProvider namespace and don't initialize it.
    7. Call EXPECT_CALL function from gtest and make ConvertToAlgIdMock from CryptoProvider object return the AlgId object created above.
    8. Call EXPECT_CALL function from gtest and make CreateMessageAuthCodeCtxMock from CryptoProvider object return address of MessageAuthnCodeCtx and to be called once.
    9. Create Result class using void value without any initialization.
    10. Call EXPECT_CALL function from gtest and make SetKeyMock function to return the Result object created.
    11. Call EXPECT_CALL function from gtest and make StartMock function to return the Result object created.
    12. Call EXPECT_CALL function from gtest and make UpdateMock function to return the Result object created.
    13. Call EXPECT_CALL function from gtest and make FinishMock function to return address of signature object.
    14. Call EXPECT_CALL function from gtest and make GetDigest method from MessageAuthnCodeCtxMock returns a buffer with size less than the authentic message.
    15. Create SecOCAuthenticate object using Crypto mocks, FVM lib and defined configuration.
    16. Create a message with any content like {10, 20, 30}, make dataID equal to 0x0026 and defined the message length to be 128.
    17. Call SecOCAuthenticateMessage with authentic message to process normally and pass the authenticMsgLength parameter to be 10.


    **Expected result:** Return value of SecOCAuthenticateMessage should be kSecOcVerificationFailure.

    
    **Test case: SecOCMsgVerifyIncompleteDigestSize**

    -----------------------
    Test steps
    -----------------------

    1. Create SecOCCryptoCfg structure with the following parameters: {"CMAC/AES-128", "wolfssl", "aes128/symKey"}.
    2. Call EXPECT_CALL function from gtest and make LoadKeySlotMock return address of key slot object and to be called one time.
    3. Call EXPECT_CALL function from gtest and make LoadKeyStorageProvider return address of key storage provider object and to be called one time.
    4. Call EXPECT_CALL function from gtest and make LoadCryptoProvider return address of the crypto provider object and to be called one time.
    5. From KeySlotMock, Call EXPECT_CALL function from gtest and make openMock function return address of IOInterface and to be called one time.
    6. Create object from AlgId from CryptoProvider namespace and don't initialize it.
    7. Call EXPECT_CALL function from gtest and make ConvertToAlgIdMock from CryptoProvider object return the AlgId object created above.
    8. Call EXPECT_CALL function from gtest and make CreateMessageAuthCodeCtxMock from CryptoProvider object return address of MessageAuthnCodeCtx and to be called once.
    9. Create Result class using void value without any initialization.
    10. Call EXPECT_CALL function from gtest and make SetKeyMock function to return the Result object created.
    11. Call EXPECT_CALL function from gtest and make StartMock function to return the Result object created.
    12. Call EXPECT_CALL function from gtest and make UpdateMock function to return the Result object created.
    13. Call EXPECT_CALL function from gtest and make FinishMock function to return address of signature object.
    14. Call EXPECT_CALL function from gtest and make GetDigest method from MessageAuthnCodeCtxMock returns a buffer with size less than the authentic message.
    15. Create SecOCVerify object using Crypto mocks, FVM lib and defined configuration.
    16. From Test_utils.hpp file, create a pointer to the message secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440 , set the message length Parameter to be th size of secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440 and dataID to be 0x0025.
    17. Call SecOCVerifyMessage with authentic message to process normally.


    **Expected result:** Return value of SecOCVerifyMessage should be kSecOcVerificationFailure.


    **Test case: SecOCAuthMacCtxFail**

    ----------------------
    Test steps
    ----------------------
    1. Create SecOCCryptoCfg structure with the following parameters: {"CMAC/AES-128", "wolfssl", "aes128/symKey"}.
    2. Call EXPECT_CALL function from gtest and make LoadKeySlotMock return address of key slot object and to be called one time.
    3. Call EXPECT_CALL function from gtest and make LoadKeyStorageProvider return address of key storage provider object and to be called one time.
    4. Call EXPECT_CALL function from gtest and make LoadCryptoProvider return address of the crypto provider object and to be called one time.
    5. From KeySlotMock, Call EXPECT_CALL function from gtest and make openMock function return address of IOInterface and to be called one time.
    6. Create object from AlgId from CryptoProvider namespace and don't initialize it.
    7. Call EXPECT_CALL function from gtest and make ConvertToAlgIdMock from CryptoProvider object return the AlgId object created above.
    8. Call EXPECT_CALL function from gtest and make CreateMessageAuthCodeCtxMock from CryptoProvider object return error  using the following:  ara::core::Result<MessageAuthnCodeCtx::Uptr>::FromError(CryptoErrc::kUnsupported).
    9. Create SecOCAuthenticate object using Crypto mocks, FVM lib and defined configuration.
    10. Create a message with any content like {10, 20, 30}, make dataID equal to 0x0026 and defined the message length to be 128.
    11. Call SecOCAuthenticateMessage with authentic message to process normally and pass the authenticMsgLength parameter to be 10.

    **Expected result:** Return value of SecOCAuthenticateMessage should be kSecOcVerificationFailure.


    **Test case: SecOCVerifyMacCtxFail**

    -----------------------
    Test steps
    -----------------------
    1. Create SecOCCryptoCfg structure with the following parameters: {"CMAC/AES-128", "wolfssl", "aes128/symKey"}.
    2. Call EXPECT_CALL function from gtest and make LoadKeySlotMock return address of key slot object and to be called one time.
    3. Call EXPECT_CALL function from gtest and make LoadKeyStorageProvider return address of key storage provider object and to be called one time.
    4. Call EXPECT_CALL function from gtest and make LoadCryptoProvider return address of the crypto provider object and to be called one time.
    5. From KeySlotMock, Call EXPECT_CALL function from gtest and make openMock function return address of IOInterface and to be called one time.
    6. Create object from AlgId from CryptoProvider namespace and don't initialize it.
    7. Call EXPECT_CALL function from gtest and make ConvertToAlgIdMock from CryptoProvider object return the AlgId object created above.
    8. Call EXPECT_CALL function from gtest and make CreateMessageAuthCodeCtxMock from CryptoProvider object return error  using the following: ara::core::Result<MessageAuthnCodeCtx::Uptr>::FromError(CryptoErrc::kUnsupported).
    9. Create SecOCVerify object using Crypto mocks, FVM lib and defined configuration.
    10. From Test_utils.hpp file, create a pointer to the message secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440 , set the message length Parameter to be th size of secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440 and dataID to be 0x0025.
    11. Call SecOCVerifyMessage with authentic message to process normally.

    **Expected result:** Return value of SecOCVerifyMessage should be kSecOcVerificationFailure.