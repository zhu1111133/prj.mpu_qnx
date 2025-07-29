###############################################################
PIPC-SA (Standalone) SWS Requirements for Shared Memory Mapping
###############################################################

Shared Memory Handling
======================

.. sw_req:: Default allocation of shared memory segments
   :id: SWS_PIPC_SA_00064
   :status: verified
   :satisfied_by: SC_PIPC_SHMEM
   :safety_level: ASIL-B
   :securityrelevant: false

   The default path to allocate shared memory :term:`Segments<Segment>` shall be */dev/shm* (linux) and */dev/shmem* (qnx).

   .. verify:: Shared memory segments are allocated in */dev/shmem*
      :id: VC_SWS_PIPC_SA_00064

      Verify that the shared memory :term:`Segments<Segment>` are allocated in */dev/shm* (linux) and */dev/shmem* (qnx).


.. sw_req:: Shared memory segment size 
   :id: SWS_PIPC_SA_00046
   :status: verified
   :satisfied_by: SC_PIPC_SHMEM
   :safety_level: ASIL-B
   :securityrelevant: false

    The shared memory shall be allocated depending on the size which is required by the user as a compile time *value*.
    The user shall require the shared memory according to :need:`SWS_PIPC_SA_00012`. Failures shall be handled according to :need:`SWS_PIPC_SA_00013`.

   .. verify:: Required shared memory can be allocated.
      :id: VC_SWS_PIPC_SA_00046

      Shared memory is allocated with different maximum :term:`Segment<Segment>` sizes.


MappedPtr API Specification
===========================

.. sw_req:: Public create method
   :id: SWS_PIPC_SA_00044
   :status: verified
   :satisfied_by: SC_PIPC_SHMEM
   :safety_level: ASIL-B
   :securityrelevant: false

   A shared memory access object shall provide the functionality to reserve
   shared memory.

   .. _tab_parameters_SWS_PIPC_SA_00044:

   +-------------------+------------------------------------------------------------------------------------+
   | **Name**          | create                                                                             |
   +-------------------+------------------------------------------------------------------------------------+
   | **NameSpace**     | pipc_sa::shmem                                                                     |
   +-------------------+------------------------------------------------------------------------------------+
   | **Description**   | This method creates a shared memory object. :term:`Segment<Segment>`               |
   |                   | is available.                                                                      |
   +-------------------+------------------------------------------------------------------------------------+
   | **Noexcept**      | true                                                                               |
   +-------------------+------------------------------------------------------------------------------------+
   | **Parameter**     | mode                                                                               |
   |                   +-------------------+----------------------------------------------------------------+
   |                   | **Description**   | The file mode of the created connection point.                 |
   |                   |                   | Refer to :need:`SWS_PIPC_SA_00048`.                            |
   |                   |                   +----------------------------------------------------------------+
   |                   | **Type**          | mode_t                                                         |
   |                   |                   +----------------------------------------------------------------+
   |                   |                   | IN                                                             |
   |                   +-------------------+----------------------------------------------------------------+
   |                   | args                                                                               |
   |                   +-------------------+----------------------------------------------------------------+
   |                   | **Description**   | Arguments of type T to be used to allocate a                   |
   |                   |                   | new Object T(Args...) in a new shared memory                   |
   |                   |                   | :term:`Segment<Segment>`.                                      |
   |                   |                   +----------------------------------------------------------------+
   |                   | **Type**          | Args&&... (generic pointer type)                               |
   |                   |                   +----------------------------------------------------------------+
   |                   |                   | IN                                                             |
   +-------------------+-------------------+----------------------------------------------------------------+
   | **Return Type**   | ReturnCode::kOk if the reservation was successful                                  |
   |                   +------------------------------------------------------------------------------------+
   |                   | Error                                                                              |
   +-------------------+------------------------------------------------------------------------------------+

   (:need:`SWS_PIPC_SA_00045`)

   .. verify:: Reservation of shared memory is possible
      :id: VC_SWS_PIPC_SA_00044

      A user application successfully creates an object for shared memory access (for different types). 
      It is then possible to reserve the memory for the shared memory object (for different types). 
      It is recommended to test different variations of the parameters. See the table `tab_parameters_SWS_PIPC_SA_00044`_.


MappedPtr behavior
==================

.. sw_req:: MappedPtr shall allocate shared memory 
   :id: SWS_PIPC_SA_00025
   :status: verified
   :satisfied_by: SC_PIPC_SHMEM
   :safety_level: ASIL-B
   :securityrelevant: false

   MappedPtr shall be used to allocate shared memory for a custom data type T.
   The parameter shall be a compile time parameter.

   .. uml:: sequence/sws_pipc_sa_00025.puml

   .. verify:: Usage of a shared memory access object is possible
      :id: VC_SWS_PIPC_SA_00025
      
      A user application can use a shared memory access object as a MappedPtr for different types.
      

.. sw_req:: MappedPtr shall provide shared memory
   :id: SWS_PIPC_SA_00028
   :status: verified
   :satisfied_by: SC_PIPC_SHMEM
   :safety_level: ASIL-B
   :securityrelevant: false

   MappedPtr shall provide an existing shared memory object.

   .. uml:: sequence/sws_pipc_sa_00028.puml

   .. verify:: Getting a pointer to shared memory object is possible
      :id: VC_SWS_PIPC_SA_00028
      
      A user application creates a shared memory access object successfully. Afterwards
      it reserves or opens the storage for the shared memory object. 
      It is then possible to get a pointer to the shared memory object.


Thread Safety
-------------

.. sw_req:: Concurrent creation of a memory mapping
   :id: SWS_PIPC_SA_00053
   :status: verified
   :satisfied_by: SC_PIPC_SHMEM
   :safety_level: ASIL-B
   :securityrelevant: false

   The creation of a shared memory :term:`Segment<Segment>` shall fail if a :term:`Segment<Segment>` with the same identifier already exists on the operating system.

   .. verify:: MappedPtr::create is thread-safe
      :id: VC_SWS_PIPC_SA_00053

      The creation of MappedPtr is atomic and returns either success or error.


.. sw_req:: Concurrent opening of a memory mapping
   :id: SWS_PIPC_SA_00054
   :status: verified
   :satisfied_by: SC_PIPC_SHMEM
   :safety_level: ASIL-B
   :securityrelevant: false

   Multiple *MappedPtr* instances that open a memory mapping with the same identifier shall be supported.

   .. verify:: MappedPtr::open is thread-safe
      :id: VC_SWS_PIPC_SA_00054

     Multiple *MappedPtr* instances of an existing memory mapping with the same identifier are opened concurrently. All *MappedPtr* instances shall point to the same content.
