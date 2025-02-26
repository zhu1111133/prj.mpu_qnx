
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
        PRS_SECOC_00307,
        PRS_SECOC_00308,
        PRS_SECOC_00309,
        PRS_SECOC_00310,
        PRS_SECOC_00312,
        PRS_SECOC_00315,
        PRS_SECOC_00316,
        PRS_SECOC_00317,
        PRS_SECOC_00500,
        SWS_CM_11272_impl,
        SWS_CM_11276_impl,
        SWS_CM_11287_impl,
        SWS_CM_11289_impl,
        SWS_CM_11280_impl,
        SWS_CM_11282_impl,
        SWS_CM_11283_impl,
        SWS_CM_11284_impl,
        SWS_CM_11285_impl,
        SWS_CM_11340_impl,
        SWS_CM_11342_impl,
        SWS_CM_11277_impl,
        SWS_CM_11279_impl,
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

    **Test case: WrongDataId**

    Test Steps
    ----------

    1. SecOCVerify object is constructed with data Id not part of configuration
    2. SecOCVerifyStatusOverride API is called

        **Expected Result:**
        kSecOcVerificationFailure is returned

    Application Output: ::

        ========================
        wrong dataid SecOCVerifyStatusOverride
        SecOCVerifyStatusOverride
        mSecOCOverrideStatusWithDataId is true, but  valueId not found40
        wrong dataid SecOCVerifyStatusOverride - Successful
        ========================

    **Test case: WrongFreshnessValue**

    Test Steps
    ----------

    1. SecOCVerify object is constructed
    2. SecOCVerifyMessage API is called with msg containing incorrect freshness

        **Expected Result:**
        kSecOcVerificationSuccess is returned

    Application Output: ::

        ========================
        wrong freshness value
        Data ID Found for message= 37
        Truncated Auth Length = 8
        Freshness ID = 0
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        SecOCVerifyMessage
        dataId = 37
        SecuredMsgCheck retCode = 0
        SecOCUpdateOverrideStatus
        SecOCUpdateOverrideStatus
        update the override status for valueId 37
        SecOCUpdateOverrideStatus retCode = 0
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
        kSecOcVerificationFailure is returned

    Application Output: ::

        success
        Data ID Found for message= 37
        Truncated Auth Length = 8
        Freshness ID = 0
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        SecOCVerifyMessage
        dataId = 37
        SecuredMsgCheck retCode = 0
        SecOCUpdateOverrideStatus
        SecOCUpdateOverrideStatus
        update the override status for valueId 37
        SecOCUpdateOverrideStatus retCode = 0
        GetRxFreshness
        expected
        18 2D D0 66 B4 FB 04 BD
        actual
        BD
        INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
        Data ID Found for message= 37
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
        Data ID Found for message= 37
        Truncated Auth Length = 8
        Freshness ID = 0
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        SecOCVerifyMessage
        dataId = 37
        SecuredMsgCheck retCode = 0
        SecOCUpdateOverrideStatus
        SecOCUpdateOverrideStatus
        update the override status for valueId 37
        SecOCUpdateOverrideStatus retCode = 0
        GetRxFreshness
        expected
        18 2D D0 66 B4 FB 04 BD
        actual
        BD
        INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
        wrong authenticator - Successful
        ========================

    **Test case: Success_DropTillNotice**

    Test Steps
    ----------

    1. SecOCVerify object is constructedwhere both authentication and freshness value are not truncated 
    2: SecOCVerifyStatusOverride is called with kSecOcOverrideDropUntilNotice
    2. SecOCVerifyMessage API is called

        **Expected Result:**
        kSecOcVerificationSuccess is returned

    Application Output: ::

        success - drop till notice - success
        Data ID Found for message= 37
        Truncated Auth Length = 8
        Freshness ID = 0
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        SecOCVerifyMessage
        dataId = 37
        SecuredMsgCheck retCode = 0
        SecOCUpdateOverrideStatus
        SecOCUpdateOverrideStatus
        update the override status for valueId 37
        SecOCUpdateOverrideStatus retCode = 0
        GetRxFreshness
        expected
        18 2D D0 66 B4 FB 04 BD
        actual
        BD
        INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
        SecOCVerifyStatusOverride
        set/update override behavior for valueId 37
        Data ID Found for message= 37
        Truncated Auth Length = 8
        Freshness ID = 0
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        SecOCVerifyMessage
        dataId = 37
        SecuredMsgCheck retCode = 0
        SecOCUpdateOverrideStatus
        SecOCUpdateOverrideStatus
        update the override status for valueId 37
        SecOCUpdateOverrideStatus retCode = 4
        SecOCVerifyStatusOverride
        set/update override behavior for valueId 37
        Data ID Found for message= 37
        Truncated Auth Length = 8
        Freshness ID = 0
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        SecOCVerifyMessage
        dataId = 37
        SecuredMsgCheck retCode = 0
        SecOCUpdateOverrideStatus
        SecOCUpdateOverrideStatus
        update the override status for valueId 37
        SecOCUpdateOverrideStatus retCode = 0
        GetRxFreshness
        expected
        18 2D D0 66 B4 FB 04 BD
        actual
        BD
        INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
        success - drop till notice - success - Successful
        ========================

    **Test case: Success_PassTillNotice**

    Test Steps
    ----------

    1. SecOCVerify object in constructed
    2. SecOCVerifyStatusOverride is called with kSecOcOverridePassUntilNotice
    3. SecOCVerifyMessage API is called

        **Expected Result:**
        kSecOcVerificationSuccess is returned

    Application Output: ::

        ========================
        Data ID Found for message= 37
        Truncated Auth Length = 8
        Freshness ID = 0
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        SecOCVerifyMessage
        dataId = 37
        SecuredMsgCheck retCode = 0
        SecOCUpdateOverrideStatus
        SecOCUpdateOverrideStatus
        update the override status for valueId 37
        SecOCUpdateOverrideStatus retCode = 0
        GetRxFreshness
        expected
        18 2D D0 66 B4 FB 04 BD
        actual
        BD
        INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
        SecOCVerifyStatusOverride
        set/update override behavior for valueId 37
        Data ID Found for message= 37
        Truncated Auth Length = 8
        Freshness ID = 0
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        SecOCVerifyMessage
        dataId = 37
        SecuredMsgCheck retCode = 0
        SecOCUpdateOverrideStatus
        SecOCUpdateOverrideStatus
        update the override status for valueId 37
        SecOCUpdateOverrideStatus retCode = 5
        GetRxFreshness
        expected
        18 2D D0 66 B4 FB 04 BD
        actual
        BD
        INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
        SecOCVerifyStatusOverride
        set/update override behavior for valueId 37
        Data ID Found for message= 37
        Truncated Auth Length = 8
        Freshness ID = 0
        Total Freshness Length = 8
        Truncated Freshness Length = 1
        SecOCVerifyMessage
        dataId = 37
        SecuredMsgCheck retCode = 0
        SecOCUpdateOverrideStatus
        SecOCUpdateOverrideStatus
        update the override status for valueId 37
        SecOCUpdateOverrideStatus retCode = 0
        GetRxFreshness
        expected
        18 2D D0 66 B4 FB 04 BD
        actual
        BD
        INFO|1|MessageAuthnCodeCtxImpl.cpp:86|IV not required for CMAC
        INFO|1|MessageAuthnCodeCtxImpl.cpp:395|out->size() = 16
        success - pass till notice - success - Successful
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

    **Test case: Success_kSecOcOverridePassUntilLimit**

    Test Steps
    ----------

    1. SecOCVerify object is constructed
	2. SecOCVerifyStatusOverride API is called with kSecOcOverridePassUntilLimit
    3. SecOCVerifyMessage API is called with valid message

        **Expected Result:**
        kSecOcVerificationSuccess is returned

    Application Output: ::
		[ RUN      ] SecOC_Verify.Success_kSecOcOverridePassUntilLimit
		SecOCVerifyStatusOverride
		set/update override behavior for valueId 37
		Data ID Found for message= 37
		Truncated Auth Length = 8
		Freshness ID = 0
		Total Freshness Length = 8
		Truncated Freshness Length = 1
		SecOCVerifyMessage
		dataId = 37
		SecuredMsgCheck retCode = 0
		SecOCUpdateOverrideStatus
		SecOCUpdateOverrideStatus 
		update the override status for valueId 37
		SecOCUpdateOverrideStatus retCode = 5
		GetRxFreshness
		expected
		18 2D D0 66 B4 FB 04 BD 
		actual
		BD 
		INFO|1|/__w/29/s/source/crypto_api/src/MessageAuthnCodeCtxImpl.cpp:85|IV not required for CMAC
		INFO|1|/__w/29/s/source/crypto_api/src/MessageAuthnCodeCtxImpl.cpp:391|out->size() = 16
		[       OK ] SecOC_Verify.Success_kSecOcOverridePassUntilLimit (651 ms)

		
	**Test case: Success_kSecOcOverrideDropUntilLimit**

    Test Steps
    ----------

    1. SecOCVerify object is constructed
	2. SecOCVerifyStatusOverride API is called with kSecOcOverrideDropUntilLimit
    3. SecOCVerifyMessage API is called with valid message

        **Expected Result:**
        kSecOcNoVerification  is returned

    Application Output: ::

		[ RUN      ] SecOC_Verify.Success_kSecOcOverrideDropUntilLimit
		SecOCVerifyStatusOverride
		set/update override behavior for valueId 37
		Data ID Found for message= 37
		Truncated Auth Length = 8
		Freshness ID = 0
		Total Freshness Length = 8
		Truncated Freshness Length = 1
		SecOCVerifyMessage
		dataId = 37
		SecuredMsgCheck retCode = 0
		SecOCUpdateOverrideStatus
		SecOCUpdateOverrideStatus 
		update the override status for valueId 37
		SecOCUpdateOverrideStatus retCode = 4
		[       OK ] SecOC_Verify.Success_kSecOcOverrideDropUntilLimit (571 ms)


    **Test case: Success_kSecOcOverrideSkipUntilLimit**

    Test Steps
    ----------


    1. SecOCVerify object is constructed
	2. SecOCVerifyStatusOverride API is called with kSecOcOverrideSkipUntilLimit
    3. SecOCVerifyMessage API is called with valid message
	
        **Expected Result:**
        kSecOcNoVerification is returned

    Application Output: ::
		[ RUN      ] SecOC_Verify.Success_kSecOcOverrideSkipUntilLimit
		SecOCVerifyStatusOverride
		set/update override behavior for valueId 37
		Data ID Found for message= 37
		Truncated Auth Length = 8
		Freshness ID = 0
		Total Freshness Length = 8
		Truncated Freshness Length = 1
		SecOCVerifyMessage
		dataId = 37
		SecuredMsgCheck retCode = 0
		SecOCUpdateOverrideStatus
		SecOCUpdateOverrideStatus 
		update the override status for valueId 37
		SecOCUpdateOverrideStatus retCode = 4
		[       OK ] SecOC_Verify.Success_kSecOcOverrideSkipUntilLimit (520 ms)

		
	**Test case: Success_kSecOcOverrideSkipUntilNotice**

    Test Steps
    ----------


    1. SecOCVerify object is constructed
	2. SecOCVerifyStatusOverride API is called with kSecOcOverrideSkipUntilNotice
    3. SecOCVerifyMessage API is called with valid message
	
        **Expected Result:**
        kSecOcNoVerification is returned

    Application Output: ::
		[ RUN      ] SecOC_Verify.Success_kSecOcOverrideSkipUntilNotice
		SecOCVerifyStatusOverride
		set/update override behavior for valueId 37
		Data ID Found for message= 37
		Truncated Auth Length = 8
		Freshness ID = 0
		Total Freshness Length = 8
		Truncated Freshness Length = 1
		SecOCVerifyMessage
		dataId = 37
		SecuredMsgCheck retCode = 0
		SecOCUpdateOverrideStatus
		SecOCUpdateOverrideStatus 
		update the override status for valueId 37
		SecOCUpdateOverrideStatus retCode = 4
		[       OK ] SecOC_Verify.Success_kSecOcOverrideSkipUntilNotice (501 ms)

    **Test case: Success_kSecOcOverrideCancel**

    Test Steps
    ----------

    1. SecOCVerify object is constructed
	2. SecOCVerifyStatusOverride API is called with kSecOcOverrideSkipUntilNotice
    3. SecOCVerifyStatusOverride API is called with kSecOcOverrideCancel
    4. SecOCVerifyMessage API is called with valid message

        **Expected Result:**
        kSecOcVerificationSuccess is returned

    Application Output: ::

		[ RUN      ] SecOC_Verify.Success_kSecOcOverrideCancel
		SecOCVerifyStatusOverride
		set/update override behavior for valueId 37
		SecOCVerifyStatusOverride
		set/update override behavior for valueId 37
		Data ID Found for message= 37
		Truncated Auth Length = 8
		Freshness ID = 0
		Total Freshness Length = 8
		Truncated Freshness Length = 1
		SecOCVerifyMessage
		dataId = 37
		SecuredMsgCheck retCode = 0
		SecOCUpdateOverrideStatus
		SecOCUpdateOverrideStatus 
		update the override status for valueId 37
		SecOCUpdateOverrideStatus retCode = 0
		GetRxFreshness
		expected
		18 2D D0 66 B4 FB 04 BD 
		actual
		BD 
		INFO|1|/__w/29/s/source/crypto_api/src/MessageAuthnCodeCtxImpl.cpp:85|IV not required for CMAC
		INFO|1|/__w/29/s/source/crypto_api/src/MessageAuthnCodeCtxImpl.cpp:391|out->size() = 16
		[       OK ] SecOC_Verify.Success_kSecOcOverrideCancel (555 ms)

		
	**Test case: Failure_kSecOcOverridePassUntilLimit**

    Test Steps
    ----------


    1. SecOCVerify object is constructed with data Id not part of configuration
	2. SecOCVerifyStatusOverride API is called with kSecOcOverridePassUntilLimit
    3. SecOCVerifyMessage API is called with valid message
	
	
        **Expected Result:**
        kSecOcVerificationFailureOverwritten is returned

    Application Output: ::
		[ RUN      ] SecOC_Verify.Failure_kSecOcOverridePassUntilLimit
		SecOCVerifyStatusOverride
		set/update override behavior for valueId 37
		Data ID Found for message= 37
		Truncated Auth Length = 8
		Freshness ID = 0
		Total Freshness Length = 8
		Truncated Freshness Length = 1
		SecOCVerifyMessage
		dataId = 37
		SecuredMsgCheck retCode = 0
		SecOCUpdateOverrideStatus
		SecOCUpdateOverrideStatus 
		update the override status for valueId 37
		SecOCUpdateOverrideStatus retCode = 5
		GetRxFreshness
		expected
		18 2D D0 66 B4 FB 04 BD 
		actual
		BD 
		INFO|1|/__w/29/s/source/crypto_api/src/MessageAuthnCodeCtxImpl.cpp:85|IV not required for CMAC
		INFO|1|/__w/29/s/source/crypto_api/src/MessageAuthnCodeCtxImpl.cpp:391|out->size() = 16
		 [SecOCVerify][SecOCVerifyMessage] failure ! 
		 [SecOCVerify][SecOCVerifyMessage] failure overwritten 
		[       OK ] SecOC_Verify.Failure_kSecOcOverridePassUntilLimit (690 ms)



	**Test case: Failure_kSecOcOverrideDropUntilLimit**

    Test Steps
    ----------


    1. SecOCVerify object is constructed with data Id not part of configuration
	2. SecOCVerifyStatusOverride API is called with kSecOcOverrideDropUntilLimit
    3. SecOCVerifyMessage API is called with valid message
	
        **Expected Result:**
        kSecOcVerificationFailure is returned

    
    Application Output: ::
		[ RUN      ] SecOC_Verify.Failure_kSecOcOverrideDropUntilLimit
		SecOCVerifyStatusOverride
		set/update override behavior for valueId 37
		Data ID Found for message= 37
		Truncated Auth Length = 8
		Freshness ID = 0
		Total Freshness Length = 8
		Truncated Freshness Length = 1
		SecOCVerifyMessage
		dataId = 37
		SecuredMsgCheck retCode = 0
		SecOCUpdateOverrideStatus
		SecOCUpdateOverrideStatus 
		update the override status for valueId 37
		SecOCUpdateOverrideStatus retCode = 4
		[       OK ] SecOC_Verify.Failure_kSecOcOverrideDropUntilLimit (457 ms)


		
	**Test case: Failure_kSecOcOverrideSkipUntilLimit**

    Test Steps
    ----------


    1. SecOCVerify object is constructed with data Id not part of configuration
	2. SecOCVerifyStatusOverride API is called with kSecOcOverrideSkipUntilLimit
    3. SecOCVerifyMessage API is called with valid message
	
        **Expected Result:**
        kSecOcVerificationFailure is returned

 
    Application Output: ::
		[ RUN      ] SecOC_Verify.Failure_kSecOcOverrideSkipUntilLimit
		SecOCVerifyStatusOverride
		set/update override behavior for valueId 37
		Data ID Found for message= 37
		Truncated Auth Length = 8
		Freshness ID = 0
		Total Freshness Length = 8
		Truncated Freshness Length = 1
		SecOCVerifyMessage
		dataId = 37
		SecuredMsgCheck retCode = 0
		SecOCUpdateOverrideStatus
		SecOCUpdateOverrideStatus 
		update the override status for valueId 37
		SecOCUpdateOverrideStatus retCode = 4
		[       OK ] SecOC_Verify.Failure_kSecOcOverrideSkipUntilLimit (506 ms)

		
	**Test case: Failure_kSecOcOverrideSkipUntilNotice**

    Test Steps
    ----------


    1. SecOCVerify object is constructed with data Id not part of configuration
	2. SecOCVerifyStatusOverride API is called with kSecOcOverrideSkipUntilNotice
    3. SecOCVerifyMessage API is called with valid message
	
        **Expected Result:**
        kSecOcVerificationFailure is returned

    Application Output: ::

		[ RUN      ] SecOC_Verify.Failure_kSecOcOverrideSkipUntilNotice
		SecOCVerifyStatusOverride
		set/update override behavior for valueId 37
		Data ID Found for message= 37
		Truncated Auth Length = 8
		Freshness ID = 0
		Total Freshness Length = 8
		Truncated Freshness Length = 1
		SecOCVerifyMessage
		dataId = 37
		SecuredMsgCheck retCode = 0
		SecOCUpdateOverrideStatus
		SecOCUpdateOverrideStatus 
		update the override status for valueId 37
		SecOCUpdateOverrideStatus retCode = 4
		[       OK ] SecOC_Verify.Failure_kSecOcOverrideSkipUntilNotice
