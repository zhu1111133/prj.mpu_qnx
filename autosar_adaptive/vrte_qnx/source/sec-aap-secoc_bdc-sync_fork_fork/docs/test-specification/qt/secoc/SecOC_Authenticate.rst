
SecOC_Authenticate
=========================

.. test_spec:: SecOC_Authenticate
    :id: TS_BT_SecOC_Authenticate
    :status: accepted
    :tests:
        PRS_SECOC_00101,
        PRS_SECOC_00200,
        PRS_SECOC_00201,
        PRS_SECOC_00202,
        PRS_SECOC_00203,
        PRS_SECOC_00204,
        PRS_SECOC_00205,
        PRS_SECOC_00206,
        PRS_SECOC_00207,
        PRS_SECOC_00208,
        PRS_SECOC_00209,
        PRS_SECOC_00210,
        PRS_SECOC_00211,
        PRS_SECOC_00217,
        SWS_CM_11272_impl,
        SWS_CM_11274_impl,
        SWS_CM_11275_impl,
        SWS_CM_11287_impl,
        SWS_CM_11289_impl,
        SWS_CM_11280_impl,
        SWS_CM_11340_impl,
        SWS_CM_11342_impl,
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


    Test cases
    =============
   
    **Test case: SecOCTruncationON**

    ----------
    Test Steps
    ----------

    1. SecOCAuthenticate object in constructed where both authentication and freshness value is truncated 
    2. SecOCAuthenticateMessage API is called

        **Expected Result:**
        kSecOcVerificationSuccess is returned
    
    Application Output: ::

            ****************TC Start - kSecOcTruncationON****************
            Data ID Found for message= 25
            Truncated Auth Length = 8
            Freshness ID = 12
            Total Freshness Length = 8
            Truncated Freshness Length = 1
            GetTxFreshness
            18 2D D0 66 B4 FB 04 BD
            recoverable error
            GetTxFreshness
            18 2D D0 66 B4 FB 04 BD
            recoverable error
            GetTxFreshness
            18 2D D0 66 B4 FB 04 BD
            freshnessBuffer
            18 2D D0 66 B4 FB 04 BD
            SecOCGenerateMAC
            INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
            INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
            CreateSecuredMsg
            Data ID Found for message= 37
            Truncated Auth Length = 8
            Freshness ID = 18
            Total Freshness Length = 8
            Truncated Freshness Length = 1
            Generated Secured message is as expected
            Data ID Found for message= 37
            Truncated Auth Length = 8
            Freshness ID = 18
            Total Freshness Length = 8
            Truncated Freshness Length = 1
            AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 BD 3D C0 DB 03 DA 3D C5 56
            ****************TC End - kSecOcTruncationON****************
   
    **Test case: SecOCTruncationON_ImplicitCryptoProvider**

    ----------
    Test Steps
    ----------

    1. SecOCAuthenticate object in constructed where both authentication and freshness value is truncated. :ref:`KeySlot Machine` shall be used as KeySlot, the CryptoProvider is not defined.
    2. SecOCAuthenticateMessage API is called

        **Expected Result:**
        kSecOcVerificationSuccess is returned
    
    Application Output: ::

            ****************TC Start - kSecOcTruncationON_ImplicitCryptoProvider****************
            Data ID Found for message= 25
            Truncated Auth Length = 8
            Freshness ID = 12
            Total Freshness Length = 8
            Truncated Freshness Length = 1
            GetTxFreshness
            18 2D D0 66 B4 FB 04 BD
            recoverable error
            GetTxFreshness
            18 2D D0 66 B4 FB 04 BD
            recoverable error
            GetTxFreshness
            18 2D D0 66 B4 FB 04 BD
            freshnessBuffer
            18 2D D0 66 B4 FB 04 BD
            SecOCGenerateMAC
            INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
            INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
            CreateSecuredMsg
            Data ID Found for message= 37
            Truncated Auth Length = 8
            Freshness ID = 18
            Total Freshness Length = 8
            Truncated Freshness Length = 1
            Generated Secured message is as expected
            Data ID Found for message= 37
            Truncated Auth Length = 8
            Freshness ID = 18
            Total Freshness Length = 8
            Truncated Freshness Length = 1
            AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 BD 3D C0 DB 03 DA 3D C5 56
            ****************TC End - kSecOcTruncationON_ImplicitCryptoProvider****************

    **Test case: FreshnessFailure**

    ----------
    Test Steps
    ----------

    1. SecOCAuthenticate object in constructed with FVM ID which returns non-recoverable error 
    2. SecOCAuthenticateMessage API is called

        **Expected Result:**
        kSecOcVerificationFailure is returned

    Application Output: ::

        ****************TC Start - SecOcFreshnessFailure****************
        Data ID Found for message= 38
        Truncated Auth Length = 8
        Freshness ID = 17
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        GetTxFreshness
        18 2D D0 66 B4 FB 04 BD
        non recoverable error
        Error in MAC calculation

        ****************TC End - SecOcFreshnessFailure****************
   
    **Test case: AuthTruncation**
    
    ----------
    Test Steps
    ----------

    1. SecOCAuthenticate object in constructed where both authentication is truncated 
    2. SecOCAuthenticateMessage API is called

        **Expected Result:**
        kSecOcVerificationSuccess is returned

    Application Output: ::

        ***********kSecOcAuthTruncation**************
        Data ID Found for message= 43798
        Truncated Auth Length = 10
        Freshness ID = 10
        Total Freshness Length = 8
        Truncated Freshness Length = 0
        GetTxFreshness
        18 2D D0 66 B4 FB 04 BD
        freshnessBuffer
        18 2D D0 66 B4 FB 04 BD
        SecOCGenerateMAC
        INFO|1|MessageAuthnCodeCtxImpl:86|IV not required for CMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
        CreateSecuredMsg
        Data ID Found for message= 43798
        Truncated Auth Length = 10
        Freshness ID = 10
        Total Freshness Length = 8
        Truncated Freshness Length = 0
        Generated Secured message is as expected
        AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 18 2D D0 66 B4 FB 04 BD DB 17 03 4E 78 13 A5 54 84 E0
        ****************TC End - kSecOcAuthTruncation****************
    
    **Test case: TruncationOFF**

    ----------
    Test Steps
    ----------

    1. SecOCAuthenticate object in constructed where both authentication and freshness value are nottruncated 
    2. SecOCAuthenticateMessage API is called

        **Expected Result:**
        kSecOcVerificationSuccess is returned

    Application Output: ::

        *********TC Start - kSecOcTruncationOFF********
        Data ID Found for message= 43799
        Truncated Auth Length = 0
        Freshness ID = 10
        Total Freshness Length = 8
        Truncated Freshness Length = 0
        GetTxFreshness
        18 2D D0 66 B4 FB 04 BD
        freshnessBuffer
        18 2D D0 66 B4 FB 04 BD
        SecOCGenerateMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
        CreateSecuredMsg
        Data ID Found for message= 43799
        Truncated Auth Length = 0
        Freshness ID = 10
        Total Freshness Length = 8
        Truncated Freshness Length = 0
        Data ID Found for message= 43799
        Truncated Auth Length = 0
        Freshness ID = 10
        Total Freshness Length = 8
        Truncated Freshness Length = 0
        Generated Secured message is as expected
        AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 18 2D D0 66 B4 FB 04 BD 28 5B CE 96 67 A4 1A C5 E4 DC 1B 60 56 3F 93 3F
        *********TC End - kSecOcTruncationOFF********

    **Test case: AttemptCounterExceed**

    ----------
    Test Steps
    ----------

    1. SecOCAuthenticate object in constructed with FVM ID which keeps on returning non-recoverable error and attempt counter is exceeded
    2. SecOCAuthenticateMessage API is called

        **Expected Result:**
        kSecOcVerificationFailure is returned

    Application Output: ::

        ****************TC Start - SecOcAttemptCounterExceed****************
        Data ID Found for message= 39
        Truncated Auth Length = 8
        Freshness ID = 19
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        GetTxFreshness
        18 2D D0 66 B4 FB 04 BD
        recoverable error
        GetTxFreshness
        18 2D D0 66 B4 FB 04 BD
        recoverable error
        GetTxFreshness
        18 2D D0 66 B4 FB 04 BD
        recoverable error
        Error in MAC calculation

        ****************TC End - SecOcAttemptCounterExceed****************
  
    **Test case: NoFreshness**

    ----------
    Test Steps
    ----------

    1. SecOCAuthenticate object in constructed no freshness value is provided 
    2. SecOCAuthenticateMessage API is called

        **Expected Result:**
        kSecOcVerificationSuccess is returned

    Application Output: ::

        ****************TC Start - kSecOcNoFreshnessAuth****************
        Data ID Found for message= 130
        Truncated Auth Length = 0
        Freshness ID = 10
        Total Freshness Length = 0
        Truncated Freshness Length = 0
        GetTxFreshness
        18 2D D0 66 B4 FB 04 BD
        freshnessBuffer

        SecOCGenerateMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
        CreateSecuredMsg
        Data ID Found for message= 130
        Truncated Auth Length = 0
        Freshness ID = 10
        Total Freshness Length = 0
        Truncated Freshness Length = 0
        Data ID Found for message= 130
        Truncated Auth Length = 0
        Freshness ID = 10
        Total Freshness Length = 0
        Truncated Freshness Length = 0
        Generated Secured message is as expected

        AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 E8 21 64 A0 3A 0F 7C 1C 04 72 63 11 A3 D3 A5 B0
        ****************TC End - kSecOcNoFreshnessAuth****************
   
    **Test case:NoFreshnessAuthTrunc**

    ----------
    Test Steps
    ----------

    1. SecOCAuthenticate object in constructed where authentication is truncated and no freshness value is provided
    2. SecOCAuthenticateMessage API is called

        **Expected Result:**
        kSecOcVerificationSuccess is returned

    Application Output: ::

        ****************TC Start - kSecOcNoFreshnessAuthTrunc****************
        Data ID Found for message= 43800
        Truncated Auth Length = 6
        Freshness ID = 10
        Total Freshness Length = 0
        Truncated Freshness Length = 0
        GetTxFreshness
        18 2D D0 66 B4 FB 04 BD
        freshnessBuffer

        SecOCGenerateMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
        CreateSecuredMsg
        Data ID Found for message= 43800
        Truncated Auth Length = 6
        Freshness ID = 10
        Total Freshness Length = 0
        Truncated Freshness Length = 0
        Generated Secured message is as expected
        AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 ED 8E F6 95 12 A5
        ****************TC End - kSecOcNoFreshnessAuthTrunc****************
    
    **Test case: FreshnessTruncation**

    ----------
    Test Steps
    ----------

    1. SecOCAuthenticate object in constructed where only freshness value is truncated 
    2. SecOCAuthenticateMessage API is called

        **Expected Result:**
        kSecOcVerificationSuccess is returned

    Application Output: ::

        ****************TC Start - kSecOcFreshnessTruncation****************
        Data ID Found for message= 43801
        Truncated Auth Length = 0
        Freshness ID = 10
        Total Freshness Length = 8
        Truncated Freshness Length = 5
        GetTxFreshness
        18 2D D0 66 B4 FB 04 BD
        freshnessBuffer
        18 2D D0 66 B4 FB 04 BD
        SecOCGenerateMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
        CreateSecuredMsg
        Data ID Found for message= 43801
        Truncated Auth Length = 0
        Freshness ID = 10
        Total Freshness Length = 8
        Truncated Freshness Length = 5
        Generated Secured message is as expected
        AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 C9 AB 16 34 D7 61 FE E8 66 B4 FB 04 BD FD 4F 4F D7 B8 AD 87 F0 DC 19 12 72 30 1D E8 BA
        ****************TC End - kSecOcFreshnessTruncation****************
   
    **Test case: InvalidInstance**

    ----------
    Test Steps
    ----------

    1. SecOCAuthenticate object in constructed with invalid length 

        **Expected Result:**
        SecOCAuthenticate object fails bool check

    Application Output: ::

        *********Test case for checking Invalid Instance of SecOCAuthenticate********
        INFO|1|CryptoProviderImpl.cpp:1311|initCryptoAlgo
        INFO|1|CryptoProviderImpl.cpp:1438|createConnection() reqId=CreateMacCtx
        SecOCAuthenticate Constructor Called....

        ********Success - Invalid Instance of SecOCAuthenticate***********
    
    **Test case: InvalidKeySlot**

    ----------
    Test Steps
    ----------

    1. SecOCAuthenticate object in constructed with invalid keyslot 

        **Expected Result:**
        SecOCAuthenticate object fails bool check

    Application Output: ::

        ****************TC Start - Invalid Keyslot configuration****************
        INFO|1|CryptoProviderImpl.cpp:1311|initCryptoAlgo
        Failed to InstanceSpecifier::Create (key slot)
        Failed instance creation, release objects
        SecOCAuthenticate Constructor Called....
        Invalid Keyslot - Successful
        ========================

    **Test case: InvalidAlgorithm**

    ----------
    Test Steps
    ----------

    1. SecOCAuthenticate object in constructed with wrong algorithm 

        **Expected Result:**
        SecOCAuthenticate object fails bool check

    Application Output: ::

        ****************TC Start - Invalid algorithm ****************
        Invalid algo
        INFO|1|CryptoProviderImpl.cpp:1311|initCryptoAlgo
        Failed CreateMessageAuthCodeCtx
        Failed instance creation, release objects
        SecOCAuthenticate Constructor Called....
        Invalid algo - Successful
        ========================
   
    **Test case: InvalidProvider**

    ----------
    Test Steps
    ----------

    1. SecOCAuthenticate object in constructed with Invalid provider 

        **Expected Result:**
        SecOCAuthenticate object fails bool check

    Application Output: ::

        ****************TC Start - Invalid Provider ****************
        ERROR|1|entry_point.cpp::LoadCryptoProvider:46|invalid instance specifier: HSM
        Failed to LoadCryptoProvider
        Failed instance creation, release objects
        SecOCAuthenticate Constructor Called....
        Invalid provider - Successful
        ========================

    **Test case: AuthenticateBuildCounter**

    ----------
    Test Steps
    ----------

    1. SecOCAuthenticate object in AuthenticateBuildCounter to check number of build attempts

        **Expected Result:**
        kSecOcVerificationSuccess is returned

    Application Output: ::

        ****************TC Start - AuthenticateBuildCounter ****************
        SecOCAuthenticate Constructor Called....
        Checks for build attempts
        ERROR|1|SecOCAuthenticate.cpp::SecOCAuthenticateMessage:220|SecOc build Attempt Counter exceeded
        Authenticate BuildCounter - Successful
        ========================