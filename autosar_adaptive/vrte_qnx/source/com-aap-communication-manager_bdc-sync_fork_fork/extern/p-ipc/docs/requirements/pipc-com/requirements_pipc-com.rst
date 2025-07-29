#########################
PIPC-COM SWS Requirements
#########################

.. sw_req:: FIFO semantics for IPC bindings
   :id: SWS_CM_EXT_00097
   :status: decomposed
   :satisfied_by: SWS_PIPC_01000, SWS_PIPC_00505
   :safety_level: QM
   
   The Communication Management shall provide buffering with FIFO semantics between sender and receiver of events for IPC bindings.

   .. note:: Only usage of FIFO buffers is checked, the guarantee that FIFO semantics are followed under all circumstances is not verified.
