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

	1b_b0 b1 and 1b_b0 b2 and 1b_b0 c0 and 2b_b b0 and 2b_b b1 and 2b_b b2 and 2b_b c0:

   ion_reserved: 255M

   ion_carveout: 184M

   ion_cma: 96M

	1b_b0 b2 ion ext:

   ion_reserved: 255M

   ion_carveout: 256M

   ion_cma: 256M

	2b_b b1 svc and 2b_b b2 svc:

   ion_reserved: 512M

   ion_carveout: 256M

   ion_cma: 256M