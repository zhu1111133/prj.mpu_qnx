..
   (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Meta Info
=========

The :code:`ara::diag::MetaInfo` class specifies a mechanism to provide meta information,
i.e. from transport protocol layer to an interested application or between different core plugins.

:code:`MetaInfo` is added as attributes to the :code:`ukernel::Message` class.
Most of these attributes are added to the Message in function :code:`CommChannelDoIP::vRxIndication`.


.. table:: MetaInfo provided to :code:`ukernel::Message`

  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | MetaInfo                     | Type                | Description                                                           |
  +==============================+=====================+=======================================================================+
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | TesterAddress                | :code:`uint16_t`    | Address of the Tester, i.e. SourceAddress.                            |
  |                              |                     | Also filled by :code:`engine` plugin                                  |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | TargetAddress                | :code:`uint16_t`    | Address of the Target, i.e. own address.                              |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | FunctionalAddressed          | :code:`bool`        | True means FunctionalAddressed, false means PhysicalAddressed.        |
  |                              |                     | Also filled by :code:`engine` plugin.                                 |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | RequestHandle                | :code:`uint64_t`    | Unique counter to identify a message in the system.                   |
  |                              |                     | The counter usually increases in steps 1.                             |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | SerialNum                    | :code:`uint64_t`    | Unique counter to identify a message in the system. Contrarily to     |
  |                              |                     | RequestHandle this increases by 1 with every copy of a message.       |
  |                              |                     | Used within :code:`DoIP` plugin to determine RequestHandle.           |
  |                              |                     | Filled by :code:`ukernel` plugin.                                     |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | LocalIPAddress               | :code:`std::string` | Local IP address                                                      |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | LocalPortNumber              | :code:`uint16_t`    | Local port number                                                     |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | RemoteIPAddress              | :code:`std::string` | Remote IP address                                                     |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | RemotePortNumber             | :code:`uint16_t`    | Local port number                                                     |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | TesterPriority               | :code:`uint8_t`     | Priority of the tester.                                               |
  |                              |                     | Also filled by :code:`engine` plugin and :code:`roe` plugin.          |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | MaximumMessageLength         | :code:`uint8_t`     | Maximum allowed length of a message.                                  |
  |                              |                     | Also filled by :code:`engine` plugin.                                 |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | SuppressResponse             | :code:`bool`        | True meanse the response shall be suppressed,                         |
  |                              |                     | false means the response shall be sent.                               |
  |                              |                     | Used within :code:`DoIP` plugin.                                      |
  |                              |                     | Filled by :code:`engine` plugin.                                      |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | CanceledRequest              | :code:`bool`        | True means that request has been cancelled,                           |
  |                              |                     | False means the request is still active.                              |
  |                              |                     | Used within :code:`DoIP` plugin.                                      |
  |                              |                     | Filled by :code:`engine` plugin.                                      |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | CallingSendInternalResponse  | :code:`bool`        | True means the request has been an internal request and therefore no  |
  |                              |                     | response needs to be sent.                                            |
  |                              |                     | False means the request is an external request which needs to be      |
  |                              |                     | responded.                                                            |
  |                              |                     | Used within :code:`DoIP` plugin.                                      |
  |                              |                     | Filled by :code:`engine` plugin.                                      |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | bDoesNotAffectTheS3Timer     | :code:`bool`        | True means the S3 timer is not affected by the message.               |
  |                              |                     | False means the request is affected by the message.                   |
  |                              |                     | Not used by :code:`DoIP` plugin.                                      |
  |                              |                     | Used within :code:`engine` plugin.                                    |
  |                              |                     | Filled by :code:`roe` plugin.                                         |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
  | ResponsePendingSent          | :code:`bool`        | True means that response pending message has been sent.               |
  |                              |                     | False means that a response pending message has not been sent.        |
  |                              |                     | Currently not used by :code:`DoIP` plugin or any other plugin.        |
  |                              |                     | Filled by :code:`engine` plugin.                                      |
  +------------------------------+---------------------+-----------------------------------------------------------------------+
