#################
Public Interfaces
#################

***********
Logger APIs
***********

.. pub_if:: Logger Interfaces
    :id: PUB_ARA_LOG_LOGGER
    :status: accepted
    :safety_level: ASIL-B
    :realized_by: SC_LOG_ADAPTER_R21-11

    Overview
    ========

    This constitutes a logical modelling of all public interfaces from the Logger class. These APIs act as an interaction
    point with a single logging context/Logger instance.

    Realization
    ===========

    .. needflow:: Realization of Logger Interfaces
        :filter: ('PUB_ARA_LOG_LOGGER' == id) or ('PUB_ARA_LOG_LOGGER' in realized_by_back)
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    API
    ===

    .. doxygenclass:: ara::log::Logger
       :project: dev-aap-ara-log
       :members:
       :outline:


**************
LogStream APIs
**************

.. pub_if:: LogStream Interfaces
    :id: PUB_ARA_LOG_LOGSTREAM
    :status: accepted
    :safety_level: ASIL-B
    :realized_by: SC_LOG_ADAPTER_R21-11

    Overview
    ========

    This constitutes a logical modelling of all public interfaces from the LogStream class. These APIs acts as an interaction
    point for users wishing to generate log messages that are associated with a specific context/Logger instance.

    Realization
    ===========

    .. needflow:: Realization of Logstream Interfaces
        :filter: ('PUB_ARA_LOG_LOGSTREAM' == id) or ('PUB_ARA_LOG_LOGSTREAM' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    API
    ===

    .. doxygenclass:: ara::log::LogStream
       :project: dev-aap-ara-log
       :members-only:


************
Logging APIs
************

.. pub_if:: Logging Interfaces
    :id: PUB_ARA_LOG_LOGGING
    :status: accepted
    :safety_level: ASIL-B
    :realized_by: SC_LOG_ADAPTER_R21-11

    Overview
    ========

    This constitutes a logical modelling of all non-member/non-class public interfaces from the LOG cluster. These
    APIs act as an interaction point for users with the entire ara-log library, for all events outside the scope of
    a particular logging context/Logger instance.

    Realization
    ===========

    .. needflow:: Realization of Logging Interfaces
        :filter: ('PUB_ARA_LOG_LOGGING' == id) or ('PUB_ARA_LOG_LOGGING' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    API
    ===

    .. doxygenfile:: logger.h
       :project: dev-aap-ara-log
       :sections: func innernamespace


************************
Synchronous Dispatch API
************************

.. pub_if:: Sync Interface
    :id: PUB_ARA_LOG_SYNC
    :status: accepted
    :safety_level: ASIL-B
    :realized_by: SC_LOG_CORE

    Overview
    ========

    This constitutes a logical modelling of the Synchronous message delivery API, which is responsible for flushing all
    currently buffered log messages within the process context **ONLY** if a ``LogSink`` of type "Console" is configured.

    Realization
    ===========

    .. needflow:: Realization of Sync Interface
        :filter: ('PUB_ARA_LOG_SYNC' == id) or ('PUB_ARA_LOG_SYNC' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    API
    ===

    .. doxygenfunction:: ara::log::Sync()
       :project: dev-aap-ara-log


**********************************
Initialization & De-initialization
**********************************

Initialization of the Logging service
=====================================

.. uml:: diagrams/public-interfaces/pubif_initialization.puml

De-initialization of the Logging service
========================================

.. uml:: diagrams/public-interfaces/pubif_deinitialization.puml
