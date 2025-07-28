###############################
 Test for QT_FVMImpl 
###############################

********
FVMImpl
********

.. test_spec:: FVMImplDummy_UT
   :id: TS_BT_FVMIMPLDUMMY
   :status: accepted
   :links: TS_FVMIMPLDUMMY_UT
   :tests: PUB_FVM, SB_LIB_RB_FVM_DUMMY


   A separate binary test is not required since FVM is a dummy implementation with a single component, with a single unit.
   Thus a binary test would be a duplication of the already existing unit tests.
   Instead of creating these duplicates, we re-use the existing unit tests.