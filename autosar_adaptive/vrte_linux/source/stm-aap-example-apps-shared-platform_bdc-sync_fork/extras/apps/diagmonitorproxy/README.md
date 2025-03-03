# Diagnostic Monitor Proxy

This application is used to interact with the Diagnostic Monitor service interface.

Three monitor interfaces are subscribed by default:
* `RP_DiagnosticMonitor_DefaultFG` for errors related to `DefaultFG`,
* `RP_DiagnosticMonitor_MachineStateFG` for errors related to `MachineStateFG`, and
* `RP_DiagnosticMonitor_CM` for errors related to `ComponentManager`.

## Usage

```sh
export LD_LIBRARY_PATH=/opt/vrte/lib
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/share/test/stm-app-example-apps/etc/ecu-cfg/ara-diagmonapp
/opt/vrte/share/test/stm-app-example-apps/bin/ara-diagmonapp
```

Wait for trace `ara-diagmonapp: startup complete` before writing to `/opt/vrte/share/test/stm/*` files.

### Input

Init monitor reason value will be inputted as argument of `ara-diagmonapp`
`ara-diagmonapp <InitMonitorReason>`
in which:
`InitMonitorReason: kClear, kReenabled`

Valid values are:
* `"kClear"` ... Event was cleared and all internal values and states are reset.
* `"kReenabled"` ... Enable conditions or DTC settings re-enabled.

Example:
`ara-diagmonapp kClear`

### Output

Expected output from this app when an error event is received:
```
New value of DiagMonitor.Notify for "<proxy-name>": "<value>"
```

Example:
```
New value of DiagMonitor.Notify for "MachineStateFG": "kFailed"
```

Expected output from this app when `initMonitor` is triggered via the file interface:
```
Calling initMonitor("<value>")
```

Example:
```
Calling initMonitor("kClear")
```
