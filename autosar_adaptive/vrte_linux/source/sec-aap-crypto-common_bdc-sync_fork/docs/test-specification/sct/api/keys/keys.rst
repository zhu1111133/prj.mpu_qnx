##############################################
Component Tests for SC_Crypto_Keys in Lib Side
##############################################

*********************
Keys
*********************

.. test_spec:: KeyStorageProvider
   :status: accepted
   :id: TS_SCT_CRYPTO_KEYS_KSP
   :links: TS_BT_KeyStorageProvider, TC_KEYS_ImportData,TC_FLATCFG_KEYSTORE,KeyStorageProviderImpl_UT_report
   :tests: SC_CRYPTO_KEYS,SC_KEYS_KEYSTORAGEPROVIDERIMPL

   The Keys component on the API side realizes the public Keys interfaces as defined by AUTOSAR (ara::crypto::keys).
   These interfaces are already tested as part of the Keys binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.

                                                                        
.. test_spec:: KeySlot
   :status: accepted
   :id: TS_SCT_CRYPTO_KEYS_KEYSLOT
   :links: TS_BT_KeySlot,TS_BT_KEYSLOTPROTOTYPEPROPS,TS_BT_KEYSLOTCONTENTPROPS,TC_KEYS_ImportData ,TC_FLATCFG_KEYSTORE,KeySlot_UT_report
   :tests: SC_CRYPTO_KEYS,SC_KEYS_KEYSLOTIMPL

   The Keys component on the API side realizes the public Keys interfaces as defined by AUTOSAR (ara::crypto::keys).
   These interfaces are already tested as part of the Keys binary tests, which are linked in the test spec.
   Thus a component test would be a duplication of the already existing binary tests.
   Instead of creating these duplicates, we re-use the existing binary tests.


.. test_spec:: TestKeyStorageProviderImpl
   :id: TS_SCT_LIB_CRYPTO_KEYS_KSP_TestKeyStorageProviderImpl
   :status: accepted
   :links: KeyStorageProviderImpl_UT_report 
   :tests: SC_CRYPTO_KEYS,SC_KEYS_KEYSTORAGEPROVIDERIMPL

   While the positive cases and the AUTOSAR errors are handled in the BTs, a set of negative, internal errors cannot be tested via the BTs. 
   Thus, such errors need to be tested additionally.
   On the API side, we follow a pattern where each AUTOSAR API is implemented using two classes. 
   A *Impl class and a *Handler class. Both classes together form a unit as neither shall be used independently and are thus together tested in the UTs. 
   The SC_CRYPTO_KEYS component bundles hereby all of these units.
   An SCT to test test internal errors (e.g. by the IPC) would thus be a duplication of the corresponding UT. 
   In order to avoid such duplication, a brief test spec is created describing the UT and the corresponding elements of the UTs are reused here.


**<LoadKeySendFailure>**

| **<Objective>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately and return kRuntimeFault as an error.

| **<Summary>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately and return kRuntimeFault as an error.


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a mocked instance of the IPC class and set it up to return false in case of a call to Send.
      -  
   *  -  [TS2]
      -  Create an Instance of KeyStorageProviderImpl by injecting the mocked IPC object from TS1 and setup the class sufficiently to allow calls to the IPC.
      -
   *  -  [TS3]
      -  Call LoadKeySlot on the KeyStorageProviderImpl instance.
      -  LoadKeySlot shall return CryptoErrorDomain::Errc::kRuntimeFault


**<LoadKeygetTargetFailure>**

| **<Objective>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns a nullptr instead of valid memory. 
| The expected behavior is that the system should detect this condition, handle it appropriately, and return kRuntimeFault as an error.

| **<Summary>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns a nullptr instead of valid memory. 
| The expected behavior is that the system should detect this condition, handle it appropriately, and return kRuntimeFault as an error.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a mocked instance of the IPC class and set it up to return a nullptr in case of a call to GetTargetMem.
      -  
   *  -  [TS2]
      -  Create an Instance of KeyStorageProviderImpl by injecting the mocked IPC object from TS1 and setup the class sufficiently to allow calls to the IPC.
      -
   *  -  [TS3]
      -  Call LoadKeySlot on the KeyStorageProviderImpl instance.
      -  LoadKeySlot shall return Errc::kRuntimeFault.


.. test_spec:: TestKeySlot
   :id: TS_SCT_LIB_CRYPTO_KEYS_KSP_TestKeySlot
   :status: accepted
   :links: KeySlot_UT_report
   :tests: SC_CRYPTO_KEYS,SC_KEYS_KEYSLOTIMPL

   While the positive cases and the AUTOSAR errors are handled in the BTs, a set of negative, internal errors cannot be tested via the BTs. 
   Thus, such errors need to be tested additionally.
   On the API side, we follow a pattern where each AUTOSAR API is implemented using two classes. 
   A *Impl class and a *Handler class. Both classes together form a unit as neither shall be used independently and are thus together tested in the UTs. 
   The SC_CRYPTO_KEYS component bundles hereby all of these units.
   An SCT to test test internal errors (e.g. by the IPC) would thus be a duplication of the corresponding UT. 
   In order to avoid such duplication, a brief test spec is created describing the UT and the corresponding elements of the UTs are reused here.


**<IsEmptyReturnFalse>**

| **<Objective>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately and return kRuntimeFault as an error.

| **<Summary>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately and return kRuntimeFault as an error.


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a mocked instance of the IPC class and set it up to return false in case of a call to Send.
      -  
   *  -  [TS2]
      -  Create an Instance of KeySlotImpl by injecting the mocked IPC object from TS1 and setup the class sufficiently to allow calls to the IPC.
      -
   *  -  [TS3]
      -  Call IsEmpty on the KeySlotImpl instance.
      -  IsEmpty shall return CryptoErrorDomain::Errc::kRuntimeFault

**<clearSendFailed>**

| **<Objective>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately and return kRuntimeFault as an error.

| **<Summary>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately and return kRuntimeFault as an error.


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a mocked instance of the IPC class and set it up to return false in case of a call to Send.
      -  
   *  -  [TS2]
      -  Create an Instance of KeySlotImpl by injecting the mocked IPC object from TS1 and setup the class sufficiently to allow calls to the IPC.
      -
   *  -  [TS3]
      -  Call Clear on the KeySlotImpl instance.
      -  Clear shall return CryptoErrorDomain::Errc::kRuntimeFault


**<ClearTagetMemError>**

| **<Objective>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns a nullptr instead of valid memory. 
| The expected behavior is that the system should detect this condition, handle it appropriately, and return kRuntimeFault as an error.

| **<Summary>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns a nullptr instead of valid memory. 
| The expected behavior is that the system should detect this condition, handle it appropriately, and return kRuntimeFault as an error.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a mocked instance of the IPC class and set it up to return a nullptr in case of a call to GetTargetMem.
      -  
   *  -  [TS2]
      -  Create an Instance of KeySlotImpl by injecting the mocked IPC object from TS1 and setup the class sufficiently to allow calls to the IPC.
      -
   *  -  [TS3]
      -  Call Clear on the KeySlotImpl instance.
      -  Clear shall return CryptoErrorDomain::Errc::kRuntimeFault

**<saveSendFail>**

| **<Objective>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately and return kRuntimeFault as an error.

| **<Summary>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately and return kRuntimeFault as an error.


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a mocked instance of the IPC class and set it up to return false in case of a call to Send.
      -  
   *  -  [TS2]
      -  Create an Instance of KeySlotImpl by injecting the mocked IPC object from TS1 and setup the class sufficiently to allow calls to the IPC.
      -
   *  -  [TS3]
      -  Call SaveCopy on the KeySlotImpl instance.
      -  SaveCopy shall return CryptoErrorDomain::Errc::kRuntimeFault

**<saveFailGetTargetMem>**

| **<Objective>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns a nullptr instead of valid memory. 
| The expected behavior is that the system should detect this condition, handle it appropriately, and return kRuntimeFault as an error.

| **<Summary>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns a nullptr instead of valid memory. 
| The expected behavior is that the system should detect this condition, handle it appropriately, and return kRuntimeFault as an error.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a mocked instance of the IPC class and set it up to return a nullptr in case of a call to GetTargetMem.
      -  
   *  -  [TS2]
      -  Create an Instance of KeySlotImpl by injecting the mocked IPC object from TS1 and setup the class sufficiently to allow calls to the IPC.
      -
   *  -  [TS3]
      -  Call SaveCopy on the KeySlotImpl instance.
      -  SaveCopy shall return CryptoErrorDomain::Errc::kRuntimeFault


**<getPrototypedPropsTargetMemError>**

| **<Objective>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns a nullptr instead of valid memory. 
| The expected behavior is that the system should detect this condition, handle it appropriately, and return kRuntimeFault as an error.

| **<Summary>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns a nullptr instead of valid memory. 
| The expected behavior is that the system should detect this condition, handle it appropriately, and return kRuntimeFault as an error.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a mocked instance of the IPC class and set it up to return a nullptr in case of a call to GetTargetMem.
      -  
   *  -  [TS2]
      -  Create an Instance of KeySlotImpl by injecting the mocked IPC object from TS1 and setup the class sufficiently to allow calls to the IPC.
      -
   *  -  [TS3]
      -  Call GetPrototypedProps on the KeySlotImpl instance.
      -  GetPrototypedProps shall return Errc::kRuntimeFault.


**<getPrototypedPropsCheckingSendApi>**

| **<Objective>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately and return kRuntimeFault as an error.

| **<Summary>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately and return kRuntimeFault as an error.


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a mocked instance of the IPC class and set it up to return false in case of a call to Send.
      -  
   *  -  [TS2]
      -  Create an Instance of KeySlotImpl by injecting the mocked IPC object from TS1 and setup the class sufficiently to allow calls to the IPC.
      -
   *  -  [TS3]
      -  Call GetPrototypedProps on the KeySlotImpl instance.
      -  GetPrototypedProps shall return CryptoErrorDomain::Errc::kRuntimeFault





**<getContentPropsTargetMemError>**

| **<Objective>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns a nullptr instead of valid memory. 
| The expected behavior is that the system should detect this condition, handle it appropriately, and return kRuntimeFault as an error.

| **<Summary>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns a nullptr instead of valid memory. 
| The expected behavior is that the system should detect this condition, handle it appropriately, and return kRuntimeFault as an error.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a mocked instance of the IPC class and set it up to return a nullptr in case of a call to GetTargetMem.
      -  
   *  -  [TS2]
      -  Create an Instance of KeySlotImpl by injecting the mocked IPC object from TS1 and setup the class sufficiently to allow calls to the IPC.
      -
   *  -  [TS3]
      -  Call GetContentProps on the KeySlotImpl instance.
      -  GetContentProps shall return Errc::kRuntimeFault.


**<getContentPropsFailIsEmptyError>**

| **<Objective>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately and return kRuntimeFault as an error.

| **<Summary>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately and return kRuntimeFault as an error.


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a mocked instance of the IPC class and set it up to return false in case of a call to Send.
      -  
   *  -  [TS2]
      -  Create an Instance of KeySlotImpl by injecting the mocked IPC object from TS1 and setup the class sufficiently to allow calls to the IPC.
      -
   *  -  [TS3]
      -  Call GetContentProps on the KeySlotImpl instance.
      -  GetContentProps shall return CryptoErrorDomain::Errc::kRuntimeFault



**<openCheckingGetTargetMemFailure>**

| **<Objective>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns a nullptr instead of valid memory. 
| The expected behavior is that the system should detect this condition, handle it appropriately, and return kRuntimeFault as an error.

| **<Summary>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns a nullptr instead of valid memory. 
| The expected behavior is that the system should detect this condition, handle it appropriately, and return kRuntimeFault as an error.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a mocked instance of the IPC class and set it up to return a nullptr in case of a call to GetTargetMem.
      -  
   *  -  [TS2]
      -  Create an Instance of KeySlotImpl by injecting the mocked IPC object from TS1 and setup the class sufficiently to allow calls to the IPC.
      -
   *  -  [TS3]
      -  Call Open on the KeySlotImpl instance.
      -  Open shall return Errc::kRuntimeFault.


**<openCheckingSendApiAndComAvailable>**

| **<Objective>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately and return kRuntimeFault as an error.

| **<Summary>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately and return kRuntimeFault as an error.


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a mocked instance of the IPC class and set it up to return false in case of a call to Send.
      -  
   *  -  [TS2]
      -  Create an Instance of KeySlotImpl by injecting the mocked IPC object from TS1 and setup the class sufficiently to allow calls to the IPC.
      -
   *  -  [TS3]
      -  Call Open on the KeySlotImpl instance.
      -  Open shall return CryptoErrorDomain::Errc::kRuntimeFault

**<decrementFailGetTargetMem>**

| **<Objective>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns a nullptr instead of valid memory. 
| The expected behavior is that the system should detect this condition, handle it appropriately, and return kRuntimeFault as an error.

| **<Summary>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns a nullptr instead of valid memory. 
| The expected behavior is that the system should detect this condition, handle it appropriately, and return kRuntimeFault as an error.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a mocked instance of the IPC class and set it up to return a nullptr in case of a call to GetTargetMem.
      -  
   *  -  [TS2]
      -  Create an Instance of KeySlotImpl by injecting the mocked IPC object from TS1 and setup the class sufficiently to allow calls to the IPC.
      -
   *  -  [TS3]
      -  DecrementRefCount will be called in the destruction of KeySlotImpl instance.
      -  Nothing to be asserted the error is observable through logs.   

  
| **<Objective>**

| **<Objective>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately.

| **<Summary>**
| Verify that the component handles the failure case gracefully when the underlying IPC returns false in a send() request. 
| The expected behavior is that the system should detect this condition, handle it appropriately.


.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS1]
      -  Create a mocked instance of the IPC class and set it up to return false in case of a call to Send.
      -  
   *  -  [TS2]
      -  Create an Instance of KeySlotImpl by injecting the mocked IPC object from TS1 and setup the class sufficiently to allow calls to the IPC.
      -
   *  -  [TS3]
      -  DecrementRefCount will be called in the destruction of KeySlotImpl instance.
      -  Nothing to be asserted the error is observable through logs.
