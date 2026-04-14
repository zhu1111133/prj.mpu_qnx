.. _02_Memory_allocation:

02. Memory Allocation
=========================

The following chapter describes all requirements for `memory allocation`.

.. req-sw:: Reserved memory allocation
   :id: REQ_SW_QNXBSP_MEM_01
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start. 
                              2)Connect QNX console by UART serial port or ethernet SSH port. 
                              3)Using command "cat /sys/kernel/debug/ion/heaps/all_heap_info"
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ

	1b-b0:

   ion_reserved: 256M

   ion_carveout: 224M

   ion_cma: 24M

	2b-b0:

   ion_reserved: 256M

   ion_carveout: 224M

   ion_cma: 24M

	2b-b1-b2:

   ion_reserved: 256M

   ion_carveout: 224M

   ion_cma: 24M

	2bb-svc:

   ion_reserved: 512M

   ion_carveout: 256M

   ion_cma: 256M