# PHM Recovery Action Proxy

This application connects to the `RecoveryAction` interface in order to call `RecoveryHandlerWrapper()`.

## Usage

```sh
export LD_LIBRARY_PATH=/opt/vrte/lib
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/share/test/stm-app-example-apps/etc/ecu-cfg/ara-phmapp
ara-phmapp FUNCTION_GROUP [ERROR_ID]
```
