# FunctionGroup Proxy application

This application allows performing multiple parallel function group state change requests
over the following interfaces.

* `ara::sm::default_fg::proxy::TriggerInOut_StateDefaultFGProxy`
* `ara::sm::machine_state::proxy::TriggerInOut_StateMachineStateProxyy`
* `ara::sm::updatefg::proxy::TriggerInOut_StateUpdateFgProxy`

## Usage

```sh
export LD_LIBRARY_PATH=/opt/vrte/lib
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/share/test/stm-app-example-apps/etc/ecu-cfg/FunctionGroupProxy
/opt/vrte/share/test/stm-app-example-apps/bin/FunctionGroupProxy <FunctionGroupName>;<State> <FunctionGroupName>;<State> ...
```

The program will terminate right after executing all state change requests.
