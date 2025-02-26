FcInit
==================================

.. test_spec:: FcInit
	:id: TS_BT_FcInit
	:status: accepted
	:tests: SB_LIB_ARA_CRYPTO
	
Qualification tests in this test specification tests the initialization and deinitialization of a global memory pool.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running

| **<Configuration>**
|   C1) Size = 30000;
|   C2) ara::core::Vector<ara::core::String> features{}
|   C3) Result<ara::core::InitializationStatus>::FromValue(ara::core::InitializationStatus::DEP_NEEDED);	

**<QT-1 : FcInit - Initialize-Deinitialize>**

| **<Objective>**
| Verify the initialization and deinitialization of a global memory pool.

| **<Summary>**
| Verify if the instantiated memory pool is correctly initialized and deinitialized.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Initialize a memory pool -> Call ara_core_fcinit() using C2 and C3
      -  Memory pool is initialized
      -
   *  -  [TS2]
      -  Declare two ara::core::pmr::polymorphic_allocator<> one of type uint64_t and the 2nd one int64_t using the pool memory resources from TS1
      -  Valid vectors returned
      -  
   *  -  [TS3]
      -  Declare two ara::core::Vector one of type uint64_t and the 2nd one int64_t using the allocators from TS2
      -  Valid vectors returned
      -  
   *  -  [TS4]
      -  Insert C1->(1000000) random elements in both vectors from TS3
      -  Both vectors must have size == C1
      - 
   *  -  [TS5]
      -  Deinitialize the memory pool -> Call ara_core_fcdeinit
      -  Memory pool is deinitialized
      - 
