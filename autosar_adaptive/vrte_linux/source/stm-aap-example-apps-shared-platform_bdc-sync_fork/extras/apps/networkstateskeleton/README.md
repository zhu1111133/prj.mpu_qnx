* ara-netapp
  * This is a network management mock application that offers two NM service IDs and handles set/get/notify over two offered fields
  * Application will lunch at startup alongside rb-stm because it is mapped to MachineFG/Startup. 
  * Application will offer two network management services that will be subscribed by the network-state-plugin.

## Usage

```sh
export LD_LIBRARY_PATH=/opt/vrte/lib
/opt/vrte/share/test/stm-app-example-apps/bin/ara-netapp
```