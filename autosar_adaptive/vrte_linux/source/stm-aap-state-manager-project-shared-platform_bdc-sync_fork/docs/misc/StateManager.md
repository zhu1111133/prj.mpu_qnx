- [Statemanager (generic)](#statemanager-generic)
  - [Subcomponents](#subcomponents)
  - [Getting Started](#getting-started)
    - [Prerequisites for building](#prerequisites-for-building)
    - [Building](#building)
  - [Running the tests](#running-the-tests)
  - [Create a new project](#create-a-new-project)
  - [Documentation](#documentation)
  - [Contributing](#contributing)
  - [License](#license)
  - [Contact](#contact)
  - [Links](#links)
  - [AUTOSAR Specification](#autosar-specification)
  - [Open functionality](#open-functionality)
    - [ARA::21-11](#ara21-11)
    - [VRTE extension](#vrte-extension)
  - [Threads](#threads)

# Statemanager (generic)

The generic STM provides a shared library (`stm-aap-state-manager.so`) that shall be linked to the stm binary created in [statemanager project](https://dev.azure.com/bosch-cap/VRTE-StateManagement/_git/stm-aap-state-manager-project) repository.

## Subcomponents
Statemanager-generic is subdivided into five subcomponents.

Subcomponents are similar in that they
* interact by sending **events** between each other,
* can be statically configured by **sub classing** in a project, and
* can be dynamically configured by **plugins**.

For detailed information about the subcomponents refer to their corresponding documentation at:
* [Component Manager (CM)]
* [Event Handler (EH)]
* [Function Group Manager (FGM)]
* [Operational State Manager (OSM)]
* [Startup Manager (SM)]
* [common libs]

see also [STM Overview](STM_Overview.md) for design overview.

## Getting Started

### Prerequisites for building

Install Conan ([see here](https://inside-docupedia.bosch.com/confluence/display/VRTE/User+Guide+-+Build+with+Conan+and+Cmake+on+developers+machine)).

This repository contains a Makefile for shortening the most common used Conan commands and unit test runs.
The Makefile assumes the following directory setup.

```bash
<root>/
├── stm-aap-state-manager/
│   └── Makefile
├── stm-aap-state-manager-<project>/
└── variant_config_sets_deploy/
```

The name of the generic and project-specific repositories can be different, but **variant_config_sets_deploy/** has to exist and all directories need to be on the same level for the Makefile to work correctly.

### Building

The Makefile supports two target environments: **Linux** and **QNX**. The default make target is `qnx`.
It will always build the stm-generic-lib as well as all the unit and component tests.

```bash
make linux
make qnx
```

These commands include pulling the latest changes in `variant_config_sets_deploy/` as well as running `conan install`.

If we want to skip those two steps and only do an incremental build of the currently installed target environment we can use this command.

```bash
make incremental
```

In order to make a clean build the Makefile also supports a `clean` target.

```bash
make clean
```

## Running Unit Tests

The `run-ut-qemu` will connect to a device on `root@localhost:2210` and install all the unit test binaries in `/opt/vrte/tests/UT`.

```bash
make run-ut-qemu
```

It will run the test binaries one after another and abort on the first binary that fails (does not return `0`).

In order to see DLT traces during run, we can set the following environment variables.

```bash
# Switch DLT traces ON or OFF.
# 1 ... ON, 0 ... OFF
export STM_ENABLE_LOG=1

# Select minimum log level.
# fatal|error|warn|info|debug|verbose (default: verbose)
export STM_LOG_LEVEL=info
```

In order to remove the installed unit test binaries and libraries from the target we can use `clean-qemu-tests`.

```bash
make clean-qemu-tests
```
## Running Component Tests

Running component tests works exactly like running unit tests, but the target name is `run-ct-qemu`.

```bash
make run-ct-qemu
```


## Create a new project

In order to use these generic STM libraries in a project we need to create subclasses of different classes as described in the respective documentation of the subcomponents and add a `main()` function like so:

```cpp
int main()
{
    // Initialize logging first.
    bosch::vrte::stm::CLogger::Init();

    // Load all STM plugins.
    bosch::vrte::stm::pluginmanager::CPluginManager::get()->loadPlugins();

    // Create instances of subclassed STM components.
    eh::CEventHandlerProject             eh;
    sm::CStartupManagerProject           sm(eh);
    osm::COperationalStateManagerProject osm(eh);
    cm::CComponentManagerProject         cm(eh);
    fgm::CFunctionGroupManagerProject    fgm(eh);

    // Register all components at the EH for event handling.
    eh.registerClient(&sm);
    eh.registerClient(&osm);
    eh.registerClient(&cm);
    eh.registerClient(&fgm);

    // Start interarction with external interfaces.
    eh.runExternalInterfaces(cm);

    // Start event handling for all components.
    eh.run();
    sm.run();
    osm.run();
    cm.run();
    fgm.run();


    // There is no shutdown procedure yet.
    while (true)
    {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return EXIT_SUCCESS;
}
```
## Documentation

We have three different levels of documentation

* [Concept documentation](https://hi-dms.de.bosch.com/docushare/dsweb/View/Collection-352036) for high level documentation of overall design ideas and design decisions.
* [Readme files](StateManager.md) for documentation of the usage in project scope.
* [Doxygen](https://hi-z0frx.hi.de.bosch.com/job/VRTE/job/rb-stm-doxygen/stm_doxygen/) for low level implementation documentation.

## Contributing

Please refer to [HowTo - Coding (aka SWE.3 Software Unit Construction)](https://inside-docupedia.bosch.com/confluence/pages/viewpage.action?pageId=1189524461) for coding guidelines.

Before commiting, please install our pre-commit hook.

```
ln -s $(pwd)/scripts/pre-commit.sh .git/hooks/pre-commit
```

## License

[Copyright (c) Robert Bosch GmbH]

## Contact

[VRTE State Management Team](mailto:VRTELifeCycleManagementTeam@bcn.bosch.com)

## Links

* [VRTE development (BaseSW)](https://inside-docupedia.bosch.com/confluence/display/gen3generic/VRTE+development)
* [VRTE Home](https://inside-docupedia.bosch.com/confluence/display/VRTE/VRTE+Home)

## AUTOSAR Specification

The StateManager is specified in [AUTOSAR.org release specification](https://www.autosar.org/standards/adaptive-platform/).

Valid specification for this release is [SWS_STM R21-11](https://www.autosar.org/fileadmin/standards/adaptive/21-11/AUTOSAR_SWS_StateManagement.pdf)

Older releases can be downloaded from [autosar.org website](https://www.autosar.org/standards/adaptive-platform/)

## Open functionality
### ARA::21-11
* example of handling of network management interfaces

### VRTE extension
* [Startup Manager] is currently only a stub
* main-lib with PHM interface and StateManager internal SW-Watchdog handling

## Threads

The generic STM adds the following threads which can be indivually configured with an ECUcfg.

| attribute reference | thread identifier | description |
|---|---|---|
`SM_MainJob_Ref` | `SM_MainJob` | Function group activation thread. |
`ComponentState_Ref` | `ComponentState_<Component>` | Timeout and retry handling of component state requests. |
`<Component>_Events_Ref` | `<Component>_Events` | Event handling of `Component` (`CM`, `SM`, `OSM`, ...) |
