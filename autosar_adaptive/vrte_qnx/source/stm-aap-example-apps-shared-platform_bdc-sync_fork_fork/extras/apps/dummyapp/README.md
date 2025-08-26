# Dummy application

This is a multi-purpose application that connects to the following service interfaces of the STM:

* `ara::sm::proxy::TriggerOut_ComponentStateRequestProxy`
* `ara::sm::skeleton::TriggerOut_ComponentStateStatusSkeleton`
* `bosch::vrte::sm::proxy::TriggerIn_GenericProxy`

## Usage

```sh
export LD_LIBRARY_PATH=/opt/vrte/lib
export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/share/test/stm-app-example-apps/etc/ecu-cfg/ara-exampleapp
/opt/vrte/share/test/stm-app-example-apps/bin/ara-exampleapp
```

Wait for trace `EAPP: startup complete` before writing to `/opt/vrte/share/test/stm/*` files.

## ComponentStatus/ComponentRequest

Connects to `ComponentStateRequest` interface in order to receive component state change requests.
Provides `ComponentStateStatusSkeleton` for one component (`"ExampleComponent"`) in order to provide state change responses.

### COMPONENTSTATENOCONFIRM

When the environment variable `COMPONENTSTATENOCONFIRM=1` is set, the dummy app will not confirm a
component state change via `ComponentStatusStatusSkeleton`.

### TriggerIn Generic Proxy

Set the state of the `ExampleComponent`.
```sh
echo "<state>" > /opt/vrte/share/test/stm/cm_state
```

Changes to the `ExampleComponent` state will result in traces:
```
Setting "ExampleComponent" to state "<state>"
```
