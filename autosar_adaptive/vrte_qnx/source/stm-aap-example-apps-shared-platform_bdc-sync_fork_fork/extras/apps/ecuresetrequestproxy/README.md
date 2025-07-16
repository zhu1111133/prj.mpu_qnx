# ECU Reset Request Proxy

This application is used to interact with the DIAG service handler in order to request resets.

## Usage

```sh
export LD_LIBRARY_PATH=/opt/vrte/lib
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/share/test/stm-app-example-apps/etc/ecu-cfg/ara-ecureqapp
/opt/vrte/share/test/stm-app-example-apps/bin/ara-ecureqapp
```

Wait for trace `EcuResetRequestApp: startup complete` before writing to `/opt/vrte/share/test/stm/*` files.

### Input

The application listens for changes to `/opt/vrte/share/test/stm/ecureset` in order to request a reset.

Accepted commands are:
* `Hard`
* `Key`
* `Soft`
* `Custom`
* `Execute`

Please refer to the DIAG interface specification for the meaning of these value.

Example:
```sh
# Set activity status to active.
echo "Hard" > /opt/vrte/share/test/stm/ecureset
```

### Output

Expected output (note: `Execute` ignores the `<data>` and `<code>` return values from `ServiceHandlerProxy::process()`):
```
ServiceHandlerProxy::process() finished: (data: "<data>", code: <code>)
# or
ServiceHandlerProxy::process() failed: <error>
```
