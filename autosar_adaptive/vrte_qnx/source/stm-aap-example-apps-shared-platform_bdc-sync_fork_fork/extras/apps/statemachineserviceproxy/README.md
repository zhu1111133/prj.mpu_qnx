# State Machine Proxy

This application uses the SM `StateMachineService` interface in order to send requests to the STM.

## Usage

```sh
export LD_LIBRARY_PATH=/opt/vrte/lib
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/share/test/stm-app-example-apps/etc/ecu-cfg/ara-smsproxyapp
/opt/vrte/share/test/stm-app-example-apps/bin/ara-smsproxyapp
```

Wait for trace `SMSP: startup complete` before writing to `/opt/vrte/share/test/stm/*` files.

Send trigger `1001`
```sh
echo "1001" > /opt/vrte/share/test/stm/RequestState
```
