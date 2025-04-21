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

===============
VariantServer
===============
This is a Adaptive Application running in Adaptive Autosar environment, This module primarily serves to receive calibration information, 
variable information, and data stored by persistency from other modules, and to write this information to partition. Additionally, 
it provides the interfaces for other modules to read.
includeing 3 components: ComVariantServer, CalirationServer and PersistencyServer.

===================== =================================================================================================
Component             MainResponsibility
===================== =================================================================================================
ComVariantServer      The R core sends configuration words and other information to the A core, which is sent to the 
                      Exe_EincServer through the Variant module using INC Wrapper, and then to the Exe_EinServer 
                      module. Other modules actively obtain from the ComVariantServer module.
CalirationServer      The Calibration module is the calibration function of the vehicle production line. It sends the 
                      calibration data to ARACOM_Gateway, forwards it to calirationServer, and calls ARA_PER to write
                      it to the partition. This part is mainly the storage of the camera’s external parameters.
                      (The camera’s internal parameter storage is stored by the Camera servers through ARACOM_Gateway).
PersistencyServer     Storing data to partition, Provide data backup and recovery mechanisms.
===================== =================================================================================================

See the `Persistency documentation <http://rb-xccp-documentation.apac.bosch.com/middletrim_xccn/architecture/swad/swad_05_architectural_design.html#persistency>`_ and `calibration document <http://rb-xccp-documentation.apac.bosch.com/middletrim_xccn/architecture/swad/swad_05_architectural_design.html#calibration>`_ for more details.
