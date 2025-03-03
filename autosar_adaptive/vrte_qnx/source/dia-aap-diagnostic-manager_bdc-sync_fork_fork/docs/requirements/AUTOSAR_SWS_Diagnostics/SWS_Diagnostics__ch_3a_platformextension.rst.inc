Platform Extension API (normative)
==================================

The focus of the APIs in this section are for OEM-specific platform extensions. The abstraction of the interfaces is
lower which could lead to a higher machine dependency.


C++ UDS Transportlayer API Interfaces
-------------------------------------

This chapter lists all provided and required C++ API interfaces of the `DM`_ for interaction with a UDS Transportlayer
implementation.


UDS Transportlayer Types
^^^^^^^^^^^^^^^^^^^^^^^^


uds_transport::ByteVector
"""""""""""""""""""""""""

.. sw_req:: SWS_DM_00338
   :id: SWS_DM_00338
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+--------------------------------------------------------+
   | **Kind:**         | type alias                                             |
   +-------------------+--------------------------------------------------------+
   | **Symbol:**       | ByteVector\ _`ara::diag::uds_transport::ByteVector`    |
   +-------------------+--------------------------------------------------------+
   | **Scope:**        | namespace ara::diag::uds_transport                     |
   +-------------------+--------------------------------------------------------+
   | **Derived from:** | ara::core::Span<uint8_t>                               |
   +-------------------+--------------------------------------------------------+
   | **Syntax:**       | ``using ByteVector = ara::core::Span<uint8_t>;``       |
   +-------------------+--------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/uds_transport/protocol_types.h"     |
   +-------------------+--------------------------------------------------------+
   | **Description:**  | This is the type of ByteVector.                        |
   +-------------------+--------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00338
      
      Verify if
      1) the ara::diag::uds_transport types are provided and handled properly
   

uds_transport::ChannelID
""""""""""""""""""""""""

.. sw_req:: SWS_DM_00337
   :id: SWS_DM_00337
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+-------------------------------------------------------+
   | **Kind:**         | type alias                                            |
   +-------------------+-------------------------------------------------------+
   | **Symbol:**       | ChannelID\ _`ara::diag::uds_transport::ChannelID`     |
   +-------------------+-------------------------------------------------------+
   | **Scope:**        | namespace ara::diag::uds_transport                    |
   +-------------------+-------------------------------------------------------+
   | **Derived from:** | uint32_t                                              |
   +-------------------+-------------------------------------------------------+
   | **Syntax:**       | ``using ChannelID = uint32_t;``                       |
   +-------------------+-------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/uds_transport/protocol_types.h"    |
   +-------------------+-------------------------------------------------------+
   | **Description:**  |                                                       |
   +-------------------+-------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00337
      
      Verify if
      1) the ara::diag::uds_transport types are provided and handled properly
   

uds_transport::Priority
"""""""""""""""""""""""

.. sw_req:: SWS_DM_00451
   :id: SWS_DM_00451
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+-------------------------------------------------------+
   | **Kind:**         | type alias                                            |
   +-------------------+-------------------------------------------------------+
   | **Symbol:**       | Priority\ _`ara::diag::uds_transport::Priority`       |
   +-------------------+-------------------------------------------------------+
   | **Scope:**        | namespace ara::diag::uds_transport                    |
   +-------------------+-------------------------------------------------------+
   | **Derived from:** | uint8_t                                               |
   +-------------------+-------------------------------------------------------+
   | **Syntax:**       | ``using Priority = uint8_t;``                         |
   +-------------------+-------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/uds_transport/protocol_types.h"    |
   +-------------------+-------------------------------------------------------+
   | **Description:**  |                                                       |
   +-------------------+-------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00451
      
      Verify if
      1) the ara::diag::uds_transport types are provided and handled properly
   

uds_transport::ProtocolKind
"""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00452
   :id: SWS_DM_00452
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+------------------------------------------------------------+
   | **Kind:**         | type alias                                                 |
   +-------------------+------------------------------------------------------------+
   | **Symbol:**       | ProtocolKind\ _`ara::diag::uds_transport::ProtocolKind`    |
   +-------------------+------------------------------------------------------------+
   | **Scope:**        | namespace ara::diag::uds_transport                         |
   +-------------------+------------------------------------------------------------+
   | **Derived from:** | ara::core::String                                          |
   +-------------------+------------------------------------------------------------+
   | **Syntax:**       | ``using ProtocolKind = ara::core::String;``                |
   +-------------------+------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/uds_transport/protocol_types.h"         |
   +-------------------+------------------------------------------------------------+
   | **Description:**  |                                                            |
   +-------------------+------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00452
      
      Verify if
      1) the ara::diag::uds_transport types are provided and handled properly
   

uds_transport::UdsMessageConstPtr
"""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00304
   :id: SWS_DM_00304
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**         | type alias                                                                                                             |
   +-------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**       | UdsMessageConstPtr\ _`ara::diag::uds_transport::UdsMessageConstPtr`                                                    |
   +-------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**        | namespace ara::diag::uds_transport                                                                                     |
   +-------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Derived from:** | std::unique_ptr<const UdsMessage, std::function<void(const UdsMessage\*)> >                                            |
   +-------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``using UdsMessageConstPtr = std::unique_ptr<const UdsMessage, std::function<void(const UdsMessage*)> >;``             |
   +-------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/uds_transport/uds_message.h"                                                                        |
   +-------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description:**  | This is the unique_ptr for constant UdsMessages containing a custom deleter as provided by the generic/core DM part    |
   |                   | towards the UdsTransportLayer-Plugin.                                                                                  |
   +-------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**        | How the exact typedef for UdsMessageConstPtr looks like, is up to the DM product vendor. I.e. how f.i. the deleter     |
   |                   | signature looks like ... basically the minimal agreement is: UdsMessageConstPtr shall behave like a                    |
   |                   | std::unique_ptr<const UdsMessage>!                                                                                     |
   +-------------------+------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00304
      
      Verify if
      1) the ara::diag::uds_transport types are provided and handled properly
   

uds_transport::UdsMessagePtr
""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00303
   :id: SWS_DM_00303
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**         | type alias                                                                                                                 |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**       | UdsMessagePtr\ _`ara::diag::uds_transport::UdsMessagePtr`                                                                  |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**        | namespace ara::diag::uds_transport                                                                                         |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Derived from:** | std::unique_ptr<UdsMessage, std::function<void(UdsMessage\*)> >                                                            |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``using UdsMessagePtr = std::unique_ptr<UdsMessage, std::function<void(UdsMessage*)> >;``                                  |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/uds_transport/uds_message.h"                                                                            |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Description:**  | This is the unique_ptr for UdsMessages containing a custom deleter as provided by the generic/core DM part towards the     |
   |                   | UdsTransportLayer-Plugin.                                                                                                  |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**        | How the exact typedef for UdsMessagePtr looks like, is up to the DM product vendor. I.e. how f.i. the deleter signature    |
   |                   | looks like ... basically the minimal agreement is: UdsMessagePtr shall behave like a std::unique_ptr<UdsMessage>!          |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00303
      
      Verify if
      1) the ara::diag::uds_transport types are provided and handled properly
   

uds_transport::UdsTransportProtocolHandlerID
""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00336
   :id: SWS_DM_00336
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+----------------------------------------------------------------------------------------------+
   | **Kind:**         | type alias                                                                                   |
   +-------------------+----------------------------------------------------------------------------------------------+
   | **Symbol:**       | UdsTransportProtocolHandlerID\ _`ara::diag::uds_transport::UdsTransportProtocolHandlerID`    |
   +-------------------+----------------------------------------------------------------------------------------------+
   | **Scope:**        | namespace ara::diag::uds_transport                                                           |
   +-------------------+----------------------------------------------------------------------------------------------+
   | **Derived from:** | uint8_t                                                                                      |
   +-------------------+----------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``using UdsTransportProtocolHandlerID = uint8_t;``                                           |
   +-------------------+----------------------------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/uds_transport/protocol_types.h"                                           |
   +-------------------+----------------------------------------------------------------------------------------------+
   | **Description:**  | UdsTransportProtocolHandler are flexible "plugins", which need an identification.            |
   +-------------------+----------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00336
      
      Verify if
      1) the ara::diag::uds_transport types are provided and handled properly
   

UdsMessage Class
^^^^^^^^^^^^^^^^

.. sw_req:: SWS_DM_00291
   :id: SWS_DM_00291
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +------------------+---------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | class                                                                                                                     |
   +------------------+---------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | UdsMessage\ _`ara::diag::uds_transport::UdsMessage`                                                                       |
   +------------------+---------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::diag::uds_transport                                                                                        |
   +------------------+---------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``class UdsMessage {...};``                                                                                               |
   +------------------+---------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/diag/uds_transport/uds_message.h"                                                                           |
   +------------------+---------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | class represents an UDS message exchanged between DM generic core (UdsTransportProtocolMgr) and a specific                |
   |                  | implementation of UdsTransportProtocolHandler on diagnostic request reception path or diagnostic response transmission    |
   |                  | path.                                                                                                                     |
   |                  |                                                                                                                           |
   |                  | UdsMessage provides the storage for UDS requests/responses. Instances of UdsMessage (with optimized resource              |
   |                  | allocation) are only created by DM generic core. UdsTransportProtocolHandler read/write on it.                            |
   +------------------+---------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00291
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   

.. _chap_3a_Types__99a0ae3b:

Types
"""""


uds_transport::UdsMessage::Address
""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00293
   :id: SWS_DM_00293
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+--------------------------------------------------------------+
   | **Kind:**         | type alias                                                   |
   +-------------------+--------------------------------------------------------------+
   | **Symbol:**       | Address\ _`ara::diag::uds_transport::UdsMessage::Address`    |
   +-------------------+--------------------------------------------------------------+
   | **Scope:**        | class ara::diag::uds_transport::UdsMessage                   |
   +-------------------+--------------------------------------------------------------+
   | **Derived from:** | uint16_t                                                     |
   +-------------------+--------------------------------------------------------------+
   | **Syntax:**       | ``using Address = uint16_t;``                                |
   +-------------------+--------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/uds_transport/uds_message.h"              |
   +-------------------+--------------------------------------------------------------+
   | **Description:**  | type for UDS source and target addresses                     |
   +-------------------+--------------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00293
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsMessage::MetaInfoMap
""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00294
   :id: SWS_DM_00294
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+-----------------------------------------------------------------------------------+
   | **Kind:**         | type alias                                                                        |
   +-------------------+-----------------------------------------------------------------------------------+
   | **Symbol:**       | MetaInfoMap\ _`ara::diag::uds_transport::UdsMessage::MetaInfoMap`                 |
   +-------------------+-----------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::uds_transport::UdsMessage                                        |
   +-------------------+-----------------------------------------------------------------------------------+
   | **Derived from:** | ara::core::Map<ara::core::String, ara::core::String>                              |
   +-------------------+-----------------------------------------------------------------------------------+
   | **Syntax:**       | ``using MetaInfoMap = ara::core::Map<ara::core::String, ara::core::String>;``     |
   +-------------------+-----------------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/uds_transport/uds_message.h"                                   |
   +-------------------+-----------------------------------------------------------------------------------+
   | **Description:**  | Type for the meta information attached to a UdsMessage. .                         |
   +-------------------+-----------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04170`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00294
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsMessage::TargetAddressType
""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00296
   :id: SWS_DM_00296
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+---------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                 |
   +----------------------+---------------------------------------------------------------------------------------------+
   | **Symbol:**          | TargetAddressType\ _`ara::diag::uds_transport::UdsMessage::TargetAddressType`               |
   +----------------------+---------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsMessage                                                  |
   +----------------------+---------------------------------------------------------------------------------------------+
   | **Underlying type:** | std::uint8_t                                                                                |
   +----------------------+---------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class TargetAddressType : std::uint8_t {...};``                                      |
   +----------------------+----------------------------------------------------------------------------------------+----+
   | **Values:**          | kPhysical= 0\ _`ara::diag::uds_transport::UdsMessage::TargetAddressType.kPhysical`     | -- |
   +                      +----------------------------------------------------------------------------------------+----+
   |                      | kFunctional= 1\ _`ara::diag::uds_transport::UdsMessage::TargetAddressType.kFunctional` | -- |
   +----------------------+----------------------------------------------------------------------------------------+----+
   | **Header file:**     | #include "ara/diag/uds_transport/uds_message.h"                                             |
   +----------------------+---------------------------------------------------------------------------------------------+
   | **Description:**     | type of target address in UdsMessage                                                        |
   +----------------------+---------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00296
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   

.. _chap_3a_Metods__3636d202:

Methods
"""""""


.. _chap_3a_udsage__330bf467_default:

uds_transport::UdsMessage::UdsMessage
"""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_09012
   :id: SWS_DM_09012
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                              |
   +------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | UdsMessage()\ _`SWS_DM_09012.ara::diag::uds_transport::UdsMessage::UdsMessage`                                        |
   +------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::diag::uds_transport::UdsMessage                                                                            |
   +------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Visibility:**  | protected                                                                                                             |
   +------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``UdsMessage ();``                                                                                                    |
   +------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/diag/uds_transport/uds_message.h"                                                                       |
   +------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Description:** | non public default ctor. The default ctor is protected as we want to forbid, that UdsTransportProtocol handlers do    |
   |                  | create UdsMessages on its own! Only DM is allowed to create and hands over UdsMessagePtrs to                          |
   |                  | UdsTransportProtocolHandler.                                                                                          |
   +------------------+-----------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_09012
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   

.. _chap_3a_udsage__330bf467_copy:

uds_transport::UdsMessage::UdsMessage
"""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_09011
   :id: SWS_DM_09011
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                 |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | UdsMessage(const UdsMessage &other)\ _`SWS_DM_09011.ara::diag::uds_transport::UdsMessage::UdsMessage`                    |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsMessage                                                                               |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Visibility:**      | protected                                                                                                                |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``ara::diag::uds_transport::UdsMessage (const ara::diag::uds_transport::UdsMessage &other)=default;``                    |
   +----------------------+------------------------------------------------------------------------------------------+-------------------------------+
   | **Parameters (in):** | other\ _`ARCppParam_SWS_DM_09011.ara::diag::uds_transport::UdsMessage::UdsMessage.other` | Object to copy-construct from |
   +----------------------+------------------------------------------------------------------------------------------+-------------------------------+
   | **Thread Safety:**   | reentrant                                                                                                                |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/uds_message.h"                                                                          |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Copy constructing the uds message.                                                                                       |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_09011
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   

.. _chap_3a_udsage__330bf467_move:

uds_transport::UdsMessage::UdsMessage
"""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_09013
   :id: SWS_DM_09013
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | UdsMessage(UdsMessage &&other)\ _`SWS_DM_09013.ara::diag::uds_transport::UdsMessage::UdsMessage`                         |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::uds_transport::UdsMessage                                                                               |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Visibility:**       | protected                                                                                                                |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::diag::uds_transport::UdsMessage (ara::diag::uds_transport::UdsMessage &&other) noexcept=default;``                |
   +-----------------------+------------------------------------------------------------------------------------------+-------------------------------+
   | **Parameters (in):**  | other\ _`ARCppParam_SWS_DM_09013.ara::diag::uds_transport::UdsMessage::UdsMessage.other` | Object to move-construct from |
   +-----------------------+------------------------------------------------------------------------------------------+-------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                 |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                                |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/uds_transport/uds_message.h"                                                                          |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Move constructing the uds message.                                                                                       |
   +-----------------------+--------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_09013
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   

.. _chap_3a_udsor_3d___6e9254d8_copy:

uds_transport::UdsMessage::UdsMessage::operator=
""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_09014
   :id: SWS_DM_09014
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                             |
   +----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | operator=(const UdsMessage &other)\ _`SWS_DM_09014.ara::diag::uds_transport::UdsMessage::operator`                   |
   +----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsMessage                                                                           |
   +----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Visibility:**      | protected                                                                                                            |
   +----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``ara::diag::uds_transport::UdsMessage& operator= (const ara::diag::uds_transport::UdsMessage &other)=default;``     |
   +----------------------+----------------------------------------------------------------------------------------+-----------------------------+
   | **Parameters (in):** | other\ _`ARCppParam_SWS_DM_09014.ara::diag::uds_transport::UdsMessage::operator.other` | Object to copy-assign from. |
   +----------------------+----------------------------------------------------------------------------------------+-----------------------------+
   | **Return value:**    | UdsMessage &                                                                           | --                          |
   +----------------------+----------------------------------------------------------------------------------------+-----------------------------+
   | **Thread Safety:**   | reentrant                                                                                                            |
   +----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/uds_message.h"                                                                      |
   +----------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Copy assigning the uds message.                                                                                      |
   +----------------------+----------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_09014
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   

.. _chap_3a_udsor_3d___6e9254d8_move:

uds_transport::UdsMessage::UdsMessage::operator=
""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_09018
   :id: SWS_DM_09018
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator=(UdsMessage &&other)\ _`SWS_DM_09018.ara::diag::uds_transport::UdsMessage::operator`                         |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::uds_transport::UdsMessage                                                                            |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Visibility:**       | protected                                                                                                             |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``ara::diag::uds_transport::UdsMessage& operator= (ara::diag::uds_transport::UdsMessage &&other) noexcept=default;``  |
   +-----------------------+-----------------------------------------------------------------------------------------+-----------------------------+
   | **Parameters (in):**  | other\ _`ARCppParam_SWS_DM_09018.ara::diag::uds_transport::UdsMessage::operator.other`  | Object to move-assign from. |
   +-----------------------+-----------------------------------------------------------------------------------------+-----------------------------+
   | **Return value:**     | UdsMessage &                                                                            | --                          |
   +-----------------------+-----------------------------------------------------------------------------------------+-----------------------------+
   | **Exception Safety:** | noexcept                                                                                                              |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                                             |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/uds_transport/uds_message.h"                                                                       |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Move assigning the uds message.                                                                                       |
   +-----------------------+-----------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_09018
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsMessage::~UdsMessage
""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_09010
   :id: SWS_DM_09010
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +------------------+------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                           |
   +------------------+------------------------------------------------------------------------------------+
   | **Symbol:**      | ~UdsMessage()\ _`SWS_DM_09010.ara::diag::uds_transport::UdsMessage::UdsMessage`    |
   +------------------+------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::diag::uds_transport::UdsMessage                                         |
   +------------------+------------------------------------------------------------------------------------+
   | **Syntax:**      | ``virtual ~UdsMessage ();``                                                        |
   +------------------+------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/diag/uds_transport/uds_message.h"                                    |
   +------------------+------------------------------------------------------------------------------------+
   | **Description:** | Destructing the uds message.                                                       |
   +------------------+------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_09010
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsMessage::AddMetaInfo
""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00302
   :id: SWS_DM_00302
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                   |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | AddMetaInfo(MetaInfoMap metaInfo)\ _`SWS_DM_00302.ara::diag::uds_transport::UdsMessage::AddMetaInfo`                                       |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsMessage                                                                                                 |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual void AddMetaInfo (ara::diag::uds_transport::UdsMessage::MetaInfoMap metaInfo);``                                                 |
   +----------------------+-------------------------------------------------------------------------------------------------+------------------------------------------+
   | **Parameters (in):** | metaInfo\ _`ARCppParam_SWS_DM_00302.ara::diag::uds_transport::UdsMessage::AddMetaInfo.metaInfo` | meta information relevant for UdsMessage |
   +----------------------+-------------------------------------------------------------------------------------------------+------------------------------------------+
   | **Return value:**    | None                                                                                                                                       |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Thread Safety:**   | unsafe                                                                                                                                     |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/uds_message.h"                                                                                            |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | add new metaInfo to this message.                                                                                                          |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**           | typically called by the transport plugin to add channel specific meta-info. (see SWS - there are already predefined                        |
   |                      | meta-info keys for DoIP....)                                                                                                               |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04170`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00302
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsMessage::GetPayload
"""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00300
   :id: SWS_DM_00300
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**          | function                                                                                                                |
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**        | GetPayload()\ _`SWS_DM_00300.ara::diag::uds_transport::UdsMessage::GetPayload`                                          |
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**         | class ara::diag::uds_transport::UdsMessage                                                                              |
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**        | ``virtual const uds_transport::ByteVector& GetPayload () const;``                                                       |
   +--------------------+-------------------------------------------------------------------------------------------+-----------------------------+
   | **Return value:**  | const uds_transport::ByteVector &                                                         | The entire payload (A_Data) |
   +--------------------+-------------------------------------------------------------------------------------------+-----------------------------+
   | **Thread Safety:** | unsafe                                                                                                                  |
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**   | #include "ara/diag/uds_transport/uds_message.h"                                                                         |
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Description:**   | Get the UDS message data starting with the SID (A_Data as per ISO)                                                      |
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**         | marked as "unsafe" with regard to threadsafety as implementation is allowed to do ressource allocation of buffer in the |
   |                    | context of this call.                                                                                                   |
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00300
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   
.. sw_req:: SWS_DM_00301
   :id: SWS_DM_00301
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**          | function                                                                                                                |
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**        | GetPayload()\ _`SWS_DM_00301.ara::diag::uds_transport::UdsMessage::GetPayload`                                          |
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**         | class ara::diag::uds_transport::UdsMessage                                                                              |
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**        | ``virtual uds_transport::ByteVector& GetPayload ();``                                                                   |
   +--------------------+--------------------------------------------------------------------------+----------------------------------------------+
   | **Return value:**  | uds_transport::ByteVector &                                              | payload of the UDSMessage starting from SID. |
   +--------------------+--------------------------------------------------------------------------+----------------------------------------------+
   | **Thread Safety:** | unsafe                                                                                                                  |
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**   | #include "ara/diag/uds_transport/uds_message.h"                                                                         |
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Description:**   | return the underlying buffer for write access.                                                                          |
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**         | needed by UdsTransportProtocolHandler impl. to fill the UdsMessage with data in RX path. I.e.                           |
   |                    | UdsTransportProtocolHandler impl. gets the UdsMessage instance from call to UdsTransportProtocolMgr::IndicateMessage()  |
   |                    | and then calls this method on it and write into returned uds_transport::ByteVector.                                     |
   |                    |                                                                                                                         |
   |                    | marked as "unsafe" with regard to threadsafety as implementation is allowed to do ressource allocation of buffer in the |
   |                    | context of this call.                                                                                                   |
   +--------------------+-------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00301
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsMessage::GetSa
""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00297
   :id: SWS_DM_00297
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-----------------------+-------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------+
   | **Symbol:**           | GetSa()\ _`SWS_DM_00297.ara::diag::uds_transport::UdsMessage::GetSa`                |
   +-----------------------+-------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::uds_transport::UdsMessage                                          |
   +-----------------------+-------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ara::diag::uds_transport::UdsMessage::Address GetSa () const noexcept;``  |
   +-----------------------+--------------------------------------------+----------------------------------------+
   | **Return value:**     | Address                                    | The source address of the uds message. |
   +-----------------------+--------------------------------------------+----------------------------------------+
   | **Exception Safety:** | noexcept                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                           |
   +-----------------------+-------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/uds_transport/uds_message.h"                                     |
   +-----------------------+-------------------------------------------------------------------------------------+
   | **Description:**      | Get the source address of the uds message.                                          |
   +-----------------------+-------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04174`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00297
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsMessage::GetTa
""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00298
   :id: SWS_DM_00298
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-----------------------+-------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------+
   | **Symbol:**           | GetTa()\ _`SWS_DM_00298.ara::diag::uds_transport::UdsMessage::GetTa`                |
   +-----------------------+-------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::uds_transport::UdsMessage                                          |
   +-----------------------+-------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ara::diag::uds_transport::UdsMessage::Address GetTa () const noexcept;``  |
   +-----------------------+--------------------------------------------+----------------------------------------+
   | **Return value:**     | Address                                    | The target address of the uds message. |
   +-----------------------+--------------------------------------------+----------------------------------------+
   | **Exception Safety:** | noexcept                                                                            |
   +-----------------------+-------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                           |
   +-----------------------+-------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/uds_transport/uds_message.h"                                     |
   +-----------------------+-------------------------------------------------------------------------------------+
   | **Description:**      | Get the target address of the uds message.                                          |
   +-----------------------+-------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04174`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00298
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsMessage::GetTaType
""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00299
   :id: SWS_DM_00299
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-----------------------+---------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                          |
   +-----------------------+---------------------------------------------------------------------------------------------------+
   | **Symbol:**           | GetTaType()\ _`SWS_DM_00299.ara::diag::uds_transport::UdsMessage::GetTaType`                      |
   +-----------------------+---------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::uds_transport::UdsMessage                                                        |
   +-----------------------+---------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ara::diag::uds_transport::UdsMessage::TargetAddressType GetTaType () const noexcept;``  |
   +-----------------------+-----------------------------------------------------+---------------------------------------------+
   | **Return value:**     | TargetAddressType                                   | The target address type of the uds message. |
   +-----------------------+-----------------------------------------------------+---------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                          |
   +-----------------------+---------------------------------------------------------------------------------------------------+
   | **Thread Safety:**    | reentrant                                                                                         |
   +-----------------------+---------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/uds_transport/uds_message.h"                                                   |
   +-----------------------+---------------------------------------------------------------------------------------------------+
   | **Description:**      | Get the target address type (phys/func) of the uds message.                                       |
   +-----------------------+---------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04174`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00299
      
      Verify if
      1) the ara::diag::uds_transport::UdsMessage class with all relevant types, structs, enumerations and functions is provided and handled properly
   

UdsTransportProtocolHandler Class
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_DM_00315
   :id: SWS_DM_00315
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +------------------+------------------------------------------------------------------------------------------+
   | **Kind:**        | class                                                                                    |
   +------------------+------------------------------------------------------------------------------------------+
   | **Symbol:**      | UdsTransportProtocolHandler\ _`ara::diag::uds_transport::UdsTransportProtocolHandler`    |
   +------------------+------------------------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::diag::uds_transport                                                       |
   +------------------+------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``class UdsTransportProtocolHandler {...};``                                             |
   +------------------+------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/diag/uds_transport/protocol_handler.h"                                     |
   +------------------+------------------------------------------------------------------------------------------+
   | **Description:** | Abstract Class, which a specific UDS Transport Protocol (plugin) shall subclass.         |
   +------------------+------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00315
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolHandler class with all relevant types, structs, enumerations and functions is provided and handled properly
   

.. _chap_3a_Types__ee8c5103:

Types
"""""


uds_transport::UdsTransportProtocolHandler::InitializationResult
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_09017
   :id: SWS_DM_09017
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                                 |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | InitializationResult\ _`ara::diag::uds_transport::UdsTransportProtocolHandler::InitializationResult`                        |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolHandler                                                                 |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | std::uint8_t                                                                                                                |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class InitializationResult : std::uint8_t {...};``                                                                   |
   +----------------------+------------------------------------------------------------------------------------------------------------------------+----+
   | **Values:**          | kInitializeOk= 0\ _`ara::diag::uds_transport::UdsTransportProtocolHandler::InitializationResult.kInitializeOk`         | -- |
   +                      +------------------------------------------------------------------------------------------------------------------------+----+
   |                      | kInitializeFailed= 1\ _`ara::diag::uds_transport::UdsTransportProtocolHandler::InitializationResult.kInitializeFailed` | -- |
   +----------------------+------------------------------------------------------------------------------------------------------------------------+----+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_handler.h"                                                                        |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Result of Initialize handler.                                                                                               |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_09017
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolHandler class with all relevant types, structs, enumerations and functions is provided and handled properly
   

.. _chap_3a_Metods__1b12e80f:

Methods
"""""""


uds_transport::UdsTransportProtocolHandler::UdsTransportProtocolHandler
"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_09015
   :id: SWS_DM_09015
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                                                    |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | UdsTransportProtocolHandler(const UdsTransportProtocolHandlerID handlerId, UdsTransportProtocolMgr                                                                                                                                                          |
   |                      | &transportProtocolMgr)\                                                                                                                                                                                                                                     |
   |                      | _`SWS_DM_09015.ara::diag::uds_transport::UdsTransportProtocolHandler::UdsTransportProtocolHandler`                                                                                                                                                          |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolHandler                                                                                                                                                                                                 |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``explicit UdsTransportProtocolHandler (const ara::diag::uds_transport::UdsTransportProtocolHandlerID handlerId,                                                                                                                                            |
   |                      | ara::diag::uds_transport::UdsTransportProtocolMgr &transportProtocolMgr);``                                                                                                                                                                                 |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | handlerId\                                                                                                                         | the handler ID used by DM to identify this handler. This is just a number/identification given by the DM core when     |
   |                      | _`ARCppParam_SWS_DM_09015.ara::diag::uds_transport::UdsTransportProtocolHandler::UdsTransportProtocolHandler.handlerId`            | instantiating a UdsTransportProtocolHandler instance to be able to distinguish it from other handler-plugins or        |
   |                      |                                                                                                                                    | built-in UdsTransportProtocolHandler implementations.                                                                  |
   +                      +------------------------------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   |                      | transportProtocolMgr\                                                                                                              | reference to UdsTransportProtocolMgr owned by this DM, with which UdsTransportProtocolHandler instance shall interact. |
   |                      | _`ARCppParam_SWS_DM_09015.ara::diag::uds_transport::UdsTransportProtocolHandler::UdsTransportProtocolHandler.transportProtocolMgr` |                                                                                                                        |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_handler.h"                                                                                                                                                                                                        |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Constructor of UdsTransportProtocolHandler.                                                                                                                                                                                                                 |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_09015
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolHandler class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolHandler::~UdsTransport
"""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_09016
   :id: SWS_DM_09016
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +------------------+-------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                              |
   +------------------+-------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | ~UdsTransportProtocolHandler()\                                                                       |
   |                  | _`SWS_DM_09016.ara::diag::uds_transport::UdsTransportProtocolHandler::UdsTransportProtocolHandler`    |
   +------------------+-------------------------------------------------------------------------------------------------------+
   | **Scope:**       | class ara::diag::uds_transport::UdsTransportProtocolHandler                                           |
   +------------------+-------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``virtual ~UdsTransportProtocolHandler ();``                                                          |
   +------------------+-------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/diag/uds_transport/protocol_handler.h"                                                  |
   +------------------+-------------------------------------------------------------------------------------------------------+
   | **Description:** | Destructor of UdsTransportProtocolHandler.                                                            |
   +------------------+-------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_09016
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolHandler class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolHandler::GetHandlerID
""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00325
   :id: SWS_DM_00325
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+------------------------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                                         |
   +-------------------+------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**       | GetHandlerID()\ _`SWS_DM_00325.ara::diag::uds_transport::UdsTransportProtocolHandler::GetHandlerID`              |
   +-------------------+------------------------------------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::uds_transport::UdsTransportProtocolHandler                                                      |
   +-------------------+------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``virtual ara::diag::uds_transport::UdsTransportProtocolHandlerID GetHandlerID () const;``                       |
   +-------------------+---------------------------------------------------------------------------------+--------------------------------+
   | **Return value:** | UdsTransportProtocolHandlerID                                                   | UdsTransportProtocolHandlerID. |
   +-------------------+---------------------------------------------------------------------------------+--------------------------------+
   | **Header file:**  | #include "ara/diag/uds_transport/protocol_handler.h"                                                             |
   +-------------------+------------------------------------------------------------------------------------------------------------------+
   | **Description:**  | Return the UdsTransportProtocolHandlerID, which was given to the implementation during construction (ctor call). |
   +-------------------+------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00325
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolHandler class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolHandler::Initialize
""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00319
   :id: SWS_DM_00319
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+----------------------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                                       |
   +-------------------+----------------------------------------------------------------------------------------------------------------+
   | **Symbol:**       | Initialize()\ _`SWS_DM_00319.ara::diag::uds_transport::UdsTransportProtocolHandler::Initialize`                |
   +-------------------+----------------------------------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::uds_transport::UdsTransportProtocolHandler                                                    |
   +-------------------+----------------------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``virtual ara::diag::uds_transport::UdsTransportProtocolHandler::InitializationResult Initialize ()=0;``       |
   +-------------------+--------------------------------------+-------------------------------------------------------------------------+
   | **Return value:** | InitializationResult                 | kInitializeOk if initialization was successful, else kInitializeFailed. |
   +-------------------+--------------------------------------+-------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/uds_transport/protocol_handler.h"                                                           |
   +-------------------+----------------------------------------------------------------------------------------------------------------+
   | **Description:**  | Initializes handler.                                                                                           |
   |                   |                                                                                                                |
   |                   | Must be called before Start(). The idea is to have "initialization" of handler-plugin separated from its ctor. |
   +-------------------+----------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00319
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolHandler class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolHandler::NotifyReestablishment
"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00326
   :id: SWS_DM_00326
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                           |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | NotifyReestablishment(ChannelID channelId)\                                                                                                                                                        |
   |                      | _`SWS_DM_00326.ara::diag::uds_transport::UdsTransportProtocolHandler::NotifyReestablishment`                                                                                                       |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolHandler                                                                                                                                        |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual bool NotifyReestablishment (ara::diag::uds_transport::ChannelID channelId)=0;``                                                                                                          |
   +----------------------+-------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------+
   | **Parameters (in):** | channelId\                                                                                                        | channelID, whose re-establishment shall be notified to UdsTransportProtocolMgr |
   |                      | _`ARCppParam_SWS_DM_00326.ara::diag::uds_transport::UdsTransportProtocolHandler::NotifyReestablishment.channelId` |                                                                                |
   +----------------------+-------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------+
   | **Return value:**    | bool                                                                                                              | true if notification request is accepted and can be fulfilled.                 |
   +----------------------+-------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_handler.h"                                                                                                                                               |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Tells the UdsTransportProtocolHandler, that it shall notify the DM core via                                                                                                                        |
   |                      | UdsTransportProtocolMgr::ChannelReestablished()) if the given channel has been re-established after next                                                                                           |
   |                      | UdsTransportProtocolHandler::Start().                                                                                                                                                              |
   |                      |                                                                                                                                                                                                    |
   |                      | The main purpose of this method is to allow DM to provide an ECU-Reset (0x11 service), with configuration option "Pos.                                                                             |
   |                      | response AFTER reset". In this scenario the request for 0x11 will be received on a certain channel with identifying                                                                                |
   |                      | tuple <p_x, c_y> (GlobalChannelIdentifier). Then the ECU-Reset takes place and after ECU-Restart all                                                                                               |
   |                      | UdsProtocolHandlers/plugins get restarted via call to UdsTransportProtocolHandler::Start(). Now there are two                                                                                      |
   |                      | expectations, when this method has been called before and returned "true": IF the same remote client connects to the                                                                               |
   |                      | UdsProtocolHandler, it shall get a channel identification with the same identifying tuple <p_x, c_y> as last time. it                                                                              |
   |                      | shall call UdsTransportProtocolMgr::ChannelReestablished(GlobalChannelIdentifier<p_x, c_y>)                                                                                                        |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**           | : IF the underlying network layer of the UdsTransportProtocolHandler isn't really connection based (e.g. a UDP based                                                                               |
   |                      | protocol), then the UdsTransportProtocolHandler shall call UdsTransportProtocolMgr::ChannelReestablished() after                                                                                   |
   |                      | UdsTransportProtocolHandler::Start() as soon as it detects/assumes that the remote client/tester will be reachable                                                                                 |
   |                      | again.                                                                                                                                                                                             |
   |                      |                                                                                                                                                                                                    |
   |                      | : The detection/decision, whether the "same" client reconnects as before is an UdsProtocolHandler implementation                                                                                   |
   |                      | specific decision. The general expectation is: If the channel is set up from exactly the same remote network-endpoint,                                                                             |
   |                      | it typically shall be given the same channelID (c_y part of the tuple). To support this functionality the                                                                                          |
   |                      | implementation at least has to store non-volatile, that this notification has to be done. Further it might be needed to                                                                            |
   |                      | store some additional connection specific info non-volatile to make sure, that the same channelID (c_y part of the                                                                                 |
   |                      | tuple) can be reassigned. This is the case if the mapping of protocol specific channel info -> channelID isn't a stable                                                                            |
   |                      | bijective mapping! Small example: The underlying network protocol, which UdsProtocolHandler implements is based on TCP.                                                                            |
   |                      | At the point in time, where the 0x11 SI request is received on channel identified by <p_x, c_y> the DM calls                                                                                       |
   |                      | NotifyReestablishment() on this channelID. Now the implementation of UdsProtocolHandler stores non-volatile in the                                                                                 |
   |                      | context of this call: the NetworkEndpoint (IP-address and port number) of the channel the NetworkEndpoint (IP-address                                                                              |
   |                      | and port number) of the local port (because in this example, the UdsTransportProtocolHandler listens on/supports                                                                                   |
   |                      | different ports) the channelID (c_y part) it has currently assigned. After restart this channelID only shall be reused                                                                             |
   |                      | for a channel with exactly the same NetworkEndpoint addresses as stored non-volatile. If this channelID then gets                                                                                  |
   |                      | reassigned, then UdsTransportProtocolMgr::ChannelReestablished() has to be called.                                                                                                                 |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00326
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolHandler class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolHandler::Start
"""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00322
   :id: SWS_DM_00322
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                                             |
   +-------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**       | Start()\ _`SWS_DM_00322.ara::diag::uds_transport::UdsTransportProtocolHandler::Start`                                |
   +-------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::uds_transport::UdsTransportProtocolHandler                                                          |
   +-------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``virtual void Start ()=0;``                                                                                         |
   +-------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Return value:** | None                                                                                                                 |
   +-------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/uds_transport/protocol_handler.h"                                                                 |
   +-------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Description:**  | Start processing the implemented Uds Transport Protocol.                                                             |
   |                   |                                                                                                                      |
   |                   | The implementation shall call its superclass Start() method as there might be some stack specific implementation.    |
   |                   | Implementation shall be asynchronous as DM might start many/different UdsTransportProtocolHandler in parallel and    |
   |                   | strong serialization of all those starts just unnecessarily slows down DM startup.                                   |
   +-------------------+----------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00322
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolHandler class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolHandler::Stop
""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00323
   :id: SWS_DM_00323
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                                            |
   +-------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**       | Stop()\ _`SWS_DM_00323.ara::diag::uds_transport::UdsTransportProtocolHandler::Stop`                                 |
   +-------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::uds_transport::UdsTransportProtocolHandler                                                         |
   +-------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``virtual void Stop ()=0;``                                                                                         |
   +-------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Return value:** | None                                                                                                                |
   +-------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/uds_transport/protocol_handler.h"                                                                |
   +-------------------+---------------------------------------------------------------------------------------------------------------------+
   | **Description:**  | Method to indicate that this UdsTransportProtocolHandler should terminate.                                          |
   |                   |                                                                                                                     |
   |                   | If UdsTransportProtocolHandler has stopped, it shall call                                                           |
   |                   | UdsTransportProtocolMgr::HandlerStopped(UdsTransportProtocolHandlerID)                                              |
   |                   |                                                                                                                     |
   |                   | After return from Stop(), the handler-plugin shall NOT call to UdsTransportProtocolMgr with any other method but    |
   |                   | UdsTransportProtocolMgr::HandlerStopped()                                                                           |
   +-------------------+---------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00323
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolHandler class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolHandler::Transmit
""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00327
   :id: SWS_DM_00327
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                                 |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | Transmit(UdsMessageConstPtr message, ChannelID channelId)\                                                                                                                                                                               |
   |                      | _`SWS_DM_00327.ara::diag::uds_transport::UdsTransportProtocolHandler::Transmit`                                                                                                                                                          |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolHandler                                                                                                                                                                              |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual void Transmit (ara::diag::uds_transport::UdsMessageConstPtr message, ara::diag::uds_transport::ChannelID                                                                                                                       |
   |                      | channelId)=0;``                                                                                                                                                                                                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | message\ _`ARCppParam_SWS_DM_00327.ara::diag::uds_transport::UdsTransportProtocolHandler::Transmit.message`     | The message to be transmitted as a UdsMessage::Ptr (unique_ptr style). UdsTransportProtocolHandler has to give back    |
   |                      |                                                                                                                 | this UdsMessage::Ptr via UdsTransportProtocolMgr::TransmitConfirmation() to signal, that it is done with this message. |
   +                      +-----------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   |                      | channelId\ _`ARCppParam_SWS_DM_00327.ara::diag::uds_transport::UdsTransportProtocolHandler::Transmit.channelId` | identification of channel on which to transmit.                                                                        |
   +----------------------+-----------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**    | None                                                                                                                                                                                                                                     |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_handler.h"                                                                                                                                                                                     |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Transmit a Uds message via the underlying Uds Transport Protocol channel.                                                                                                                                                                |
   |                      |                                                                                                                                                                                                                                          |
   |                      | This transmit API covers T_Data.req of ISO 14229-2 Figure 2.                                                                                                                                                                             |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00327
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolHandler class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolHandler::GetPeriodicHandler
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_01068
   :id: SWS_DM_01068
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                                                                                                          |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**       | GetPeriodicHandler()\ _`SWS_DM_01068.ara::diag::uds_transport::UdsTransportProtocolHandler::GetPeriodicHandler`                                                                   |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::uds_transport::UdsTransportProtocolHandler                                                                                                                       |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``virtual ara::core::Result<ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler&> GetPeriodicHandler ();``                                                              |
   +-------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Return value:** | ara::core::Result< UdsTransportProtocolPeriodicHandler & > | UdsTransportProtocolPeriodicHandler reference if periodic transmissions are supported on this transport protocol, an |
   |                   |                                                            | error if not supported                                                                                               |
   +-------------------+------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/uds_transport/protocol_handler.h"                                                                                                                              |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**  | Returns the corresponding periodic TP handler.                                                                                                                                    |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04215`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_01068
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolHandler class with all relevant types, structs, enumerations and functions is provided and handled properly
   

UdsTransportProtocolMgr Class
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_DM_00306
   :id: SWS_DM_00306
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +------------------+----------------------------------------------------------------------------------+
   | **Kind:**        | class                                                                            |
   +------------------+----------------------------------------------------------------------------------+
   | **Symbol:**      | UdsTransportProtocolMgr\ _`ara::diag::uds_transport::UdsTransportProtocolMgr`    |
   +------------------+----------------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::diag::uds_transport                                               |
   +------------------+----------------------------------------------------------------------------------+
   | **Syntax:**      | ``class UdsTransportProtocolMgr {...};``                                         |
   +------------------+----------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/diag/uds_transport/protocol_mgr.h"                                 |
   +------------------+----------------------------------------------------------------------------------+
   | **Description:** |                                                                                  |
   +------------------+----------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00306
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolMgr class with all relevant types, structs, enumerations and functions is provided and handled properly
   

.. _chap_3a_Types__edf6b72f:

Types
"""""


uds_transport::UdsTransportProtocolMgr::GlobalChannelIdentifier
"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_09021
   :id: SWS_DM_09021
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**         | type alias                                                                                                             |
   +-------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**       | GlobalChannelIdentifier\ _`ara::diag::uds_transport::UdsTransportProtocolMgr::GlobalChannelIdentifier`                 |
   +-------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::uds_transport::UdsTransportProtocolMgr                                                                |
   +-------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Derived from:** | std::tuple<UdsTransportProtocolHandlerID, ChannelID>                                                                   |
   +-------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``using GlobalChannelIdentifier = std::tuple<UdsTransportProtocolHandlerID, ChannelID>;``                              |
   +-------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/uds_transport/protocol_mgr.h"                                                                       |
   +-------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description:**  | Type of tuple to pack UdsTransportProtocolHandlerID and ChannelID together, to form a global unique (among all used    |
   |                   | UdsTransportProtocolHandlers within DM) identifier of a UdsTransportProtocol channel.                                  |
   +-------------------+------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_09021
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolMgr class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolMgr::IndicationResult
""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00384
   :id: SWS_DM_00384
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                             |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | IndicationResult\ _`ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult`                                |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolMgr                                                                 |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | std::uint8_t                                                                                                            |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class IndicationResult : std::uint8_t {...};``                                                                   |
   +----------------------+--------------------------------------------------------------------------------------------------------------------+----+
   | **Values:**          | kIndicationOk= 0\ _`ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult.kIndicationOk`             | -- |
   +                      +--------------------------------------------------------------------------------------------------------------------+----+
   |                      | kIndicationOccupied= 1\ _`ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult.kIndicationOccupied` | -- |
   +                      +--------------------------------------------------------------------------------------------------------------------+----+
   |                      | kIndicationOverflow= 2\ _`ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult.kIndicationOverflow` | -- |
   +                      +--------------------------------------------------------------------------------------------------------------------+----+
   |                      | kIndicationUnknownTargetAddress= 3\                                                                                | -- |
   |                      | _`ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult.kIndicationUnknownTargetAddress`             |    |
   +----------------------+--------------------------------------------------------------------------------------------------------------------+----+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_mgr.h"                                                                        |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     |                                                                                                                         |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00384
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolMgr class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolMgr::TransmissionResult
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00307
   :id: SWS_DM_00307
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                       |
   +----------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | TransmissionResult\ _`ara::diag::uds_transport::UdsTransportProtocolMgr::TransmissionResult`                      |
   +----------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolMgr                                                           |
   +----------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | std::uint8_t                                                                                                      |
   +----------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class TransmissionResult : std::uint8_t {...};``                                                           |
   +----------------------+--------------------------------------------------------------------------------------------------------------+----+
   | **Values:**          | kTransmitOk= 0\ _`ara::diag::uds_transport::UdsTransportProtocolMgr::TransmissionResult.kTransmitOk`         | -- |
   +                      +--------------------------------------------------------------------------------------------------------------+----+
   |                      | kTransmitFailed= 1\ _`ara::diag::uds_transport::UdsTransportProtocolMgr::TransmissionResult.kTransmitFailed` | -- |
   +----------------------+--------------------------------------------------------------------------------------------------------------+----+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_mgr.h"                                                                  |
   +----------------------+-------------------------------------------------------------------------------------------------------------------+
   | **Description:**     |                                                                                                                   |
   +----------------------+-------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04172`_, `RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00307
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolMgr class with all relevant types, structs, enumerations and functions is provided and handled properly
   

.. _chap_3a_Metods__a8ae9643:

Methods
"""""""


uds_transport::UdsTransportProtocolMgr::ChannelReestablished
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00313
   :id: SWS_DM_00313
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                   |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | ChannelReestablished(GlobalChannelIdentifier globalChannelId)\                                                                                                             |
   |                      | _`SWS_DM_00313.ara::diag::uds_transport::UdsTransportProtocolMgr::ChannelReestablished`                                                                                    |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolMgr                                                                                                                    |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual void ChannelReestablished (ara::diag::uds_transport::UdsTransportProtocolMgr::GlobalChannelIdentifier                                                            |
   |                      | globalChannelId)=0;``                                                                                                                                                      |
   +----------------------+--------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------+
   | **Parameters (in):** | globalChannelId\                                                                                                   | transport protocol channel, which is available again. |
   |                      | _`ARCppParam_SWS_DM_00313.ara::diag::uds_transport::UdsTransportProtocolMgr::ChannelReestablished.globalChannelId` |                                                       |
   +----------------------+--------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------+
   | **Return value:**    | None                                                                                                                                                                       |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_mgr.h"                                                                                                                           |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | notification call from the given transport channel, that it has been reestablished since the last (Re)Start from the                                                       |
   |                      | UdsTransportProtocolHandler to which this channel belongs. To activate this notification a previous call to                                                                |
   |                      | UdsTransportProtocolHandler::NotifyReestablishment() has to be done. See further documentation at                                                                          |
   |                      | UdsTransportProtocolHandler::NotifyReestablishment().                                                                                                                      |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_AP_00120`_, `RS_AP_00121`_, `RS_AP_00122`_, `RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00313
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolMgr class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolMgr::HandleMessage
"""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00311
   :id: SWS_DM_00311
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                             |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | HandleMessage(UdsMessagePtr message)\ _`SWS_DM_00311.ara::diag::uds_transport::UdsTransportProtocolMgr::HandleMessage`                                                                                                               |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolMgr                                                                                                                                                                              |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual void HandleMessage (ara::diag::uds_transport::UdsMessagePtr message)=0;``                                                                                                                                                  |
   +----------------------+--------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | message\ _`ARCppParam_SWS_DM_00311.ara::diag::uds_transport::UdsTransportProtocolMgr::HandleMessage.message` | The Uds message ptr (unique_ptr semantics) with the request. Ownership of the UdsMessage is given back to the generic |
   |                      |                                                                                                              | DM core here.                                                                                                         |
   +----------------------+--------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Return value:**    | None                                                                                                                                                                                                                                 |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_mgr.h"                                                                                                                                                                                     |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Hands over a valid received Uds message (currently this is only a request type) from transport layer to session layer.                                                                                                               |
   |                      | It corresponds to T_Data.ind of Figure 2 from ISO 14229-2. The behavior is asynchronously. I.e. the UdsMessage is                                                                                                                    |
   |                      | handed over to Session Layer and it is expected, that it "instantly" returns, which means, that real processing of the                                                                                                               |
   |                      | message shall be done asynchronously!                                                                                                                                                                                                |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00311
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolMgr class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolMgr::HandlerStopped
""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00314
   :id: SWS_DM_00314
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                              |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | HandlerStopped(UdsTransportProtocolHandlerID handlerId)\                                                                                              |
   |                      | _`SWS_DM_00314.ara::diag::uds_transport::UdsTransportProtocolMgr::HandlerStopped`                                                                     |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolMgr                                                                                               |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual void HandlerStopped (ara::diag::uds_transport::UdsTransportProtocolHandlerID handlerId)=0;``                                                |
   +----------------------+-------------------------------------------------------------------------------------------------------------------+-----------------------------------+
   | **Parameters (in):** | handlerId\ _`ARCppParam_SWS_DM_00314.ara::diag::uds_transport::UdsTransportProtocolMgr::HandlerStopped.handlerId` | indication, which plugin stopped. |
   +----------------------+-------------------------------------------------------------------------------------------------------------------+-----------------------------------+
   | **Return value:**    | None                                                                                                                                                  |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_mgr.h"                                                                                                      |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | notification from handler, that it has stopped now (e.g. closed down network connections, freed resources, etc...)                                    |
   |                      |                                                                                                                                                       |
   |                      | This callback is expected as a reaction from handler to a call to UdsTransportProtocolHandler::Stop.                                                  |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_AP_00120`_, `RS_AP_00121`_, `RS_AP_00122`_, `RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00314
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolMgr class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolMgr::IndicateMessage
"""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00309
   :id: SWS_DM_00309
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                                            |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | IndicateMessage(UdsMessage::Address sourceAddr, UdsMessage::Address targetAddr, UdsMessage::TargetAddressType type,                                                                                                                                 |
   |                      | GlobalChannelIdentifier globalChannelId, std::size_t size, Priority priority, ProtocolKind protocolKind,                                                                                                                                            |
   |                      | ara::core::Span< const std::uint8_t > payloadInfo)\                                                                                                                                                                                                 |
   |                      | _`SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage`                                                                                                                                                                  |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolMgr                                                                                                                                                                                             |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual std::pair<ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult,                                                                                                                                                            |
   |                      | ara::diag::uds_transport::UdsMessagePtr> IndicateMessage (ara::diag::uds_transport::UdsMessage::Address sourceAddr,                                                                                                                                 |
   |                      | ara::diag::uds_transport::UdsMessage::Address targetAddr, ara::diag::uds_transport::UdsMessage::TargetAddressType type,                                                                                                                             |
   |                      | ara::diag::uds_transport::UdsTransportProtocolMgr::GlobalChannelIdentifier globalChannelId, std::size_t size,                                                                                                                                       |
   |                      | ara::diag::uds_transport::Priority priority, ara::diag::uds_transport::ProtocolKind protocolKind, ara::core::Span<                                                                                                                                  |
   |                      | const std::uint8_t > payloadInfo)=0;``                                                                                                                                                                                                              |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | sourceAddr\ _`ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.sourceAddr`     | UDS source address of message                                                                                            |
   +                      +--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   |                      | targetAddr\ _`ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.targetAddr`     | UDS target address of message                                                                                            |
   +                      +--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   |                      | type\ _`ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.type`                 | indication whether its is phys/func request                                                                              |
   +                      +--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   |                      | globalChannelId\                                                                                                         | transport protocol channel on which message start happened                                                               |
   |                      | _`ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.globalChannelId`            |                                                                                                                          |
   +                      +--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   |                      | size\ _`ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.size`                 | size in bytes of the UdsMessage starting from SID.                                                                       |
   +                      +--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   |                      | priority\ _`ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.priority`         | the priority of the given message, used for prioritization of conversations.                                             |
   +                      +--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   |                      | protocolKind\ _`ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.protocolKind` | identifier of protocol kind associated to message                                                                        |
   +                      +--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   |                      | payloadInfo\ _`ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.payloadInfo`   | View onto the first received payload bytes, if any. This view shall be used only within this function call. It is        |
   |                      |                                                                                                                          | recommended that the TP provides at least the first two bytes of the request message, so the DM can identify a           |
   |                      |                                                                                                                          | functional TesterPresent.                                                                                                |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**    | std::pair< IndicationResult, UdsMessagePtr >                                                                             | Pair of IndicationResult and a pointer to UdsMessage owned/created by DM core and returned to the handler to get filled. |
   +----------------------+--------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_mgr.h"                                                                                                                                                                                                    |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Indicates a message start. This is an interface, which is just served/called by UdsTransportProtocolHandlers, which                                                                                                                                 |
   |                      | return true from UdsTransportProtocolHandlers::isStartOfMessageIndicationSupported().                                                                                                                                                               |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_AP_00120`_, `RS_AP_00121`_, `RS_AP_00122`_, `RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00309
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolMgr class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolMgr::NotifyMessageFailure
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00310
   :id: SWS_DM_00310
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                               |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | NotifyMessageFailure(UdsMessagePtr message)\                                                                                                                                           |
   |                      | _`SWS_DM_00310.ara::diag::uds_transport::UdsTransportProtocolMgr::NotifyMessageFailure`                                                                                                |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolMgr                                                                                                                                |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual void NotifyMessageFailure (ara::diag::uds_transport::UdsMessagePtr message)=0;``                                                                                             |
   +----------------------+---------------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------+
   | **Parameters (in):** | message\ _`ARCppParam_SWS_DM_00310.ara::diag::uds_transport::UdsTransportProtocolMgr::NotifyMessageFailure.message` | the pointer to UdsMessage handed back over to the session layer. |
   +----------------------+---------------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------+
   | **Return value:**    | None                                                                                                                                                                                   |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_mgr.h"                                                                                                                                       |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Indicates, that the message indicated via IndicateMessage() has failure and will not lead to a final HandleMessage()                                                                   |
   |                      | call.                                                                                                                                                                                  |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00310
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolMgr class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolMgr::TransmitConfirmation
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00312
   :id: SWS_DM_00312
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                                     |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | TransmitConfirmation(UdsMessageConstPtr message, TransmissionResult result)\                                                                                                                                                                 |
   |                      | _`SWS_DM_00312.ara::diag::uds_transport::UdsTransportProtocolMgr::TransmitConfirmation`                                                                                                                                                      |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolMgr                                                                                                                                                                                      |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual void TransmitConfirmation (ara::diag::uds_transport::UdsMessageConstPtr message,                                                                                                                                                   |
   |                      | ara::diag::uds_transport::UdsTransportProtocolMgr::TransmissionResult result)=0;``                                                                                                                                                           |
   +----------------------+---------------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | message\ _`ARCppParam_SWS_DM_00312.ara::diag::uds_transport::UdsTransportProtocolMgr::TransmitConfirmation.message` | for which message (created in IndicateMessage()) this is the confirmation.                                             |
   +                      +---------------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   |                      | result\ _`ARCppParam_SWS_DM_00312.ara::diag::uds_transport::UdsTransportProtocolMgr::TransmitConfirmation.result`   | Result of transmission. In case UDS message could be transmitted on network layer: kTransmitOk), kTransmitFailed else. |
   +----------------------+---------------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Return value:**    | None                                                                                                                                                                                                                                         |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_mgr.h"                                                                                                                                                                                             |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | notification about the outcome of a transmit request called by core DM at the handler via                                                                                                                                                    |
   |                      | UdsTransportProtocolHandler::Transmit                                                                                                                                                                                                        |
   |                      |                                                                                                                                                                                                                                              |
   |                      | This transmit API covers T_Data.con of ISO 14229-2 Figure 2.                                                                                                                                                                                 |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04172`_, `RS_Diag_04147`_, `RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00312
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolMgr class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolMgr::PeriodicTransmitConfirmation
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_01069
   :id: SWS_DM_01069
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                                                        |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | PeriodicTransmitConfirmation(ara::core::Vector< UdsMessageConstPtr > messages, std::size_t numberOfSentMessages)\                                                                                                                               |
   |                      | _`SWS_DM_01069.ara::diag::uds_transport::UdsTransportProtocolMgr::PeriodicTransmitConfirmation`                                                                                                                                                 |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolMgr                                                                                                                                                                                         |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual void PeriodicTransmitConfirmation (ara::core::Vector< ara::diag::uds_transport::UdsMessageConstPtr >                                                                                                                                  |
   |                      | messages, std::size_t numberOfSentMessages)=0;``                                                                                                                                                                                                |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+
   | **Parameters (in):** | messages\                                                                                                                       | The same ordered list of messages previously passed to UdsTransportProtocolPeriodicHandler::PeriodicTransmit. |
   |                      | _`ARCppParam_SWS_DM_01069.ara::diag::uds_transport::UdsTransportProtocolMgr::PeriodicTransmitConfirmation.messages`             |                                                                                                               |
   +                      +---------------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+
   |                      | numberOfSentMessages\                                                                                                           | The number of successfully sent messages from the "messages" list.                                            |
   |                      | _`ARCppParam_SWS_DM_01069.ara::diag::uds_transport::UdsTransportProtocolMgr::PeriodicTransmitConfirmation.numberOfSentMessages` |                                                                                                               |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+
   | **Return value:**    | None                                                                                                                                                                                                                                            |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_mgr.h"                                                                                                                                                                                                |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Confirmation of sent messages and number.                                                                                                                                                                                                       |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04215`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_01069
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolMgr class with all relevant types, structs, enumerations and functions is provided and handled properly
   

UdsTransportProtocolPeriodicHandler Class
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: SWS_DM_01064
   :id: SWS_DM_01064
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +------------------+----------------------------------------------------------------------------------------------------------+
   | **Kind:**        | class                                                                                                    |
   +------------------+----------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | UdsTransportProtocolPeriodicHandler\ _`ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler`    |
   +------------------+----------------------------------------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::diag::uds_transport                                                                       |
   +------------------+----------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``class UdsTransportProtocolPeriodicHandler {...};``                                                     |
   +------------------+----------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/diag/uds_transport/protocol_periodic_handler.h"                                            |
   +------------------+----------------------------------------------------------------------------------------------------------+
   | **Description:** | UdsTransportProtocolPeriodicHandler class to support 0x2A service from ISO.                              |
   +------------------+----------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04215`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_01064
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler class with all relevant types, structs, enumerations and functions is provided and handled properly
   

.. _chap_3a_Metods__3de82101:

Methods
"""""""


uds_transport::UdsTransportProtocolPeriodicHandler::GetNumberOfPeriodicMessages
"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_01065
   :id: SWS_DM_01065
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                               |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | GetNumberOfPeriodicMessages(ChannelID channelId)\                                                                                                                      |
   |                      | _`SWS_DM_01065.ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler::GetNumberOfPeriodicMessages`                                                             |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler                                                                                                    |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual std::size_t GetNumberOfPeriodicMessages (ara::diag::uds_transport::ChannelID channelId) const =0;``                                                          |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+--------------------------------------+
   | **Parameters (in):** | channelId\                                                                                                                      | The concrete connection to send over |
   |                      | _`ARCppParam_SWS_DM_01065.ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler::GetNumberOfPeriodicMessages.channelId` |                                      |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+--------------------------------------+
   | **Return value:**    | std::size_t                                                                                                                     | number of periodic messages          |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------+--------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_periodic_handler.h"                                                                                                          |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Reports the TP implementation and connection specific number of periodic messages.                                                                                     |
   +----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04215`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_01065
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolPeriodicHandler::GetMaxPayloadLength
"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_01066
   :id: SWS_DM_01066
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                            |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | GetMaxPayloadLength(ChannelID channelId)\                                                                                                                                                           |
   |                      | _`SWS_DM_01066.ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler::GetMaxPayloadLength`                                                                                                  |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler                                                                                                                                 |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual std::size_t GetMaxPayloadLength (ara::diag::uds_transport::ChannelID channelId) const =0;``                                                                                               |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------+
   | **Parameters (in):** | channelId\                                                                                                              | The concrete connection for which the maximum payload length is reported. |
   |                      | _`ARCppParam_SWS_DM_01066.ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler::GetMaxPayloadLength.channelId` |                                                                           |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------+
   | **Return value:**    | std::size_t                                                                                                             | supported payload length                                                  |
   +----------------------+-------------------------------------------------------------------------------------------------------------------------+---------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_periodic_handler.h"                                                                                                                                       |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Reports the maximum payload length supported for a single periodic transmission on the channel.                                                                                                     |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04215`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_01066
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler class with all relevant types, structs, enumerations and functions is provided and handled properly
   

uds_transport::UdsTransportProtocolPeriodicHandler::PeriodicTransmit
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_01067
   :id: SWS_DM_01067
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                        |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | PeriodicTransmit(ChannelID channelId, ara::core::Vector< UdsMessageConstPtr > messages)\                                                                        |
   |                      | _`SWS_DM_01067.ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler::PeriodicTransmit`                                                                 |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler                                                                                             |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``virtual void PeriodicTransmit (ara::diag::uds_transport::ChannelID channelId, ara::core::Vector<                                                              |
   |                      | ara::diag::uds_transport::UdsMessageConstPtr > messages)=0;``                                                                                                   |
   +----------------------+----------------------------------------------------------------------------------------------------------------------+------------------------------------------+
   | **Parameters (in):** | channelId\                                                                                                           | The concrete connection to send over     |
   |                      | _`ARCppParam_SWS_DM_01067.ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler::PeriodicTransmit.channelId` |                                          |
   +                      +----------------------------------------------------------------------------------------------------------------------+------------------------------------------+
   |                      | messages\                                                                                                            | Ordered list of messages to send at once |
   |                      | _`ARCppParam_SWS_DM_01067.ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler::PeriodicTransmit.messages`  |                                          |
   +----------------------+----------------------------------------------------------------------------------------------------------------------+------------------------------------------+
   | **Return value:**    | None                                                                                                                                                            |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/uds_transport/protocol_periodic_handler.h"                                                                                                   |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Sends all the messages in the list in the given order. If one message transmission fails, the send process is stopped                                           |
   |                      | and the PeriodicTransmitConfirmation is invoked with the number of sent messages and the same Vector with UdsMessages.                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04215`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_01067
      
      Verify if
      1) the ara::diag::uds_transport::UdsTransportProtocolPeriodicHandler class with all relevant types, structs, enumerations and functions is provided and handled properly
   

Sequence Diagrams of UDS Transport Layer Interaction
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^


Lifecycle
"""""""""

.. _`UDS Transport Lifecycle`:

.. figure:: img/Sequence_Lifecycle.png
   
   UDS Transport Lifecycle
   

UDS Request Processing
""""""""""""""""""""""

.. _`UDS Transport Request Processing`:

.. figure:: img/Sequence_UDS_Request_Processing.png
   
   UDS Transport Request Processing
   

.. _sec_3a_Sequence_ResponseTransmission:

UDS Response Transmission
"""""""""""""""""""""""""

.. _fig_3a_Sequence_ResponseTransmission:

.. figure:: img/Sequence_UDS_Response_Transmission.png
   
   UDS Response Transmission
   

Channel Reestablishment
"""""""""""""""""""""""

.. _`UDS Transport Channel Reestablishment`:

.. figure:: img/Sequence_Channel_Reestablishment.png
   
   UDS Transport Channel Reestablishment
   

C++ DoIP API Interfaces
-----------------------


DoIPGroupIdentification class
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

_`ssec_3a_UdsTransportProtocolHandlerClass`\ _`ssec_3a_UdsTransportProtocolMgrClass`\
_`ssec_3a_UdsTransportProtocolPeriodicHandler`\ The *InstanceSpecifier* is only compatible with
:ref:`PortInterface<ARMetaClass_PortInterface>` of
:ref:`DiagnosticDoIPGroupIdentificationInterface<ARMetaClass_DiagnosticDoIPGroupIdentificationInterface>`.

.. sw_req:: SWS_DM_00720
   :id: SWS_DM_00720
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +------------------+-------------------------------------------------------------------+
   | **Kind:**        | class                                                             |
   +------------------+-------------------------------------------------------------------+
   | **Symbol:**      | DoIPGroupIdentification\ _`ara::diag::DoIPGroupIdentification`    |
   +------------------+-------------------------------------------------------------------+
   | **Scope:**       | namespace ara::diag                                               |
   +------------------+-------------------------------------------------------------------+
   | **Syntax:**      | ``class DoIPGroupIdentification {...};``                          |
   +------------------+-------------------------------------------------------------------+
   | **Header file:** | #include "ara/diag/doip_group_identification.h"                   |
   +------------------+-------------------------------------------------------------------+
   | **Description:** | DoIPGroupIdentificationInterface.                                 |
   +------------------+-------------------------------------------------------------------+

   
   (`SRS_Eth_00026`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00720
      
      Verify if
      1) the ara::diag::DoIPGroupIdentification class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPGroupIdentification::DoIPGroupIdentificationType type
"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00721
   :id: SWS_DM_00721
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +------------------+----------------------------------------------------------------+
   | **Kind:**        | struct                                                         |
   +------------------+----------------------------------------------------------------+
   | **Symbol:**      | GidStatus\ _`ara::diag::DoIPGroupIdentification::GidStatus`    |
   +------------------+----------------------------------------------------------------+
   | **Scope:**       | class ara::diag::DoIPGroupIdentification                       |
   +------------------+----------------------------------------------------------------+
   | **Syntax:**      | ``struct GidStatus {...};``                                    |
   +------------------+----------------------------------------------------------------+
   | **Header file:** | #include "ara/diag/doip_group_identification.h"                |
   +------------------+----------------------------------------------------------------+
   | **Description:** | Response data of positive response message.                    |
   +------------------+----------------------------------------------------------------+

   
   (`SRS_Eth_00026`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00721
      
      Verify if
      1) the ara::diag::DoIPGroupIdentification class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPGroupIdentification::DoIPGroupIdentification function
"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00722
   :id: SWS_DM_00722
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                                                       |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | DoIPGroupIdentification(const ara::core::InstanceSpecifier &specifier, ReentrancyType reentrancyType)\                                                                                                         |
   |                      | _`SWS_DM_00722.ara::diag::DoIPGroupIdentification::DoIPGroupIdentification`                                                                                                                                    |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::DoIPGroupIdentification                                                                                                                                                                       |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``explicit DoIPGroupIdentification (const ara::core::InstanceSpecifier &specifier, ara::diag::ReentrancyType                                                                                                   |
   |                      | reentrancyType);``                                                                                                                                                                                             |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------+
   | **Parameters (in):** | specifier\ _`ARCppParam_SWS_DM_00722.ara::diag::DoIPGroupIdentification::DoIPGroupIdentification.specifier`           | InstanceSpecifier to an PortPrototype of an DiagnosticDoIPGroupIdentificationInterface |
   +                      +-----------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------+
   |                      | reentrancyType\ _`ARCppParam_SWS_DM_00722.ara::diag::DoIPGroupIdentification::DoIPGroupIdentification.reentrancyType` | specifies if interface is callable fully- or non-reentrant                             |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------+----------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/doip_group_identification.h"                                                                                                                                                                |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Constructor of DoIPGroupIdentification.                                                                                                                                                                        |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_AP_00137`_, `SRS_Eth_00026`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00722
      
      Verify if
      1) the ara::diag::DoIPGroupIdentification class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPGroupIdentification::~DoIPGroupIdentification function
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00723
   :id: SWS_DM_00723
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +-----------------------+------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                   |
   +-----------------------+------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | ~DoIPGroupIdentification()\ _`SWS_DM_00723.ara::diag::DoIPGroupIdentification::DoIPGroupIdentification`    |
   +-----------------------+------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DoIPGroupIdentification                                                                   |
   +-----------------------+------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ~DoIPGroupIdentification () noexcept=default;``                                                  |
   +-----------------------+------------------------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                   |
   +-----------------------+------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/doip_group_identification.h"                                                            |
   +-----------------------+------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Destructor of DoIPGroupIdentification.                                                                     |
   +-----------------------+------------------------------------------------------------------------------------------------------------+

   
   (`RS_AP_00134`_, `SRS_Eth_00026`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00723
      
      Verify if
      1) the ara::diag::DoIPGroupIdentification class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPGroupIdentification::GetGidStatus function
""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00724
   :id: SWS_DM_00724
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+--------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                         |
   +-------------------+--------------------------------------------------------------------------------------------------+
   | **Symbol:**       | GetGidStatus()\ _`SWS_DM_00724.ara::diag::DoIPGroupIdentification::GetGidStatus`                 |
   +-------------------+--------------------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::DoIPGroupIdentification                                                         |
   +-------------------+--------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``virtual ara::core::Future<ara::diag::DoIPGroupIdentification::GidStatus> GetGidStatus ()=0;``  |
   +-------------------+-----------------------------------------------------------------+--------------------------------+
   | **Return value:** | ara::core::Future< GidStatus >                                  | group identification and state |
   +-------------------+-----------------------------------------------------------------+--------------------------------+
   | **Header file:**  | #include "ara/diag/doip_group_identification.h"                                                  |
   +-------------------+--------------------------------------------------------------------------------------------------+
   | **Description:**  | Called to get the current GID state for the DoIP protocol.                                       |
   +-------------------+--------------------------------------------------------------------------------------------------+

   
   (`RS_AP_00138`_, `SRS_Eth_00026`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00724
      
      Verify if
      1) the ara::diag::DoIPGroupIdentification class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPGroupIdentification::Offer function
"""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00725
   :id: SWS_DM_00725
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+---------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                              |
   +-------------------+---------------------------------------------------------------------------------------+
   | **Symbol:**       | Offer()\ _`SWS_DM_00725.ara::diag::DoIPGroupIdentification::Offer`                    |
   +-------------------+---------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::DoIPGroupIdentification                                              |
   +-------------------+---------------------------------------------------------------------------------------+
   | **Syntax:**       | ``ara::core::Result<void> Offer ();``                                                 |
   +-------------------+---------------------------------------------------+-----------------------------------+
   | **Return value:** | ara::core::Result< void >                         | --                                |
   +-------------------+---------------------------------------------------+-----------------------------------+
   | **Errors:**       | DiagErrorDomain::DiagReportingErrc::kGenericError | General error occurred.           |
   +                   +---------------------------------------------------+-----------------------------------+
   |                   | DiagErrorDomain::DiagOfferErrc::kAlreadyOffered   | This service was already offered. |
   +-------------------+---------------------------------------------------+-----------------------------------+
   | **Header file:**  | #include "ara/diag/doip_group_identification.h"                                       |
   +-------------------+---------------------------------------------------------------------------------------+
   | **Description:**  | This Offer will enable the DM to forward request messages to this handler.            |
   +-------------------+---------------------------------------------------------------------------------------+

   
   (`RS_AP_00119`_, `RS_AP_00139`_, `SRS_Eth_00026`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00725
      
      Verify if
      1) the ara::diag::DoIPGroupIdentification class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPGroupIdentification::StopOffer function
"""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00726
   :id: SWS_DM_00726
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+-------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                      |
   +-------------------+-------------------------------------------------------------------------------+
   | **Symbol:**       | StopOffer()\ _`SWS_DM_00726.ara::diag::DoIPGroupIdentification::StopOffer`    |
   +-------------------+-------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::DoIPGroupIdentification                                      |
   +-------------------+-------------------------------------------------------------------------------+
   | **Syntax:**       | ``void StopOffer ();``                                                        |
   +-------------------+-------------------------------------------------------------------------------+
   | **Return value:** | None                                                                          |
   +-------------------+-------------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/doip_group_identification.h"                               |
   +-------------------+-------------------------------------------------------------------------------+
   | **Description:**  | This StopOffer will disable the forwarding of request messages from DM.       |
   +-------------------+-------------------------------------------------------------------------------+

   
   (`SRS_Eth_00026`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00726
      
      Verify if
      1) the ara::diag::DoIPGroupIdentification class with all relevant types, structs, enumerations and functions is provided and handled properly
   

DoIPPowerMode class
^^^^^^^^^^^^^^^^^^^

The *InstanceSpecifier* is only compatible with :ref:`PortInterface<ARMetaClass_PortInterface>` of
:ref:`DiagnosticDoIPPowerModeInterface<ARMetaClass_DiagnosticDoIPPowerModeInterface>`.

.. sw_req:: SWS_DM_00731
   :id: SWS_DM_00731
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +------------------+-----------------------------------------------+
   | **Kind:**        | class                                         |
   +------------------+-----------------------------------------------+
   | **Symbol:**      | DoIPPowerMode\ _`ara::diag::DoIPPowerMode`    |
   +------------------+-----------------------------------------------+
   | **Scope:**       | namespace ara::diag                           |
   +------------------+-----------------------------------------------+
   | **Syntax:**      | ``class DoIPPowerMode {...};``                |
   +------------------+-----------------------------------------------+
   | **Header file:** | #include "ara/diag/doip_power_mode.h"         |
   +------------------+-----------------------------------------------+
   | **Description:** | DiagnosticDoIPPowerModeInterface.             |
   +------------------+-----------------------------------------------+

   
   (`SRS_Eth_00080`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00731
      
      Verify if
      1) the ara::diag::DoIPPowerMode class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::PowerModeType type
""""""""""""""""""""""""

.. sw_req:: SWS_DM_00730
   :id: SWS_DM_00730
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | enumeration                                                                                                                                         |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | PowerModeType\ _`ara::diag::PowerModeType`                                                                                                          |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | namespace ara::diag                                                                                                                                 |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Underlying type:** | --                                                                                                                                                  |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``enum class PowerModeType {...};``                                                                                                                 |
   +----------------------+----------------------------------------------------------------+------------------------------------------------------------------------------------+
   | **Values:**          | kNotReady= 0x00\ _`ara::diag::PowerModeType.kNotReady`         | not all ECUs accessible via DoIP can communicate                                   |
   +                      +----------------------------------------------------------------+------------------------------------------------------------------------------------+
   |                      | kReady= 0x01\ _`ara::diag::PowerModeType.kReady`               | all ECUs accessible via DoIP can communicate                                       |
   +                      +----------------------------------------------------------------+------------------------------------------------------------------------------------+
   |                      | kNotSupported= 0x02\ _`ara::diag::PowerModeType.kNotSupported` | the Diagnostic Information Power Mode Information Request message is not supported |
   +----------------------+----------------------------------------------------------------+------------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/doip_power_mode.h"                                                                                                               |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | PowerMode as defined in ISO13400-2.                                                                                                                 |
   +----------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`SRS_Eth_00080`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00730
      
      Verify if
      1) the ara::diag::DoIPPowerMode class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPPowerMode::DoIPPowerMode function
"""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00732
   :id: SWS_DM_00732
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                         |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | DoIPPowerMode(const ara::core::InstanceSpecifier &specifier, ReentrancyType reentrancyType)\                                                                                     |
   |                      | _`SWS_DM_00732.ara::diag::DoIPPowerMode::DoIPPowerMode`                                                                                                                          |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::DoIPPowerMode                                                                                                                                                   |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``explicit DoIPPowerMode (const ara::core::InstanceSpecifier &specifier, ara::diag::ReentrancyType reentrancyType);``                                                            |
   +----------------------+---------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------+
   | **Parameters (in):** | specifier\ _`ARCppParam_SWS_DM_00732.ara::diag::DoIPPowerMode::DoIPPowerMode.specifier`           | InstanceSpecifier to an PortPrototype of an DiagnosticDoIPPowerModeInterface |
   +                      +---------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------+
   |                      | reentrancyType\ _`ARCppParam_SWS_DM_00732.ara::diag::DoIPPowerMode::DoIPPowerMode.reentrancyType` | specifies if interface is callable fully- or non-reentrant                   |
   +----------------------+---------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/doip_power_mode.h"                                                                                                                                            |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Constructor of DoIPPowerMode.                                                                                                                                                    |
   +----------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_AP_00137`_, `SRS_Eth_00080`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00732
      
      Verify if
      1) the ara::diag::DoIPPowerMode class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPPowerMode::~DoIPPowerMode function
""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00733
   :id: SWS_DM_00733
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +-----------------------+------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                     |
   +-----------------------+------------------------------------------------------------------------------+
   | **Symbol:**           | ~DoIPPowerMode()\ _`SWS_DM_00733.ara::diag::DoIPPowerMode::DoIPPowerMode`    |
   +-----------------------+------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DoIPPowerMode                                               |
   +-----------------------+------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ~DoIPPowerMode () noexcept=default;``                              |
   +-----------------------+------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                     |
   +-----------------------+------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/doip_power_mode.h"                                        |
   +-----------------------+------------------------------------------------------------------------------+
   | **Description:**      | Destructor of DoIPPowerMode.                                                 |
   +-----------------------+------------------------------------------------------------------------------+

   
   (`RS_AP_00134`_, `SRS_Eth_00080`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00733
      
      Verify if
      1) the ara::diag::DoIPPowerMode class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPPowerMode::GetDoIPPowerMode function
""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00734
   :id: SWS_DM_00734
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+---------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                        |
   +-------------------+---------------------------------------------------------------------------------+
   | **Symbol:**       | GetDoIPPowerMode()\ _`SWS_DM_00734.ara::diag::DoIPPowerMode::GetDoIPPowerMode`  |
   +-------------------+---------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::DoIPPowerMode                                                  |
   +-------------------+---------------------------------------------------------------------------------+
   | **Syntax:**       | ``virtual ara::core::Future<ara::diag::PowerModeType> GetDoIPPowerMode ()=0;``  |
   +-------------------+-------------------------------------------------+-------------------------------+
   | **Return value:** | ara::core::Future< PowerModeType >              | current diagnostic power mode |
   +-------------------+-------------------------------------------------+-------------------------------+
   | **Header file:**  | #include "ara/diag/doip_power_mode.h"                                           |
   +-------------------+---------------------------------------------------------------------------------+
   | **Description:**  | Called to get the current Power Mode for the DoIP protocol.                     |
   +-------------------+---------------------------------------------------------------------------------+

   
   (`RS_AP_00138`_, `SRS_Eth_00080`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00734
      
      Verify if
      1) the ara::diag::DoIPPowerMode class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPPowerMode::Offer function
"""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00735
   :id: SWS_DM_00735
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+---------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                              |
   +-------------------+---------------------------------------------------------------------------------------+
   | **Symbol:**       | Offer()\ _`SWS_DM_00735.ara::diag::DoIPPowerMode::Offer`                              |
   +-------------------+---------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::DoIPPowerMode                                                        |
   +-------------------+---------------------------------------------------------------------------------------+
   | **Syntax:**       | ``ara::core::Result<void> Offer ();``                                                 |
   +-------------------+---------------------------------------------------+-----------------------------------+
   | **Return value:** | ara::core::Result< void >                         | --                                |
   +-------------------+---------------------------------------------------+-----------------------------------+
   | **Errors:**       | DiagErrorDomain::DiagReportingErrc::kGenericError | General error occurred.           |
   +                   +---------------------------------------------------+-----------------------------------+
   |                   | DiagErrorDomain::DiagOfferErrc::kAlreadyOffered   | This service was already offered. |
   +-------------------+---------------------------------------------------+-----------------------------------+
   | **Header file:**  | #include "ara/diag/doip_power_mode.h"                                                 |
   +-------------------+---------------------------------------------------------------------------------------+
   | **Description:**  | This Offer will enable the DM to forward request messages to this handler.            |
   +-------------------+---------------------------------------------------------------------------------------+

   
   (`RS_AP_00119`_, `RS_AP_00139`_, `SRS_Eth_00080`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00735
      
      Verify if
      1) the ara::diag::DoIPPowerMode class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPPowerMode::StopOffer function
"""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00736
   :id: SWS_DM_00736
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+----------------------------------------------------------------------------+
   | **Kind:**         | function                                                                   |
   +-------------------+----------------------------------------------------------------------------+
   | **Symbol:**       | StopOffer()\ _`SWS_DM_00736.ara::diag::DoIPPowerMode::StopOffer`           |
   +-------------------+----------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::DoIPPowerMode                                             |
   +-------------------+----------------------------------------------------------------------------+
   | **Syntax:**       | ``void StopOffer ();``                                                     |
   +-------------------+----------------------------------------------------------------------------+
   | **Return value:** | None                                                                       |
   +-------------------+----------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/doip_power_mode.h"                                      |
   +-------------------+----------------------------------------------------------------------------+
   | **Description:**  | This StopOffer will disable the forwarding of request messages from DM.    |
   +-------------------+----------------------------------------------------------------------------+

   
   (`SRS_Eth_00080`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00736
      
      Verify if
      1) the ara::diag::DoIPPowerMode class with all relevant types, structs, enumerations and functions is provided and handled properly
   

DoIPActivationLine class
^^^^^^^^^^^^^^^^^^^^^^^^

The *InstanceSpecifier* is only compatible with PortInterface of
:ref:`DiagnosticDoIPActivationLineInterface<ARMetaClass_DiagnosticDoIPActivationLineInterface>`. Note : For
DoIPActivationLineInterface, DM has to have a R-PORT.

.. sw_req:: SWS_DM_00830
   :id: SWS_DM_00830
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +------------------+---------------------------------------------------------+
   | **Kind:**        | class                                                   |
   +------------------+---------------------------------------------------------+
   | **Symbol:**      | DoIPActivationLine\ _`ara::diag::DoIPActivationLine`    |
   +------------------+---------------------------------------------------------+
   | **Scope:**       | namespace ara::diag                                     |
   +------------------+---------------------------------------------------------+
   | **Syntax:**      | ``class DoIPActivationLine {...};``                     |
   +------------------+---------------------------------------------------------+
   | **Header file:** | #include "ara/diag/doip_activationline.h"               |
   +------------------+---------------------------------------------------------+
   | **Description:** | DiagnosticDoIPActivationLineInterface.                  |
   +------------------+---------------------------------------------------------+

   
   (`RS_Diag_04242`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00830
      
      Verify if
      1) the ara::diag::DoIPActivationLine class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPActivationLine::DoIPActivationLine function
"""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00831
   :id: SWS_DM_00831
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**            | function                                                                                                                                                                              |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**          | DoIPActivationLine(const ara::core::InstanceSpecifier &specifier)\                                                                                                                    |
   |                      | _`SWS_DM_00831.ara::diag::DoIPActivationLine::DoIPActivationLine`                                                                                                                     |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**           | class ara::diag::DoIPActivationLine                                                                                                                                                   |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**          | ``explicit DoIPActivationLine (const ara::core::InstanceSpecifier &specifier);``                                                                                                      |
   +----------------------+---------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+
   | **Parameters (in):** | specifier\ _`ARCppParam_SWS_DM_00831.ara::diag::DoIPActivationLine::DoIPActivationLine.specifier` | InstanceSpecifier to an PortPrototype of an DiagnosticDoIPActivationLineInterface |
   +----------------------+---------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+
   | **Header file:**     | #include "ara/diag/doip_activationline.h"                                                                                                                                             |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**     | Constructor of DoIPActivationLine.                                                                                                                                                    |
   +----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04242`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00831
      
      Verify if
      1) the ara::diag::DoIPActivationLine class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPActivationLine::~DoIPActivationLine function
""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00832
   :id: SWS_DM_00832
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Symbol:**           | ~DoIPActivationLine()\ _`SWS_DM_00832.ara::diag::DoIPActivationLine::DoIPActivationLine`    |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::diag::DoIPActivationLine                                                         |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``virtual ~DoIPActivationLine () noexcept=default;``                                        |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                    |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/diag/doip_activationline.h"                                                   |
   +-----------------------+---------------------------------------------------------------------------------------------+
   | **Description:**      | Destructor of DoIPActivationLine.                                                           |
   +-----------------------+---------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04242`_, `RS_AP_00134`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00832
      
      Verify if
      1) the ara::diag::DoIPActivationLine class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPActivationLine::GetNetworkInterfaceId function
""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00833
   :id: SWS_DM_00833
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                                        |
   +-------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Symbol:**       | GetNetworkInterfaceId()\ _`SWS_DM_00833.ara::diag::DoIPActivationLine::GetNetworkInterfaceId`                   |
   +-------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::DoIPActivationLine                                                                             |
   +-------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``virtual ara::core::Future<std::uint8_t> GetNetworkInterfaceId ()=0;``                                         |
   +-------------------+-------------------------------------------+---------------------------------------------------------------------+
   | **Return value:** | ara::core::Future< std::uint8_t >         | network interface id for which this activation line is responsible. |
   +-------------------+-------------------------------------------+---------------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/doip_activationline.h"                                                                       |
   +-------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Description:**  | Called to get the network interface Id (see DoIpNetworkConfiguration.networkInterfaceId) for which this         |
   |                   | DoIPActivationLine instance is responsible.                                                                     |
   +-------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Notes:**        | If the reported DoIpNetworkConfiguration.networkInterfaceId belongs to a DoIpNetworkConfiguration with property |
   |                   | isActivationLineDependent = 'FALSE', this is an error!                                                          |
   +-------------------+-----------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04242`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00833
      
      Verify if
      1) the ara::diag::DoIPActivationLine class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPActivationLine::UpdateActivationLineState function
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00834
   :id: SWS_DM_00834
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +---------------------------+-----------------------------------------------------------------------------------------------------------+
   | **Kind:**                 | function                                                                                                  |
   +---------------------------+-----------------------------------------------------------------------------------------------------------+
   | **Symbol:**               | UpdateActivationLineState(bool)\ _`SWS_DM_00834.ara::diag::DoIPActivationLine::UpdateActivationLineState` |
   +---------------------------+-----------------------------------------------------------------------------------------------------------+
   | **Scope:**                | class ara::diag::DoIPActivationLine                                                                       |
   +---------------------------+-----------------------------------------------------------------------------------------------------------+
   | **Syntax:**               | ``virtual void UpdateActivationLineState (bool)=0;``                                                      |
   +---------------------------+------------------------------------------------------------------------------------------------------+----+
   | **DIRECTION NOT DEFINED** | bool\ _`ARCppParam_SWS_DM_00834.ara::diag::DoIPActivationLine::UpdateActivationLineState.bool`       | -- |
   +---------------------------+------------------------------------------------------------------------------------------------------+----+
   | **Return value:**         | None                                                                                                      |
   +---------------------------+-----------------------------------------------------------------------------------------------------------+
   | **Header file:**          | #include "ara/diag/doip_activationline.h"                                                                 |
   +---------------------------+-----------------------------------------------------------------------------------------------------------+
   | **Description:**          | Called to update current activation line state.                                                           |
   +---------------------------+-----------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04242`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00834
      
      Verify if
      1) the ara::diag::DoIPActivationLine class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPActivationLine::GetActivationLineState function
"""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00835
   :id: SWS_DM_00835
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+-------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                        |
   +-------------------+-------------------------------------------------------------------------------------------------+
   | **Symbol:**       | GetActivationLineState()\ _`SWS_DM_00835.ara::diag::DoIPActivationLine::GetActivationLineState` |
   +-------------------+-------------------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::DoIPActivationLine                                                             |
   +-------------------+-------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``virtual ara::core::Future<bool> GetActivationLineState ()=0;``                                |
   +-------------------+---------------------------------------+---------------------------------------------------------+
   | **Return value:** | ara::core::Future< bool >             | TRUE in case the activation line is active, else FALSE. |
   +-------------------+---------------------------------------+---------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/doip_activationline.h"                                                       |
   +-------------------+-------------------------------------------------------------------------------------------------+
   | **Description:**  | Called to get the current activation line state.                                                |
   +-------------------+-------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04242`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00835
      
      Verify if
      1) the ara::diag::DoIPActivationLine class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPActivationLine::Offer function
""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00836
   :id: SWS_DM_00836
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+---------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                          |
   +-------------------+---------------------------------------------------------------------------------------------------+
   | **Symbol:**       | Offer()\ _`SWS_DM_00836.ara::diag::DoIPActivationLine::Offer`                                     |
   +-------------------+---------------------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::DoIPActivationLine                                                               |
   +-------------------+---------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``ara::core::Result<void> Offer ();``                                                             |
   +-------------------+---------------------------------------------------------------+-----------------------------------+
   | **Return value:** | ara::core::Result< void >                                     | --                                |
   +-------------------+---------------------------------------------------------------+-----------------------------------+
   | **Errors:**       | DiagErrorDomain::DiagReportingErrc::kGenericError             | General error occurred.           |
   +                   +---------------------------------------------------------------+-----------------------------------+
   |                   | DiagErrorDomain::DiagOfferErrc::kAlreadyOffered               | This service was already offered. |
   +-------------------+---------------------------------------------------------------+-----------------------------------+
   | **Header file:**  | #include "ara/diag/doip_activationline.h"                                                         |
   +-------------------+---------------------------------------------------------------------------------------------------+
   | **Description:**  | This Offer will enable the DM to listen to activation line state changes for the given interface. |
   +-------------------+---------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04242`_, `RS_AP_00119`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00836
      
      Verify if
      1) the ara::diag::DoIPActivationLine class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPActivationLine::StopOffer function
""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00837
   :id: SWS_DM_00837
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                     |
   +-------------------+------------------------------------------------------------------------------+
   | **Symbol:**       | StopOffer()\ _`SWS_DM_00837.ara::diag::DoIPActivationLine::StopOffer`        |
   +-------------------+------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::DoIPActivationLine                                          |
   +-------------------+------------------------------------------------------------------------------+
   | **Syntax:**       | ``void StopOffer ();``                                                       |
   +-------------------+------------------------------------------------------------------------------+
   | **Return value:** | None                                                                         |
   +-------------------+------------------------------------------------------------------------------+
   | **Header file:**  | #include "ara/diag/doip_activationline.h"                                    |
   +-------------------+------------------------------------------------------------------------------+
   | **Description:**  | This StopOffer will disable the provision of activation line state to DM.    |
   +-------------------+------------------------------------------------------------------------------+

   
   (`RS_Diag_04242`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00837
      
      Verify if
      1) the ara::diag::DoIPActivationLine class with all relevant types, structs, enumerations and functions is provided and handled properly
   

DoIPTriggerVehicleAnnouncement class
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

For
:ref:`DiagnosticDoIPTriggerVehicleAnnouncementInterface<ARMetaClass_DiagnosticDoIPTriggerVehicleAnnouncementInterface>`,
DM has to provide a P-Port per supported DoIP network interface.

.. sw_req:: SWS_DM_00820
   :id: SWS_DM_00820
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +------------------+---------------------------------------------------------------------------------+
   | **Kind:**        | class                                                                           |
   +------------------+---------------------------------------------------------------------------------+
   | **Symbol:**      | DoIPTriggerVehicleAnnouncement\ _`ara::diag::DoIPTriggerVehicleAnnouncement`    |
   +------------------+---------------------------------------------------------------------------------+
   | **Scope:**       | namespace ara::diag                                                             |
   +------------------+---------------------------------------------------------------------------------+
   | **Syntax:**      | ``class DoIPTriggerVehicleAnnouncement {...};``                                 |
   +------------------+---------------------------------------------------------------------------------+
   | **Header file:** | #include "ara/diag/doip_trigger_announcement.h"                                 |
   +------------------+---------------------------------------------------------------------------------+
   | **Description:** | DiagnosticDoIPTriggerVehicleAnnouncement.                                       |
   +------------------+---------------------------------------------------------------------------------+

   
   (`RS_Diag_04242`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00820
      
      Verify if
      1) the ara::diag::DoIPTriggerVehicleAnnouncement class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPTriggerVehicleAnnouncement::GetDoIPTriggerVehicleAnnouncement function
""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00821
   :id: SWS_DM_00821
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +-------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Kind:**         | function                                                                                                        |
   +-------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Symbol:**       | GetDoIPTriggerVehicleAnnouncement()\                                                                            |
   |                   | _`SWS_DM_00821.ara::diag::DoIPTriggerVehicleAnnouncement::GetDoIPTriggerVehicleAnnouncement`                    |
   +-------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Scope:**        | class ara::diag::DoIPTriggerVehicleAnnouncement                                                                 |
   +-------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Syntax:**       | ``static ara::core::Result<ara::diag::DoIPTriggerVehicleAnnouncement&> GetDoIPTriggerVehicleAnnouncement ();``  |
   +-------------------+-------------------------------------------------------------------------+---------------------------------------+
   | **Return value:** | ara::core::Result< DoIPTriggerVehicleAnnouncement & >                   | DoIPTriggerVehicleAnnouncement object |
   +-------------------+-------------------------------------------------------------------------+---------------------------------------+
   | **Header file:**  | #include "ara/diag/doip_trigger_announcement.h"                                                                 |
   +-------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Description:**  | Get DoIPTriggerVehicleAnnouncement interface from DM.                                                           |
   +-------------------+-----------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04242`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00821
      
      Verify if
      1) the ara::diag::DoIPTriggerVehicleAnnouncement class with all relevant types, structs, enumerations and functions is provided and handled properly
   

diag::DoIPTriggerVehicleAnnouncement::TriggerVehicleAnnouncement function
"""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""""

.. sw_req:: SWS_DM_00822
   :id: SWS_DM_00822
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   +---------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**                 | function                                                                                                                 |
   +---------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**               | TriggerVehicleAnnouncement(std::uint8_t networkInterfaceId)\                                                             |
   |                           | _`SWS_DM_00822.ara::diag::DoIPTriggerVehicleAnnouncement::TriggerVehicleAnnouncement`                                    |
   +---------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**                | class ara::diag::DoIPTriggerVehicleAnnouncement                                                                          |
   +---------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**               | ``virtual ara::core::Result<void> TriggerVehicleAnnouncement (std::uint8_t networkInterfaceId)=0;``                      |
   +---------------------------+---------------------------------------------------------------------------------------------------------------------+----+
   | **DIRECTION NOT DEFINED** | networkInterfaceId\                                                                                                 | -- |
   |                           | _`ARCppParam_SWS_DM_00822.ara::diag::DoIPTriggerVehicleAnnouncement::TriggerVehicleAnnouncement.networkInterfaceId` |    |
   +---------------------------+---------------------------------------------------------------------------------------------------------------------+----+
   | **Return value:**         | ara::core::Result< void >                                                                                           | -- |
   +---------------------------+---------------------------------------------------------------------------------------------------------------------+----+
   | **Header file:**          | #include "ara/diag/doip_trigger_announcement.h"                                                                          |
   +---------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Description:**          | Called by application to trigger DM sending out vehicle announcements on the given network interface Id.                 |
   +---------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Notes:**                | If the reported DoIpNetworkConfiguration.networkInterfaceId belongs to a DoIpNetworkConfiguration with property          |
   |                           | isActivationLineDependent = 'TRUE', this is an error as on those interfaces sending of announcements happens             |
   |                           | automatically after activation line going up/ip address assignment.                                                      |
   +---------------------------+--------------------------------------------------------------------------------------------------------------------------+

   
   (`RS_Diag_04242`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00822
      
      Verify if
      1) the ara::diag::DoIPTriggerVehicleAnnouncement class with all relevant types, structs, enumerations and functions is provided and handled properly
   
