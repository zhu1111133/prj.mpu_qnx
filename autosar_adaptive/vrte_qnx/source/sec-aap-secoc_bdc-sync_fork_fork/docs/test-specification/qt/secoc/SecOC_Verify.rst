
SecOC_Verify
=========================

.. test_spec:: SecOC_Verify
    :id: TS_BT_SecOC_Verify
    :status: accepted
    :tests:
        PRS_SECOC_00101,
        PRS_SECOC_00300,
        PRS_SECOC_00301,
        PRS_SECOC_00302,
        PRS_SECOC_00303,
        PRS_SECOC_00304,
        PRS_SECOC_00305,
        PRS_SECOC_00306,
        PRS_SECOC_EXT_00307_00001,
        PRS_SECOC_00308,
        PRS_SECOC_EXT_00309_00001,
        PRS_SECOC_00310,
        PRS_SECOC_00312,
        PRS_SECOC_00315,
        PRS_SECOC_00316,
        PRS_SECOC_EXT_00317_00001,
        PRS_SECOC_00500,
        SWS_CM_11272_impl,
        SWS_CM_11276_impl,
        SWS_CM_11287_impl,
        SWS_CM_11288_impl,
        SWS_CM_11280_impl,
        SWS_CM_11340_impl,
        SWS_CM_11342_impl,
        SWS_CM_11277_impl,
        PUB_SECOC,
        SB_LIB_RB_SECOC,
        SC_SECOC



    **Test Design**
        **Pre-requisites**
            1. Install the SecOC library into the target environment.
            2. Install the dependent packages - crypto-udsshm and wolfssl packages in the target environment
            3. Start crypto daemon daemon process (rb-phmd) from /opt/vrte/sec-aap-crypto/bin

        **Executing the tests**
            1. Place the qt_localReporter application in the target environment(/opt/vrte/sec-aap-crypto/data) 
            2. Run the test application, all the three tests are executed at kSecOcNoFreshnessAuth
            3. to get xml report - appned the command --gtest_output=xml:<result>.xml while executing the test application

    **Test case: WrongFreshnessValue**

    Test Steps
    ----------

    1. SecOCVerify object is constructed
    2. SecOCVerifyMessage API is called with msg containing incorrect freshness

        **Expected Result:**
        kSecOcFreshnessFailure is returned

    Application Output: ::

        ========================
        wrong freshness value
        Truncated Auth Length = 8
        Freshness ID = 0
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        SecOCVerifyMessage
        SecuredMsgCheck retCode = 0
        GetRxFreshness
        expected
        18 2D D0 66 B4 FB 04 BD
        actual
        FF
        wrong freshness value - Successful
        ========================

    **Test case: VerificationSuccess**

    Test Steps
    ----------

    1. SecOCVerify object is constructed
    2. SecOCVerifyMessage API is called with valid message

        **Expected Result:**
        kSecOcVerificationSuccess is returned

    Application Output: ::

        success
        Truncated Auth Length = 8
        Freshness ID = 0
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        SecOCVerifyMessage
        SecuredMsgCheck retCode = 0
        GetRxFreshness
        expected
        18 2D D0 66 B4 FB 04 BD
        actual
        BD
        INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
        Truncated Auth Length = 8
        Freshness ID = 0
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        success - Successful
        ========================

**Test case: VerificationSuccess_ImplicitCryptoProvider**

    Test Steps
    ----------

    1. SecOCVerify object is constructed. :ref:`KeySlot Machine` shall be used as KeySlot, the CryptoProvider is not defined.
    2. SecOCVerifyMessage API is called with valid message

        **Expected Result:**
        kSecOcVerificationSuccess is returned

    Application Output: ::

        success
        Truncated Auth Length = 8
        Freshness ID = 0
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        SecOCVerifyMessage
        SecuredMsgCheck retCode = 0
        GetRxFreshness
        expected
        18 2D D0 66 B4 FB 04 BD
        actual
        BD
        INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
        Truncated Auth Length = 8
        Freshness ID = 0
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        success - Successful
        ========================

    **Test case: WrongAuthenticator**

    Test Steps
    ----------

    1. SecOCVerify object is constructed 
    2. SecOCVerifyMessage API is called with wrong authenticator

        **Expected Result:**
        kSecOcVerificationFailure is returned

    Application Output: ::

        ========================
        Truncated Auth Length = 8
        Freshness ID = 0
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        SecOCVerifyMessage
        SecuredMsgCheck retCode = 0
        GetRxFreshness
        expected
        18 2D D0 66 B4 FB 04 BD
        actual
        BD
        INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
        wrong authenticator - Successful
        ========================

    **Test case: WrongKeySlot**

    Test Steps
    ----------

    1. SecOCVerify object is constructed with Wrong keyslot 

        **Expected Result:**
        SecOCVerify object fails bool check

    Application Output: ::

        ****************TC Start - Wrong Keyslot configuration****************
        INFO|1|CryptoProviderImpl.cpp:1311|initCryptoAlgo
        Failed to InstanceSpecifier::Create (key slot)
        Failed instance creation, release objects
        Wrong Keyslot - Successful
        ========================

    **Test case: WrongAlgorithm**

    Test Steps
    ----------

    1. SecOCVerify object is constructed with wrong algorithm 

        **Expected Result:**
        SecOCVerify object fails bool check

    Application Output: ::

        ****************TC Start - Wrong algorithm ****************
        wrong algo
        INFO|1|CryptoProviderImpl.cpp:1311|initCryptoAlgo
        Failed CreateMessageAuthCodeCtx
        Failed instance creation, release objects
        wrong algo - Successful
        ========================

    **Test case: WrongProvider**

    Test Steps
    ----------

    1. SecOCVerify object is constructed with wrong provider 

        **Expected Result:**
        SecOCVerify object fails bool check

    Application Output: ::

        ****************TC Start - Wrong Provider ****************
        ERROR|1|entry_point.cpp::LoadCryptoProvider:46|invalid instance specifier: HSM
        Failed to LoadCryptoProvider
        Failed instance creation, release objects
        Wrong provider - Successful
        ========================


    **Test case: WrongConfiguration**

    Test Steps
    ----------

    1. SecOCVerify object is constructed with wrong configuration 

        **Expected Result:**
        SecOCVerify object fails bool check

    Application Output: ::

        ****************TC Start - Wrong Configuration ****************
        ERROR|1|SecOCVerify.cpp::SecOCVerifyMessage:113|invalid configuration
        Failed to Verify
        Wrong Configuration - Successful
        ========================
        