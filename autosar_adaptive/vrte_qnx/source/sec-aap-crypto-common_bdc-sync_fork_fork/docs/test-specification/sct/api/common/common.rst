#############################
Component Tests for SC_CRYPTO
#############################

.. test_spec:: IOInterface
   :status: accepted
   :id: TS_SCT_IOInterface
   :links: TS_BT_IOInterface
   :tests: SC_CRYPTO

   The IOInterface component on the API side realizes CryptoProvider interface as defined by AUTOSAR (ara::crypto).
   These interfaces are already tested as part of the IOInterface binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.

.. test_spec:: CryptoObjectUid
   :status: accepted
   :id: TS_SCT_CryptoObjectUid
   :links: TS_BT_CryptoObjectUid
   :tests: SC_CRYPTO_CRYP, SC_CRYP_CRYPTOOBJECTUID, SC_CRYPTO

   The CryptoObjectUid component on the API side realizes the CryptoObjectUid asinterface defined by AUTOSAR (ara::crypto::CryptoObjectUid).
   These interfaces are already tested as part of the CryptoObjectUid binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.
