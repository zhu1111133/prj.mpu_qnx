# Update Allowed Proxy

This application uses the SM `UpdateAllowed` interface in order to subscribe and perform get request over the provided field in STM.

## Usage

```sh
export LD_LIBRARY_PATH=/opt/vrte/lib
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/share/test/stm-app-example-apps/etc/ecu-cfg/ara-updateallowed
/opt/vrte/share/test/stm-app-example-apps/bin/ara-updateallowed
```

Wait for trace `UPAL: startup complete` before writing to `/opt/vrte/share/test/stm/*` files.

Send `kUpdateAllowed`
```sh
echo "true" > /opt/vrte/share/test/stm/UpdateAllowed
```

Send `kUpdateNotAllowed`
```sh
echo "false"> /opt/vrte/share/test/stm/UpdateAllowed
```

