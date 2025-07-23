# Diagnostic Conversation Skeleton

This application is used to interact with the Diagnostic Conversation client interface. It offers a service instance that the STM can connect to.
It is used to enable testing of the UpdateControlManager interface in order to prevent system shutdown.

## Usage

```sh
export LD_LIBRARY_PATH=/opt/vrte/lib
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/share/test/stm-app-example-apps/etc/ecu-cfg/ara-diagapp
/opt/vrte/share/test/stm-app-example-apps/bin/ara-diagapp
```

Wait for trace `MOCK: startup complete` before writing to `/opt/vrte/share/test/stm/*` files.

### Input
Activity status setting will be inputted as argument of `ara-diagapp`
`ara-diagapp <ActivityStatus>`
in which:
`ActivityStatus: Active, Inactive, Invalid`

Example:
`ara-diagapp Active`
### Output

Expected output when the `ActivityStatus` is changed.
```
Update ActivityStatus to "<status>"
```
