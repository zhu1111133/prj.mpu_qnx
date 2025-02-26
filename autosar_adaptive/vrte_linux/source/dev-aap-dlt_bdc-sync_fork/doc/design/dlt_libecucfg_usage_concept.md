# Usage of libecucfg from DLT daemon

Back to [README.md](../../README.md)

## Overview

The dlt daemon is implemented using the C programming language. The Adaptive AUTOSAR environment is
mostly driven by C++, as is the library used to obtain ECU configuration values. In order for dlt
daemon to be able to read these kinds of values and configure itself accordingly, a C based interface
must be introduced as well as a library that implements this interface and wraps/hides the C++ types
provided by the ecucfg client library.

This document describes concepts and design decisions that serve as a basis for the implementation of
**libecucfg-c-adaptor**.

Since the dlt daemon is an open source component, implementation details concerning Adaptive
AUTOSAR components must be kept out of its source code and the dlt repositories. **libecucfg-c-adaptor**
should live in its own repository and be pulled in as a dependency.

## ECUcfg client interface basics

TODO: flatcfg is now used, check if the documentation needs to be updated, if necessary provide the updates. AZB

The entry point to ECUcfg client interface are factory interfaces and methods, which provide
access to the underlying datamodel and - eventually - nodes of the data model and the actual
data held by these nodes. Data is organized as a tree structure.
In order to address and access nodes, a number of constants are defined for the data model of
each function cluster. These can be found in the include directory of the _ecucfg-aap-ecu-configuration_
repository. The include files follow a naming convention which is

_DataNodeStructure4**FCNAME**\_constexpr.h_, e.g _DataNodeStructure4**EXM**\_constrexpr.h_.

The constants themselves are not usable from C code since they are defined as static class members.
This has consequences for the libecucfg-c-adaptor interface. In order to keep the interface as generic
as possible, these C++ constants would need to be duplicated in a C compliant fashion. This would _ideally_
mean that changes in the data structure would only need to be reflected with regards to updated definitions
of constant values.

Since using the ECUcfg client interface can be quite cumbersome because of the way the data is structured/
has to be traversed, the proposed solution for the **libecucfg-c-adaptor** interface and implementation
presented here takes a different approach. The proposal is to provide an interface that only provides
explict getters for all the known configuration values applicable for the DLT daemon. The getters will
provide sane default values if ECUcfg cannot be accessed or does not hold the requested value. This interface
would need to be extended/modified whenever the underlying configuration or its layout changes. These changes
would then - for the most part - be isoloated to **libecucfg-c-adaptor** itself.

## Known configuration values

The following depiction of dlt configuration values reflects the state of _LOG_nodeStructure.ecucfg_ as of the time of
writing this document

![ecucfg log config structure](images/ecucfg/ecucfg_data_structure.png "ER diagram")

## **libecucfg-c-adaptor** interface proposal

The interface of this library is for the most part driven by the actual configuration data required for dlt. Additionally,
some housekeeping functionality is required to allow for efficient internal usage of libecucfg.

### Housekeeping

An opaque handle type will be introduced and returned by the **dlt_cfg_open** method. Internally, this will be mapped to a pointer
to a struct holding pointers to a bosch::vrte::ecucfg::IDataNodeModelProxyFactory as well as a bosch::vrte::ecucfg::IDataNodeModel
instance.

When open is called, these pointers will be populated by calls to DataNodeModelProxyFactoryProvider::reserveDataNodeModelProxyFactory()
and bosch::vrte::ecucfg::IDataNodeModel::reserveDataNodeModel. These pointers have to be freed once all configuration values have been
obtained. This will be handled by ** dlt_cfg_close **

```c
DltCfgHandle dlt_cfg_open();
void dlt_cfg_close(DltCfgHandle cfgHandle);
```
![open/close seq](images/ecucfg/ecucfg_seq_open_close.png "Open/close sequence diagram")

### Getter interface

For the complex types depicted in the ER diagram, structures will be introduced to allow for obtaining these values with a single
get* call. For the time being, this would be the following structures:

#### LogAndTraceInstantiation

```c
struct DltCfgLogAndTraceInstantiation;
```

#### DltLogChannelToProcessMapping

```c
struct DltCfgLLogChannelToProcessMapping;
```

#### EthernetCommunicationConnector

```c
struct DltCfgLEthernetCommunicationConnector;
```


#### Getter sequence example

The example getter has the following signature:

```c
void dlt_cfg_get_instantiation_parameters(DltCfgHandle h, DltCfgLogAndTraceInstantiation *outParams);
```

The sequence triggered by calling this method would be as follows:

![getter seq](images/ecucfg/ecucfg_seq_get.png "Getter sequence diagram")


