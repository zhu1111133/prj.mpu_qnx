==========================================
building blocks and interfaces - overview
==========================================

A static view for building blocks and interfaces to other FunctionalClusters

- grey   : static libraries from other Functional FunctionalClusters
- green  : Functional FunctionalClusters
- blue   : Plugins for STM
- orange : fixed STM sub-components

      .. uml::

        package DIA {
            component DiagnosticManager as CDM #green
        }
        package UCM {
            component UpdateAndConfigurationManager as CUCM #green
        }
        package NM {
            component NetworkManager as CNM #green
            interface NetworkHandleRequest as NHR #orange
            interface NetworkHandleState as NHS #orange
        }

       package PHM {
           component PlatformHealthManager as CPHM #green
        }

        package PER {
            component Persistency as CPER #green
        }

        package EXM {
            component ExecutionManager as CEXM #green
        }

        package Application {
            component AdaptiveApplication as AA #green
        }

        package STM {
            interface OSMNotifierIF as OSMOUTIF #blue
            interface CM_OSMStateRequestIF as CMOSMIF #blue
            interface ComponentStateStatusIF as CSS #blue

            component [librb-diag] as libdia #grey
            interface DiagnosticMonitorIF as DMIF #blue
            component ComponentManager as CM #orange
            interface ComponentStateRequestIF as CSR #blue

            interface DiagnosticConversationIF as DCIF #blue
            component OperationalStateManager as OSM #orange
            component StartupManager as SM #orange
            component FunctionGroupManager as FGM #orange
            component FunctionGroup as FG #blue
            ' #green|red
            interface StateClientIF as STATEIF #orange
            component [librb-stateclient] as libstate #grey

            component EventHandler as EH #orange
            component NetworkManager as STM_NM #blue
            component PluginManager as PM #orange
            component ECUCFG as ECUCFG #orange
            component SupervisionHandler as SH #blue
            component RecoveryAction as RA #blue

            interface GetPersitencyValueIF as PERIF #orange
            component [librb-per] as libper #grey

            interface RecoveryHandler as RH #blue
            component [librb-phm-recovery-notification] as libnotphm #grey

            interface ReportCheckpoint as CP #blue
            component [librb-phm] as libphm #grey

            interface DiagnosticResetIF as DRIF #blue


            interface ExecutionClientIF as EXMIF #orange
            component [librb-executionclient] as libexm #grey
            interface UpdateRequestIF as URIF #blue
            interface FGTriggerInOutIF as FGIF #blue
        }


        DIA -[hidden]right- STM
        STM -[hidden]right- Application
        OSMOUTIF -[hidden]right- CMOSMIF
        CMOSMIF -[hidden]right- CSS
        OSMOUTIF --- OSM
        CMOSMIF --- OSM
        CMOSMIF -- CM

        CM <.down. SM
        CM -( CSS
        CM -right- CSR
        CSS - AA
        CSR )-right- AA


        DMIF -[hidden]down- DCIF
        DCIF -[hidden]down- DRIF
        DRIF -[hidden]down- URIF
        
        CDM - libdia
        libdia -right- DMIF
        libdia - DCIF
        libdia - DRIF

        DCIF - OSM
        OSM -[hidden]right- SM
        SM .right.> FGM
        FGM .right.> FG
        FG -( STATEIF
        STATEIF - libstate
        libstate -right- CEXM
        libstate -[hidden]down- FGIF
        FGIF -[hidden]down- libexm
        EXMIF - libexm
        libexm - CEXM
        DMIF )- CM
        '       DMIF )- FG
        FG - FGIF
        OSM --( DRIF
        '       DRIF )-- FGM
        DIA -[hidden]down-- UCM
        UCM -- URIF
        OSM ---( URIF
        FGM ---( URIF

        FG <.down... RA
        RA -down-( RH
        RH -down- libnotphm
        libnotphm -down- CPHM

        FGM -[hidden]down-- ECUCFG
        ECUCFG -[hidden]down- SH
        SH -down-( CP
        CP -down- libphm
        libphm -- CPHM


        libexm -[hidden]down- STM_NM
        STM_NM -( NHR
        STM_NM -( NHS
        NHR - CNM
        NHS -- CNM
        FG <...> STM_NM
        
        FG ..> ECUCFG
        ECUCFG <.. RA
        ECUCFG <.. STM_NM

        OSM -down----( PERIF
        '        SM ----( PERIF
        PERIF -down- libper
        libper -down- CPER

        SM -[hidden]down- EH
        EH -[hidden]down- PM        