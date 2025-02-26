KeyStorageProvider_MultiCryptoProvider_DynLoading
=================================================

.. test_spec:: DaemonKeyStorageProvider
   :id: TS_BT_KeyStorage_MultiCryptoProvider_DynLoading
   :status: accepted
   :links: TS_SCT_DAEMON_KEYS_KEYSTORAGEPROVIDER
   :tests: SB_EXE_CRYPTO_DAEMON

   While the platform does allow the dynamic loading of a CryptoProvider, such a CryptoProvider will
   be only implemented by and in the project area. An end-to-end BT using such a real dynamically
   loaded CryptoProvider in the platform scope is thus not possible. Instead, the dynamic loading
   feature related to the KeyStorageProvider is tested via the linked SCT, which is testing the
   KeyStorageProvider implementation till the interface to the dynamically loaded CryptoProvider.
