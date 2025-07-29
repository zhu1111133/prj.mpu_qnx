Hashing
=======

.. test_spec:: Hashing
	:id: TS_BT_Hashing
	:status: accepted
	:tests:  PUB_HASHFUNCTIONCTX, SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_00908, SWS_CRYPT_21118, SWS_CRYPT_00903, SWS_CRYPT_00905, SWS_CRYPT_00909, SWS_CRYPT_21112, SWS_CRYPT_00910, SWS_CRYPT_21115, SWS_CRYPT_00907, SWS_CRYPT_21116, SWS_CRYPT_00919, SWS_CRYPT_19951, SWS_CRYPT_19953, SWS_CRYPT_19900, SWS_CRYPT_19902, SWS_CRYPT_21100, SWS_CRYPT_00906, SWS_CRYPT_00902, SWS_CRYPT_21113, SWS_CRYPT_21102, SWS_CRYPT_21110, SWS_CRYPT_21111, SWS_CRYPT_21114, SWS_CRYPT_03910, SWS_CRYPT_EXT_00030, SWS_CRYPT_EXT_00025

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class HashFunctionCtx.

| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running
| 	2) CryptoProvider instantiated

| **<Configuration>**
|	C1) CryptoAlgId = "SHA-256"
|	C2) ReadOnlyMemRegion = 0x 00010203 04050607 0809A0B0 C0D0E0F0
|	C3) ReadOnlyMemRegion = 0x 00010203 04050607 0809A0B0 C0D0E0A1
|	C4) Expected hash = 0x 6b29310f 532b080d 8bac6365 0a5d047e 7390e7ae ac2bd99b 1f0ffd4a f8421eff
|	C5) Expected hash with offset = 0x 6b29310f 532b080d 8bac6365 0a5d047e 7390e7ae ac2bd99b 1f0ffd4a f8421e
|	C6) Offset = 1
|	C7) ReadOnlyMemRegion EmptyIV = {}
|	C8) ReadOnlyMemRegion IV = { 0x01 }
|	C9) CryptoAlgId = "AES-128"
|	C10) AllowedUsageFlags = kAllowDataEncryption
|  C11) ReadOnlyMemRegion = 00010203040506
|  C12) :ref:`KeyData-55`
|  C13) const std::uint8_t kC9 = 0xf0
|  C14) Expected hash = 0x 6b29310f

**<QT_1 : HashFunctionCtx - Error handling for Start>**

| **<Objective>**
| Verify Start's error handling.

| **<Summary>**
| Instantiate a HashFunctionCtx and initialize the context with the provided IV calling Start.
| Verify if the generated errors by calling Start() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create HashFunctionCtx according to C1)
      -  Valid HashFunctionCtx returned
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21100
   *  -  [TS2]
      -  Start without an IV -> Start HashFunctionCtx from TS2 -> Start()
      -  Current hash value cleared and no errors are returned -> HasCtx.GetDigestService().IsStarted() must be true
      -  SWS_CRYPT_00908, SWS_CRYPT_21118, SWS_CRYPT_00903, SWS_CRYPT_21102
   *  -  [TS3]
      -  Start with an empty IV -> Start HashFunctionCtx from TS2 with C7 -> Start(C7)
      -  Current hash value cleared and no errors are returned. HashCtx.GetDigestService().IsStarted() must be true
      -  SWS_CRYPT_00908, SWS_CRYPT_21110, SWS_CRYPT_00903, SWS_CRYPT_21102
   *  -  [TS4]
      -  Start with an IV -> Start HashFunctionCtx from TS2 with C8 -> Start(C8)
      -  kUnsupported returned (For SHA AlgIds the iv must be empty)
      -  SWS_CRYPT_00908, SWS_CRYPT_21110, SWS_CRYPT_00903, SWS_CRYPT_19951, SWS_CRYPT_19953, SWS_CRYPT_19900, SWS_CRYPT_19902
   *  -  [TS5]
      -  Generate a valid SecretSeed according to C9 and C10 cryptoProvider->GenerateSeed(C9, C10)
      -  Valid SecretSeed returned
      -  SWS_CRYPT_40962, SWS_CRYPT_20723
   *  -  [TS6]
      -  Start with an IV(SecretSeed) using the SecredSeed from test step 5 -> Start HashFunctionCtx -> Start(TS5)
      -  Start shall return  kUnsupported
      -  SWS_CRYPT_00908, SWS_CRYPT_21111, SWS_CRYPT_19951, SWS_CRYPT_19953, SWS_CRYPT_19900, SWS_CRYPT_19902

**<QT_2 : HashFunctionCtx - Error handling for Update>**

| **<Objective>**
| Verify Update's error handling.

| **<Summary>**
| Instantiate a HashFunctionCtx and update the hash value calculation with new data.
| Verify if the generated errors by calling Update() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create HashFunctionCtx according to C1)
      -  Valid HashFunctionCtx returned
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21100
   *  -  [TS2]
      -  Update HashFunctionCtx from TS1 using C2 -> Update(ReadOnlyMemRegion)
      -  Update shall return kProcessingNotStarted
      -  SWS_CRYPT_00905, SWS_CRYPT_00909, SWS_CRYPT_21113, SWS_CRYPT_19951, SWS_CRYPT_19953, SWS_CRYPT_19900, SWS_CRYPT_19902
   *  -  [TS3]
      -  Update HashFunctionCtx from TS1 using C6 -> Update(std::uint8_t in)
      -  Update shall return kProcessingNotStarted
      -  SWS_CRYPT_00905, SWS_CRYPT_00909, SWS_CRYPT_21114, SWS_CRYPT_19951, SWS_CRYPT_19953, SWS_CRYPT_19900, SWS_CRYPT_19902
   *  -  [TS4]
      -  Update HashFunctionCtx from TS1 using C9 -> Update(RestrictedUseObject)
      -  Update shall return kProcessingNotStarted
      -  SWS_CRYPT_00905, SWS_CRYPT_00909, SWS_CRYPT_21112, SWS_CRYPT_19951, SWS_CRYPT_19953, SWS_CRYPT_19900, SWS_CRYPT_19902
   *  -  [TS5]
      -  Start HashFunctionCtx from TS1 without an IV
      -  Current hash value cleared and no errors are returned HasCtx.GetDigestService().IsStarted() must be true
      -  SWS_CRYPT_00908, SWS_CRYPT_21118, SWS_CRYPT_21102
   *  -  [TS6]
      -  Update HashFunctionCtx from TS1 using C2
      -  Update called succesfully
      -  SWS_CRYPT_00905, SWS_CRYPT_00909, SWS_CRYPT_21113
   *  -  [TS7]
      -  Update HashFunctionCtx from TS1 using C3
      -  Update called succesfully
      -  SWS_CRYPT_00905, SWS_CRYPT_00909, SWS_CRYPT_21113

**<QT_3 : HashFunctionCtx - Error handling for Finish>**

| **<Objective>**
| Verify Finish's error handling.

| **<Summary>**
| Instantiate a HashFunctionCtx and finalize the hash value calculation.
| Verify if the generated errors by calling Finish() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create HashFunctionCtx according to C1)
      -  Valid HashFunctionCtx returned
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21100
   *  -  [TS2]
      -  Call both Finish methods on HashFunctionCtx from TS1 without Start()
      -  Finish shall return kProcessingNotStarted
      -  SWS_CRYPT_00910, SWS_CRYPT_21115, SWS_CRYPT_00906, SWS_CRYPT_00919, SWS_CRYPT_19951, SWS_CRYPT_19953, SWS_CRYPT_19900, SWS_CRYPT_19902
   *  -  [TS3]
      -  Start HashFunctionCtx from TS1 without an IV
      -  Current hash value cleared and no errors are returned. HashCtx.GetDigestService().IsStarted() must be true
      -  SWS_CRYPT_00908, SWS_CRYPT_21118, SWS_CRYPT_21102
   *  -  [TS4]
      -  Call both Finish methods on HashFunctionCtx from TS1 without Update()
      -  Finish shall return kInvalidUsageOrder
      -  SWS_CRYPT_00910, SWS_CRYPT_21115, SWS_CRYPT_00906, SWS_CRYPT_00919, SWS_CRYPT_19951, SWS_CRYPT_19953, SWS_CRYPT_19900, SWS_CRYPT_19902
   *  -  [TS5]
      -  Update HashFunctionCtx from TS1 using C2
      -  Update called succesfully
      -  SWS_CRYPT_00905, SWS_CRYPT_00909, SWS_CRYPT_21113
   *  -  [TS6]
      -  Call both Finish methods on HashFunctionCtx from TS1
      -  Verify returned digest matches C4
      -  SWS_CRYPT_00910, SWS_CRYPT_21115

**<QT_4 : HashFunctionCtx - Error handling for GetDigest>**

| **<Objective>**
| Verify GetDigest's error handling.

| **<Summary>**
| Instantiate a HashFunctionCtx and retrive the hash value.
| Verify if the generated errors by calling GetDigest() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create HashFunctionCtx according to C1
      -  Valid HashFunctionCtx returned
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21100
   *  -  [TS2]
      -  Start HashFunctionCtx from TS1 without an IV
      -  Current hash value cleared and no errors are returned HasCtx.GetDigestService().IsStarted() must be true
      -  SWS_CRYPT_00908, SWS_CRYPT_21118, SWS_CRYPT_21102
   *  -  [TS3]
      -  Update HashFunctionCtx from TS1 using C2
      -  Update called succesfully
      -  SWS_CRYPT_00905, SWS_CRYPT_00909, SWS_CRYPT_21113
   *  -  [TS4]
      -  Call both GetDigest methods on HashFunctionCtx from TS1
      -  GetDigest shall return kProcessingNotStarted
      -  SWS_CRYPT_00907, SWS_CRYPT_21116
   *  -  [TS5]
      -  Finalize the hash value calculation ->  HashFunctionCtx::Finish()
      -  Finish called succesfully
      -  SWS_CRYPT_00910, SWS_CRYPT_21115
   *  -  [TS6]
      -  Call both GetDigest methods on HashFunctionCtx from TS1
      -  Verify returned digest matches C4
      -  SWS_CRYPT_00907, SWS_CRYPT_21116
   *  -  [TS7]
      -  Call both GetDigest methods on HashFunctionCtx from TS1 with offset from C6
      -  Verify returned digest matches C5
      -  SWS_CRYPT_00907, SWS_CRYPT_21116
   *  -  [TS8]
      -  Call both GetDigest methods on HashFunctionCtx from TS1 with offset bigger than digest size
      -  Empty digest(i.e. size=0) returned
      -  SWS_CRYPT_00907, SWS_CRYPT_21116

**<QT_5 : HashFunctionCtx - Simple Use Case>**

| **<Objective>**
| Verify the generation of hash value.

| **<Summary>**
| Instantiate a HashFunctionCtx and generate a hash value on a known message.
| Verify correct execution against the expected hash value.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create HashFunctionCtx according to C1)
      -  Valid HashFunctionCtx returned
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_00902, SWS_CRYPT_21100
   *  -  [TS2]
      -  Start HashFunctionCtx from TS1 without an IV
      -  Current hash value cleared and no errors are returned HasCtx.GetDigestService().IsStarted() must be true
      -  SWS_CRYPT_00908, SWS_CRYPT_21118, SWS_CRYPT_21102
   *  -  [TS3]
      -  Call Update on HashFunctionCtx from TS1 with ReadOnlyMemRegion from C11
      -  Update called succesfully
      -  SWS_CRYPT_00905, SWS_CRYPT_21113, SWS_CRYPT_00909
   *  -  [TS4]
      -  Import and instantiate a SecredSeed according to C12)
      -  Valid SecredSeed returned
      -  SWS_CRYPT_40962
   *  -  [TS5]
      -  Call Update() with the RestrictedUseObject from TS4 -> HashFunctionCtx::UpdateAssociatedData(TS4)
      -  No errors, Update called succesfully
      -  SWS_CRYPT_00905, SWS_CRYPT_21112, SWS_CRYPT_00909
   *  -  [TS6]
      -  Call Update on HashFunctionCtx from TS1 with std::uint8 from C13
      -  Update called succesfully
      -  SWS_CRYPT_00905, SWS_CRYPT_21114, SWS_CRYPT_00909
   *  -  [TS7]
      -  Finalize the hash value calculation ->  HashFunctionCtx::Finish()
      -  Verify returned byte-vector matches C4)
      -  SWS_CRYPT_00910, SWS_CRYPT_21115, SWS_CRYPT_00906
   *  -  [TS8]
      -  Call Start again to verify if the current hash value will be cleared
      -  Current hash value cleared and no errors are returned HasCtx.GetDigestService().IsStarted() must be true
      -  SWS_CRYPT_00908, SWS_CRYPT_21118, SWS_CRYPT_00903, SWS_CRYPT_21102

**<QT_6 : HashFunctionCtx - Single Shot Use Case>**

| **<Objective>**
| Verify the generation of hash value and error handling with Single shot.

| **<Summary>**
| Instantiate a HashFunctionCtx and generate a hash value on a known message.
| Verify correct execution against the expected hash value and
| Verify if the generated errors by calling Hash() are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create HashFunctionCtx according to C1
      -  Valid HashFunctionCtx returned
      -  SWS_CRYPT_00901, SWS_CRYPT_20747, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_21100
   *  -  [TS2]
      -  Call Hash method on HashFunctionCtx from TS1 using C2
      -  Verify returned digest matches C4
      -
   *  -  [TS3]
      -  Call Hash method on HashFunctionCtx from TS1 using C2 with truncation from C6
      -  Verify returned digest matches C14
      -
   *  -  [TS4]
      -  Call Hash method on HashFunctionCtx from TS1 using C2 with truncation bigger than digest size
      -  kInsufficientCapacity returned
      -
   *  -  [TS5]
      -  Call Hash method on HashFunctionCtx from TS1 using C2 with an IV (C8)
      -  kUnsupported returned (For SHA AlgIds the iv must be empty)
      -
