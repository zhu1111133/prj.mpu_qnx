# Update Request Proxy

This application uses the SM `UpdateRequest` interface in order to send update requests to the STM.

## Usage

```sh
export LD_LIBRARY_PATH=/opt/vrte/lib
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/share/test/stm-app-example-apps/etc/ecu-cfg/ara-urproxyapp
/opt/vrte/share/test/stm-app-example-apps/bin/ara-urproxyapp
```

Wait for trace `UPRP: startup complete` before writing to `/opt/vrte/share/test/stm/*` files.

Send `StartUpdate`
```sh
echo "1" > /opt/vrte/share/test/stm/StartUpdateSession
```

Send `PrepareUpdate`
```sh
echo "FG1;FG2" > /opt/vrte/share/test/stm/PrepareUpdate
```

Send `VerifyUpdate`
```sh
echo "FG1;FG2" > /opt/vrte/share/test/stm/VerifyUpdate
```

Send `PrepareRollback`
```sh
echo "FG1;FG2" > /opt/vrte/share/test/stm/PrepareRollback
```

Send `StopUpdate`
```sh
echo "1" > /opt/vrte/share/test/stm/StopUpdateSession
```
