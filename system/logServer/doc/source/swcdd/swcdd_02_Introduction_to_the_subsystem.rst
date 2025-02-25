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
It has 4 components:

===================== =================================================================================================
Component             MainResponsibility
===================== =================================================================================================
LogManagemenetServer  This component communication wiith diag module，receive log collection requests from diag module.
                      If receive log collection requests,it should compress and process logs according to rules, 
		      and return relevant information to the diag module.
ShadowLogServer       This component is designed to handle special log collection requests.When receive the request, it
                      it should gather lastest two log ,compress and process logs according to rules, then return 
		      relevant informatioin to the diag module.
LogServerMcu          This component is designed to collect logs from MCU.
LogServerFSI          This component is designed to collect logs from system.
===================== =================================================================================================

