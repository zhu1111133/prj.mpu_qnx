# Running user apps without root permissions

This document contains a summary of steps applied in order to enable rootless execution of user apps.


## Additional access permissions

On Linux the proc_reg server uses a UDS socket to receive registration requests for PIPC.
By default Linux creates this socket without access permission for other uids. The code was adapted to make this socket accessible by all processes (0666).


## Additional privileges

In the current implementation of PIPC all shmem mappings are automatically locked. This requires the following additional privileges for user apps:

- Linux: Appropriate setting for RLIMIT_MEMLOCK
- QNX: Ability to lock memory (i.e. PROCMGR_AID_MEM_LOCK)

## Testing methodology & results

Two BTs were selected and tested successfuly with rootless execution of user apps:

- sd_pub_sub_loan_BT: Pub/Sub communication with loan-restitute messaging on a Service Discovery network with the PIPC daemon
- sd_rpc_loan_BT: RPC communication with loan-restitute messaging on a Service Discovery Network with the PIPC daemon

In both tests the required additional privileges are set up and then the effective uid is set to a non-root value. Prior to exit the effective uid is set back to root, otherwise gtest seems to fail writing the test result xml.

All necessary adaptions are summarized in two functions within tests/common/include/RootlessExecution.hpp.

## Additional information

Since the PIPC daemon's configuration of fine-granular access permissions based on UIDs with the help of ACLs is already in place, access to shared memory files created by PIPC (sockets & sample pools) is already working without changes.
