******************
NM Components
******************

The Adaptive Network Management (NM) is intended to work independent of the communication stack used. Its main purpose is to coordinate the transition between normal operation and bus-sleep mode of the underlying networks (physical and partial networks).

.. uml:: /docs/architecture/big_picture.plantuml

.. sw_comp:: logging
    :id: SC_NM_LOGGING
    :status: accepted

    Perform log output related.

.. sw_comp:: main
    :id: SC_NM_MAIN
    :status: accepted

    The main function starts here.

.. sw_comp:: network_management
    :id: SC_NM_NETWORK_MANAGEMENT
    :status: accepted

    Performs processing such as creating Skelton and reading Config files.

.. sw_comp:: states
    :id: SC_NM_STATES
    :status: accepted

    Main code of channel operation mode.

.. sw_comp:: nm_message
    :id: SC_NM_MESSAGE
    :status: accepted

    Perform message-related tasks such as creating NMMessages and filtering actions.

.. sw_comp:: udp
    :id: SC_NM_UDP
    :status: accepted

    Sends and receives UDP communication.