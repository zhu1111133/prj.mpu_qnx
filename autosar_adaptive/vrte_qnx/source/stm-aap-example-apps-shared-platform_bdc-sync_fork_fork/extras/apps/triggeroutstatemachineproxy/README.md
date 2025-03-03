# TriggerOutStateMachine Proxy

This application uses the SM `TriggerOutStateMachine` interface in order to perform `Subscriptions` send `Get` requests to the STM.

## Usage

```sh
export LD_LIBRARY_PATH=/opt/vrte/lib
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/share/test/stm-app-example-apps/etc/ecu-cfg/ara-triggeroutsmproxyapp
/opt/vrte/share/test/stm-app-example-apps/bin/ara-triggeroutsmproxyapp
```

Wait for trace `TOSM: startup complete` before writing to `/opt/vrte/share/test/stm/*` files.

Make a `Get` request
```sh
echo "1" > /opt/vrte/share/test/stm/GetTriggerOutSMState
```

