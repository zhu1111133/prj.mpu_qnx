# Dummy application

This is a multi-purpose application that connects to the following service interfaces of the STM:

* `ara::sm::proxy::TriggerOut_ComponentStateRequestProxy`
* `ara::sm::skeleton::TriggerOut_ComponentStateStatusSkeleton`
* `bosch::vrte::sm::proxy::TriggerIn_GenericProxy`
* `ara::sm::proxy::TriggerOut_OsmStateProxy`
* `ara::sm::default_fg::proxy::TriggerInOut_StateDefaultFGProxy`
* `ara::sm::machine_state::proxy::TriggerInOut_StateMachineStateProxyy`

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

### TriggerInOut MachineState

```sh
# Requesting "Restart" at MachineState
echo "Restart" > /opt/vrte/share/test/stm/machinestate_state

# Requesting "Shutdown" at MachineState
echo "Shutdown" > /opt/vrte/share/test/stm/machinestate_state
```

Changes to the MachineState state will result in traces:
```
StateMachineState: Notifier received (FGStateinResult: "<state>", FGError: <error>)
```

The commands written to `/opt/vrte/share/test/stm/machinestate_state` will be forwarded to the `ara::sm::FunctionGroupStateType` trigger field directly.
Which commands are known has to be checked by looking at the service/skeleton implementation in the STM
(Check `g_state2requestEvent` in `extras/plugins/fgm/fsmmachinefg/fsmmachinefgimpl.cpp`)

### TriggerInOut DefaultFG

```sh
# Requesting the current DefaultFG state.
echo "1" > /opt/vrte/share/test/stm/get_defaultfg_state
```

Changes to the DefaultFG state will result in traces:
```
StateDefaultFg: Notifier received (FGStateinResult: "<state>", FGError: <error>)
```

### TriggerIn Generic Proxy

Set the OSM state.
```sh
echo "Diagnostic" > /opt/vrte/share/test/stm/osm_state
```

Changes to the OSM state will result in traces:
```
Setting OSM state to "<state>"
```

```sh
echo "1" > /opt/vrte/share/test/stm/get_osm_state
```

Result will be available in traces:
```
OsmState: Current OSM state is: "<state>"
```

Set the state of the `ExampleComponent`.
```sh
echo "<state>" > /opt/vrte/share/test/stm/cm_state
```

Changes to the `ExampleComponent` state will result in traces:
```
Setting "ExampleComponent" to state "<state>"
```
