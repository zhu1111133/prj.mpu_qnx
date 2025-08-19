CryptoObjectUid
==================================

.. test_spec:: CryptoObjectUid
	:id: TS_BT_CryptoObjectUid
	:status: accepted
	:links: TC_SecuredKeyImport
	:tests: PUB_CRYPTOOBJECTUID, SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_10112, SWS_CRYPT_10113, SWS_CRYPT_10111, SWS_CRYPT_10114, SWS_CRYPT_10115, SWS_CRYPT_10102, SWS_CRYPT_10150, SWS_CRYPT_10151, SWS_CRYPT_10152, SWS_CRYPT_10153, SWS_CRYPT_10154, SWS_CRYPT_10155, SWS_CRYPT_19950, SWS_CRYPT_19954, SWS_CRYPT_19905

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class crypto_object_uid.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|	C1) unit_64_t = 0x01;
|       C2) unit_64_t = 0x02;
|       C3) String = "Crypto"
|       C4) CryptoErrc = kUsageViolation

**<QT-1 : CryptoObjectUid>**

| **<Objective>**
| Verify generation of crypto_object_uid.

| **<Summary>**
| Instantiate a crypto_object_uid, set a known Uuid and mVersionStamp.
| Verify correct execution against the expected results of all the crypto_object_uid`s methods and overlodead operators.

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Declare a ara::crypto::Uuid with mQwordLs = C1) and mQwordMs = C1)
      -  Valid Uuid created
      -
   *  -  [TS2]
      -  Declare a ara::crypto::CryptoObjectUid (empty one)
      -  Valid CryptoObjectUid  created
      -
   *  -  [TS3]
      -  Call IsNill() on the CryptoObjectUid from TS2
      -  True returned
      -  SWS_CRYPT_10114
   *  -  [TS4]
      -  Call SourceIsNil() on the CryptoObjectUid from TS2
      -  True returned
      -  SWS_CRYPT_10115
   *  -  [TS5]
      -  Initialize the CryptoObjectUid from TS2 with C1 and the Uuid from TS1 -> Hint : CryptoObjectUid.mVersionStamp = C1 CryptoObjectUid.mGeneratorUid = TS1;
      -  CryptoObjectUid is initialized with the specified values
      -  SWS_CRYPT_10102
   *  -  [TS6]
      -  Call IsNill() on the CryptoObjectUid from TS2
      -  False returned
      -  SWS_CRYPT_10114
   *  -  [TS7]
      -  Call SourceIsNil() on the CryptoObjectUid from TS2
      -  False returned
      -  SWS_CRYPT_10115
   *  -  [TS8]
      -  Declare another ara::crypto::Uuid with mQwordLs = C2) and mQwordMs = C2)
      -  Valid Uuid created
      -      
   *  -  [TS9]
      -  Declare a ara::crypto::CryptoObjectUid using C2 an the Uuid from TS8 -> CryptoObjectUid.mVersionStamp = C2 CryptoObjectUid.mGeneratorUid = TS8;
      -  Valid CryptoObjectUid  created
      -  SWS_CRYPT_10102
   *  -  [TS10]
      -  Call HasSameSourceAs() on the CryptoObjectUid from TS2 using as a parameter the CryptoObjectUid from TS9
      -  False returned
      -  SWS_CRYPT_10111
   *  -  [TS11]
      -  Declare a ara::crypto::CryptoObjectUid using C2 an the Uuid from TS1 -> CryptoObjectUid.mVersionStamp = C2 CryptoObjectUid.mGeneratorUid = TS1;
      -  Valid CryptoObjectUid  created
      -  SWS_CRYPT_10102
   *  -  [TS12]
      -  Call HasSameSourceAs() on the CryptoObjectUid from TS2 using as a parameter the CryptoObjectUid from TS11
      -  True returned
      -  SWS_CRYPT_10111     
   *  -  [TS13]
      -  Call HasEarlierVersionThan() on the CryptoObjectUid from TS2 using as a parameter the CryptoObjectUid from TS11
      -  True returned
      -  SWS_CRYPT_10112
   *  -  [TS14]
      -  Call HasLaterVersionThan() on the CryptoObjectUid from TS2 using as a parameter the CryptoObjectUid from TS11
      -  False returned
      -  SWS_CRYPT_10113
   *  -  [TS15]
      -  Use the operator == to compare the CryptoObjectUid from TS2 with the CryptoObjectUid from TS11
      -  False returned
      -  SWS_CRYPT_10150
   *  -  [TS16]
      -  Use the operator < to compare the CryptoObjectUid from TS2 with the CryptoObjectUid from TS11
      -  True returned
      -  SWS_CRYPT_10151    
   *  -  [TS17]
      -  Use the operator > to compare the CryptoObjectUid from TS2 with the CryptoObjectUid from TS11
      -  False returned
      -  SWS_CRYPT_10152     
   *  -  [TS18]
      -  Use the operator != to compare the CryptoObjectUid from TS2 with the CryptoObjectUid from TS11
      -  True returned
      -  SWS_CRYPT_10153
   *  -  [TS19]
      -  Use the operator <= to compare the CryptoObjectUid from TS2 with the CryptoObjectUid from TS11
      -  True returned
      -  SWS_CRYPT_10154   
   *  -  [TS20]
      -  Use the operator >= to compare the CryptoObjectUid from TS2 with the CryptoObjectUid from TS11
      -  False returned
      -  SWS_CRYPT_10155
   *  -  [TS21]
      -  Declare a CryptoErrorDomain and call Name() on it
      -  Valid string returned that matches C3
      -  SWS_CRYPT_19950
   *  -  [TS22]
      -  Throw an exception using the CryptoErrorDomain from TS21 and C4) -> hint : CryptoError::DomainThrowAsException(C4)
      -  Exception is thrown
      -  SWS_CRYPT_19954 
   *  -  [TS23]
      -  Declare a CryptoException using C4) 
      -  Valid CryptoException returned that contains the following error : CryptoErrc::kUsageViolation (hint : use CryptoException::Error())
      -  SWS_CRYPT_19905
   
