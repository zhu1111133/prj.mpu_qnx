- [State Manager (generic) - version r20-10](#state-manager-generic---version-r20-10)
  - [Parts of STM in VRTE](#parts-of-stm-in-vrte)
    - [StateManager](#statemanager)
    - [Domain Management](#domain-management)
    - [Example Applications](#example-applications)
  - [FAQ](#faq)

# State Manager (generic) - version r20-10
## Parts of STM in VRTE
The StateManger consists of 3 parts. Each project can pick what parts it needs to fulfill the customer requirements.

An overview of design ideas and architectural decisions is listed in [STM_Overview](STM_Overview.md)

### StateManager
The [State Manager (STM)](StateManager.md) is the functional cluster within the Adaptive Service that is responsible to determine the operation state, based on information received or gathered from other Adaptive Platform Applications or Adaptive Applications.

It handles only SW-instances on the local machine.

[This generic repository](https://dev.azure.com/bosch-cap/VRTE-StateManagement/_git/stm-aap-state-manager) contains the non project-specific (generic) code parts of the STM. It is the framework provided by VRTE to enable the project to easily implement the customer requirements on a tested infrastructure.

The [project repository](https://dev.azure.com/bosch-cap/VRTE-StateManagement/_git/stm-aap-state-manager-project) is our example implementation of the VRTE requirements. Each project shall create their own repository for the following reasons:
* _licencing concerns_:
  * It shall be prevented that code written for customer A is visible by customer B.
* _keep repo small for faster updates_:
  * If all customer projects are stored in one repo, huge update times are expected.
* _no merge expected_:
  * Finally this is a project specific implementation and we see no benefit for merging.

### Domain Management
[Domain Management](../stm-aap-pdm-management/README.md) is a VRTE extension of the ARA:Statemanager. It allows you to control other domains - on the same or remote ECU's. It provides an interface for the local StateManager to start, control and shutdown complete domains.

The repository is [stm-aap-pdm-management](https://dev.azure.com/bosch-cap/VRTE-StateManagement/_git/stm-aap-pdm-management)

### Example Applications
The [Example Applications](../stm-aap-example-apps/README.md) is provided by VRTE to help customer project to understand how applications shall and can interact with StateManager, using the interfaces provided.

The repository is [stm-aap-example-apps](https://dev.azure.com/bosch-cap/VRTE-StateManagement/_git/stm-aap-example-apps)

## FAQ

Please check out the commonly asked questions are collected in
* [generic questions](FAQ.md)
* [project questions](https://dev.azure.com/bosch-cap/VRTE-StateManagement/_git/stm-aap-state-manager-project?path=%2FFAQ.md)

These questions will be extended, whenever we see that questions are asked more often. So feel free to [contact us](StateManager.md#Contact)