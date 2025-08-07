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

=====
MDiag
=====
This is a Adaptive Application running in Adaptive Autosar environment, handling UDS requests which forwarded by rb-dm(Adaptive Platform Daignostic Server deamon). 
It is managed by exm and stm. And it will be start by exm in all sysmode(except verify) switched by stm.

It has 5 components:

===================== =================================================================================================
Component             MainResponsibility
===================== =================================================================================================
Dispatcher            This component communication between diag module . The Dispatcher component is 
                      responsible for sending requests to and collect response of corresponding domains. 
                      This component could be a platform component and has very little difference depending 
                      on different customers.
rbDiag                In rbDiag component, DiagServer is responsible for receiving UDS requests from rb-dm, 
                      and process the did/rid/base diagnostic service. rbDiagHandlers is responsible for 
                      handling UDS requests which are non customer requirements. For example: Production Test cases. 
                      Dv Test cases etc. In this module, the implementation is divided by module type such as Camera, 
                      power LCM etc. This component could be a platform component and very little difference depending 
                      on different customers.
DiagClients           DiagClients component mainly responsible for interacting with other processes within the main 
                      domain, obtaining relevant information and triggering related functions, mainly at the interface 
                      layer, isolating external dependencies of internal modules. After the interface platform is 
                      implemented, this module can be adapted to the platform.
secDiag               SecDiag is responsible for handling UDS 27 requests in different sessions. Currently for our project
custDiag              CustDiag is responsible for handling UDS requests which are based on customer requirements. 
                      For example: Calibration, DoIP Update, Versions etc. In this component, the implementation is 
                      divided by module type such as Camera, SW/HW Version etc. This component could be remarkedly 
                      variable between different customers SW.
===================== =================================================================================================

========
MCU Diag
========

Diagnostic module in mcu has 4 components: DiagSeriveHandler and DiagAppHandler.

====================================== =================================================================================================
Component                               MainResponsibility
====================================== =================================================================================================
DiagServiceHandler                      Overall dispatcher of inc diag request/response

                                        1.Receice diag request from soc and then send to diag app swc.

                                        2.Receive diag request(read/write did/rid) from diag app swc and translate  to inc message, then send by inc wrapper.

                                        3.Receive diag response from soc and decode inc message, then send to diag app swc.
DiagAppHandler                          1.Implement the services that provide the diagnostic data or execute the routine requested.

                                        2.Will be involved by DiagServiceHandler

                                        3.Interface with other components to get information or set operation.
DCM(Diagnostic Communication Manager)   1.Manages diagnostic data flow.

                                        2.session control.

                                        3.Security access state control.

                                        4.Service permission check(Session, Security level, preconditon..).

                                        5.Involve relevant SW to handle the command and return response.
DEM(Diagnostics Event Manager)          1.Process and store Diagnostic Trouble Codes

                                        2.API to Set DTC status

                                        3.API to DCM to read out fault information

                                        4.API to DCM to Clear fault information

                                        5.Make use of NvM API to store DTCs  
====================================== =================================================================================================