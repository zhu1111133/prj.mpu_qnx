Public Interfaces
#################

.. pub_if:: AccessControlList
    :id: PUB_ACCESS_CONTROL_LIST
    :status: accepted
    :safety_level: ASIL-B
    :realized_by: SC_PIPC_PSX

    API:
    """"

    .. doxygenclass:: pipc::psx::AccessControlList
       :project: PIPC
       :members:

.. pub_if:: MappedPtr
    :id: PUB_MAPPED_PTR
    :status: accepted
    :safety_level: ASIL-B
    :realized_by: SC_PIPC_SHMEM

    API:
    """"

    .. doxygenclass:: pipc::shmem::MappedPtr
       :project: PIPC
       :members:

.. pub_if:: Socket
    :id: PUB_SOCKET
    :status: accepted
    :safety_level: ASIL-B
    :realized_by: SC_PIPC_PIMP

    API:
    """"

    .. doxygenclass:: pipc::pimp::internal::SocketBase
       :project: PIPC
       :members:

    .. doxygenclass:: pipc::pimp::Socket
       :project: PIPC
       :members:

    .. doxygenclass:: pipc::pimp::Socket< MaxPayload, N, true >
       :project: PIPC
       :members:
