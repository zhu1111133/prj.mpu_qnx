Random Generator (RNG)
=======================

.. test_spec:: RandomNumberGenerator
	:id: TS_BT_RNG
   	:status: accepted
	:links: TC_SecuredKeyImport
	:tests: PUB_RANDOMGENERATORCTX, SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_00500, SWS_CRYPT_00506, SWS_CRYPT_20741, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_00501, SWS_CRYPT_00502, SWS_CRYPT_00503, SWS_CRYPT_00504, SWS_CRYPT_00505, SWS_CRYPT_00507, SWS_CRYPT_00508, SWS_CRYPT_22913, SWS_CRYPT_22914, SWS_CRYPT_22915, SWS_CRYPT_22900, SWS_CRYPT_22902, SWS_CRYPT_30098, SWS_CRYPT_40962, SWS_CRYPT_20723, SWS_CRYPT_23003, SWS_CRYPT_24800, SWS_CRYPT_20721

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class RandomGeneratorCtx.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated

| **<Configuration>**
|   C1) StringView = "RNG/LOCAL"
|   C2) StringView = "RNG/GLOBAL"
|   C3) std::uint32_t count = 100
|   C4) const std::vector<std::uint8_t> seed{0, 1, 2, 3, 4, 5, 6, 7, 8, 9}
|   C5)const std::vector<std::uint8_t> entropy{0, 1, 2, 3, 4, 5, 6, 7, 8, 9}
|   C6)const std::vector<std::uint8_t> empty_entropy{}
|   C7) CryptoAlgId = "AES_128"
|   C8) std::uint32_t countOverLimit = 66333
|   C9) int bytesToGenerate = 16

**<QT1_GenerateGlobalState>**

| **<Objective>**
| Verify random data generation.

| **<Summary>**
| Instantiate a global-state RandomGeneratorCtx, set a known key and generate random data.
| Verify if the generated errors are correctly implemented.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create RandomGeneratorCtx according to C2)
      -  Valid RandomGeneratorCtx returned
      -  SWS_CRYPT_00506, SWS_CRYPT_00501, SWS_CRYPT_20741, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_22900
   *  -  [TS2]
      -  Call Seed() with C4) on the context created at TS1
      -  Seed() shall return false
      -  SWS_CRYPT_00502
   *  -  [TS3]
      -  Generate a valid SecretSeed : cryptoProvider->GenerateSeed(with C7 and kAllowDataEncryption). At the moment we dont support AlgIDs that needs a valid secret seed and we dont know how a valid secret seed should be, for the moment we will use the above seed as a valid one(m_ActualKeySize != 0).
      -  Valid SecretSeed returned with m_ActualKeySize != 0
      -   SWS_CRYPT_40962, SWS_CRYPT_20723, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_23003, SWS_CRYPT_24800
   *  -  [TS4]
      -  Call Seed() with the secret seed from TS3 on the context created at TS1
      -  Seed() shall return false
      -  SWS_CRYPT_00502
   *  -  [TS5]
      -  Generate a valid SecretSeed : cryptoProvider->GenerateSeed(with C7 and kAllowRngInit). At the moment we dont support AlgIDs that needs a valid secret seed and we dont know how a valid secret seed should be, for the moment we will use the above seed as a valid one(m_ActualKeySize != 0).
      -  Valid SecretSeed returned with m_ActualKeySize != 0
      -   SWS_CRYPT_40962, SWS_CRYPT_20723, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_23003, SWS_CRYPT_24800
   *  -  [TS6]
      -  Call Seed() with the secret seed from TS5 on the context created at TS1
      -  Seed() shall return false
      -  SWS_CRYPT_00502, SWS_CRYPT_00503
   *  -  [TS7]
      -  Generate a symmetric key using AlgId from C7 and kAllowDataEncryption
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_24800
   *  -  [TS8]
      -  Set the SymmetricKey from TS7 on random generator context from TS1
      -  SetKey unsuccesful, should return false
      -  SWS_CRYPT_00502, SWS_CRYPT_00503, SWS_CRYPT_22913
   *  -  [TS9]
      -  Generate a symmetric key using AlgId from C7 and kAllowRngInit
      -  Valid SymmetricKey returned
      -  SWS_CRYPT_40962, SWS_CRYPT_20721, SWS_CRYPT_24800 
   *  -  [TS10]
      -  Set the SymmetricKey from TS9 on random generator context from TS1
      -  SetKey unsuccesful, should return false
      -  SWS_CRYPT_00502, SWS_CRYPT_22913
   *  -  [TS11]
      -  Call AddEntropy() with C6) on the context created at TS1
      -  AddEntropy() shall return false
      -  SWS_CRYPT_00502, SWS_CRYPT_22914
   *  -  [TS12]
      -  Call Generate() with C3) on the context created at TS1
      -  Generate() called successfully, no errors returned
      -  SWS_CRYPT_00507, SWS_CRYPT_22915
   *  -  [TS12]
      -  Call Generate() with C8) on the context created at TS1
      -  Generate() shall return kBusyResource
      -  SWS_CRYPT_00507, SWS_CRYPT_22915
   *  -  [TS12]
      -  Call GetExtensionService() on the context from TS1
      -  Valid unique pointer to the ExtensionService instance returned
      -  [SWS_CRYPT_22902]

**<QT2_GenerateLocalState>**

| **<Objective>**
| Verify random data generation.

| **<Summary>**
| Instantiate a local-state RandomGeneratorCtx, set a known key and generate random data.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create RandomGeneratorCtx according to C1)
      -  Valid RandomGeneratorCtx returned
      -  SWS_CRYPT_00500, SWS_CRYPT_00501, SWS_CRYPT_00505, SWS_CRYPT_20741, SWS_CRYPT_40970, SWS_CRYPT_20711, SWS_CRYPT_22900
   *  -  [TS2]
      -  Call Seed() with C4) on the context created at TS1
      -  Seed() shall return false -> kBusyResource on wolfssl
      -  
   *  -  [TS3]
      -  Call Generate() with C3) on the context created at TS1
      -  Generate() called successfully, no errors returned
      -  SWS_CRYPT_22915
   *  -  [TS4]
      -  Call Generate() with C8) on the context created at TS1
      -  Generate() shall return kUninitializedContext
      -  SWS_CRYPT_00508, SWS_CRYPT_22915

**<QT3_GenerateRandombytes>**

| **<Objective>**
| Verify random data generation.

| **<Summary>**
| Use GenerateRandomData() to generate random data.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Call GenerateRandomData() using C9 -> GenerateRandomData(C9)
      -  Valid random data generated
      -  SWS_CRYPT_30098
   *  -  [TS2]
      -  Get the size from the generated data from TS2 -> hint use size()
      -  The size from the generated data must be equal with C9
      -  SWS_CRYPT_30098
