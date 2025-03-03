<!-- Markdown: https://help.github.com/en/github/writing-on-github -->
<!--
(c) 2018-2021 Robert Bosch GmbH. All rights reserved.
-->

[TOC]

# General Build Instructions #

[Build Instructions](README.md "Building Steps")

# Installation Directory

The installation structure can be controlled via CMake configuration file.

## Preserve Directory Structure

```
/your/directory
├── yourINCDirectory
│   ├── dia_coreadapter_trace
│   │   ├── dia_AdapterLoggerCustom.h
│   │   └── ...
│   ├── dia_coreplugin_dem_base
│   │   ├── dia_CorePluginDemBase.h
│   │   └── ...
│   ├── dia_coreplugin_dem_srvhdl
│   │   ├── dia_CorePluginDemServiceHandler.h
│   │   └── ...
│   ├── dia_coreplugin_doip
│   │   ├── doipcommon
│   │   │   ├── dia_DoipConfiguration.h
│   │   │   └── ...
│   │   └── doipserver
│   │       ├── dia_DoipConfiguration.h
│   │       └── ...
│   ├── dia_coreplugin_dynamic_loader
│   │   ├── dia_CorePluginDynamicLoader.h
│   │   └── ...
│   ├── dia_coreplugin_ecureset
│   │   ├── dia_CorePluginEcuReset.h
│   │   └── ...
│   ├── dia_coreplugin_engine
│   │   ├── dia_Conversation.h
│   │   └── ...
│   ├── dia_coreplugin_props
│   │   ├── dia_CorePluginProperties.h
│   │   └── ...
│   ├── dia_coreplugin_routines
│   │   ├── dia_CorePluginRoutines.h
│   │   └── ...
│   ├── dia_coreplugin_security
│   │   ├── dia_CorePluginSecurity.h
│   │   └── ...
│   ├── dia_coreplugin_srvhdl_internal
│   │   ├── dia_CorePluginServiceHandlersInternal.h
│   │   └── ...
│   ├── dia_coreplugin_udd
│   │   ├── dia_CommChannelDoIP.h
│   │   └── ...
│   ├── dia_coreplugin_updownload
│   │   ├── dia_CorePluginUpDownload.h
│   │   └── ...
│   └── dia_ukernel
│       ├── dia_ActiveObject.h
│       └── ...
└── yourLIBDirectory
    ├── dia_coreadapter_trace
    │   └── libdia_coreadapter_trace_d.so
    ├── dia_coreplugin_dem_base
    │   └── libdia_coreplugin_dem_base_d.so
    ├── dia_coreplugin_dem_srvhdl
    │   └── libdia_coreplugin_dem_srvhdl_d.so
    ├── dia_coreplugin_doip
    │   └── libdia_coreplugin_doip_d.so
    ├── dia_coreplugin_dynamic_loader
    │   └── libdia_coreplugin_dynamic_loader_d.so
    ├── dia_coreplugin_ecureset
    │   └── libdia_coreplugin_ecureset_d.so
    ├── dia_coreplugin_engine
    │   └── libdia_coreplugin_engine_d.so
    ├── dia_coreplugin_props
    │   └── libdia_coreplugin_props_d.so
    ├── dia_coreplugin_routines
    │   └── libdia_coreplugin_routines_d.so
    ├── dia_coreplugin_security
    │   └── libdia_coreplugin_security_d.so
    ├── dia_coreplugin_srvhdl_internal
    │   └── libdia_coreplugin_srvhdl_internal_d.so
    ├── dia_coreplugin_udd
    │   └── libdia_coreplugin_udd_d.so
    ├── dia_coreplugin_updownload
    │   └── libdia_coreplugin_updownload_d.so
    ├── dia_plugin_persistence
    │   └── libdia_plugin_persistence_d.so
    └── dia_ukernel
        └── libdia_ukernel_d.so
```

## Flat Directory Structure

```
/your/directory
├── yourINCDirectory
│   ├── dia_ActiveObject.h
│   ├── dia_Adapter.h
│   ├── dia_AdapterLoggerCustom.h
│   ├── dia_AdapterLoggerDefault.h
│   └── ...
│   ├── doipcommon
│   │   ├── dia_DoipConfiguration.h
│   |   └── ...
│   └── doipserver
│       ├── DoIP_Channel.h
│       └── ...
└── yourLIBDirectory
    ├── libdia_coreadapter_trace_d.so
    ├── libdia_coreplugin_dem_base_d.so
    ├── libdia_coreplugin_dem_srvhdl_d.so
    ├── libdia_coreplugin_doip_d.so
    ├── libdia_coreplugin_dynamic_loader_d.so
    ├── libdia_coreplugin_ecureset_d.so
    ├── libdia_coreplugin_engine_d.so
    ├── libdia_coreplugin_props_d.so
    ├── libdia_coreplugin_routines_d.so
    ├── libdia_coreplugin_security_d.so
    ├── libdia_coreplugin_srvhdl_internal_d.so
    ├── libdia_coreplugin_udd_d.so
    ├── libdia_coreplugin_updownload_d.so
    ├── libdia_plugin_persistence_d.so
    └── libdia_ukernel_d.so
```