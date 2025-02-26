# Some notes for changes after introduction of PIPC 

## Resolved Limitations

List new resolved limitations here:

- (Start-)FindService only works with ALL/ANY instanceId
- Can only register one FindServiceHandler per Proxy at a time
- Registering the same Skeleton twice does not abort (SWS_CM_EXT_10410)
- ResolveInstanceIDs is not available in namespace ara::com::runtime (SWS_CM_EXT_00118_1)
- Method calls to a server which is no available result in a default-initialied reply value

  - Now the future holds an error ComErrc::kNetworkBindingFailure

- Timing issues with Service Discovery due to polling mechanism (?)


## Different behavior

List new changes in behavior here:

- InstanceIdentifiers given to the MW now require a configured deployment type
   -  Deployment type is automatically inserted by the generated Proxy/Skeleton code during calls to construction & (Start-)FindService

- The string representation of an InstanceIdentifier returned via (Start-)FindService is always a number preceded by the deployment type,
  in case of IPC deployments it is **not** equal to the initial string representation of the user-created InstanceIdentifier
  - Comparison of those InstanceIdentifiers still works with some heuristics, for comparisons the InstanceIdentifier's equal operator shall be used


## New limitations

List new limitations here:

- InstanceIdentifiers' operator< is non-functional. This will only be resolved once InstanceIdentifiers can be created with a
  known deployment type
