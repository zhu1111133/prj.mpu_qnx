.. _swcdd-introduction-to-the-subsystem:

Introduction to the Subsystem / Component
=========================================

.. Tip::

    A short description of the subsystem is provided in this chapter.
    Also a context diagram will be helpful to show how the subsystem is
    embedded to the remaining system. As the static architecture will be
    documented in chapter
    :ref:`swcdd-static-software-architecture-and-deployment-to-SW-domains`,
    in this introduction only a rough overview shall be given to help
    the reader understanding the context.

Context  
-------

==========
SOC EvM
==========
- collect all Events from SOC, then send to Master MCU.
- recieve reaction list from Master MCU every 10ms then send to FCT module in ASW in SOC domain.

It has 3 components:

===================== =================================================================================================
Component             MainResponsibility
===================== =================================================================================================
evmDispacther         evmDispacther is responsible for sending Events which come from SOC to MCU, and receive reaction 
                      list from MCU to  SOC. 
rbEvM                 rbEvM is responsible for receiving events reporting from each components and notify the reaction 
                      list to ASW module. 
evmDebounce           evmDebounce is responsible for events debounce which come from SOC.If the event reported as 
                      mature event, it will not do the debounce.
===================== =================================================================================================

==========
MCU EvM
==========

Diagnostic module in mcu has 8 components: 

====================================== =================================================================================================
Component                               MainResponsibility
====================================== =================================================================================================
evmDispatcher                           wrapper of Rx and Tx interface of INC; distribute einc rx msg according to msg id
EvM_EventHandler                        1.receive and process event list from main domain;
                                    
                                        2.provide ram buffer for last reported status and source node of soc and fusa events;

                                        3.refresh buffred event status when needed, like enable condition fulfilled, 0x85/0x14 processed;

                                        4.set pass for current-fail soc events when soc-reset happen;

                                        5.send ITC list when requested by soc, or when event status change

EvM_EnableCondition                     1.cyclically polling enable condition status and set to DEM;

                                        2.bypass control of all enable condition polling

EvM_EventInjection                      1.switch control of DEM test mode;

                                        2.inject event according to a array variable in ram;

                                        3.inject a event by writing did

EvM_EventMask                           1.processing of read/write mask of configured events;
evmFidHandler                           1.update fid list;

                                        2.provide interface for gethering fid list;

                                        3.cyclically send fid list to soc
evmHandler                              1.individual enable condition monitoring;
                                        
                                        2.reaction-fid mapping;

                                        3.oem specific features
asw interaction                         1.receive and process event list from mcu asw
====================================== =================================================================================================