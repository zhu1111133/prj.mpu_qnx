.. _PTP_Library_SWS_TimeSynchronization:

##############################
Specification of tsync-ptp-lib
##############################

   ========================== ==============================
   Document Title             Specification of tsync-ptp-lib
   Document Owner
   Document Responsibility
   Document Identification
   Document Classifications
   Document status
   Part of AUTOSAR Standard   NO
   Part of Standard Release
   ========================== ==============================

.. sw_req:: Preallocation of required resources
   :id: SWS_TSYNC_PTP_LIB_0001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_TSYNC_PTP_LIBRARY

   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                               |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | ``TSync_Open``                                                                                                         |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | global                                                                                                                 |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``TSync_ReturnType TSync_Open(void)``                                                                                  |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "tsync_ptp_lib.h"                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | Performs basic initialization of the tsync-ptp-lib. E_OK is return on success, E_NOT_OK otherwise.                     |
   +------------------+------------------------------------------------------------------------------------------------------------------------+


   .. verify:: VC_SWS_TSYNC_PTP_LIB_0001
      :id: VC_SWS_TSYNC_PTP_LIB_0001

      Verify that the initialization of library is successful

.. sw_req:: Releasing of preallocated resources
   :id: SWS_TSYNC_PTP_LIB_0002
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_TSYNC_PTP_LIBRARY

   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                               |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | ``TSync_Close``                                                                                                        |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | global                                                                                                                 |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``void TSync_Close(void)``                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "tsync_ptp_lib.h"                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | Shuts down the tsync-ptp-lib. Allocated resources are released.                                                        |
   +------------------+------------------------------------------------------------------------------------------------------------------------+


   .. verify:: VC_SWS_TSYNC_PTP_LIB_0002
      :id: VC_SWS_TSYNC_PTP_LIB_0002

      Verify that the library is shutdown successfully

.. sw_req:: Opening the Timebase
   :id: SWS_TSYNC_PTP_LIB_0003
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_TSYNC_PTP_LIBRARY

   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                               |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | ``TSync_OpenTimebase``                                                                                                 |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | global                                                                                                                 |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``TSync_TimeBaseHandleType TSync_OpenTimebase(TSync_SynchronizedTimeBaseType timeBaseId)``                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "tsync_ptp_lib.h"                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | Return a timebase handle upon passing the valid timebase identifier                                                    |
   +------------------+------------------------------------------------------------------------------------------------------------------------+

   .. verify:: VC_SWS_TSYNC_PTP_LIB_0003
      :id: VC_SWS_TSYNC_PTP_LIB_0003

      Check that a valid Timebase handle is returned on passing a valid timeBaseId to open the Timebase or else return TSYNC_INVALID_HANDLE if the Timebase can't be opened

.. sw_req:: Closing the Timebase
   :id: SWS_TSYNC_PTP_LIB_0004
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_TSYNC_PTP_LIBRARY

   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                               |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | ``TSync_CloseTimebase``                                                                                                |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | global                                                                                                                 |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``void TSync_CloseTimebase(TSync_TimeBaseHandleType timeBaseHandle)``                                                  |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "tsync_ptp_lib.h"                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | Closes and invalidates a given timebase handle                                                                         |
   +------------------+------------------------------------------------------------------------------------------------------------------------+

   .. verify:: VC_SWS_TSYNC_PTP_LIB_0004
      :id: VC_SWS_TSYNC_PTP_LIB_0004

      Check that a open Timebase is closed and Timebase handle is invalidated

.. sw_req:: Write the Timebase information
   :id: SWS_TSYNC_PTP_LIB_0005
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_TSYNC_PTP_LIBRARY

   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                               |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | ``TSync_BusSetGlobalTime``                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | global                                                                                                                 |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``TSync_ReturnType TSync_BusSetGlobalTime(...)``                                                                       |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "tsync_ptp_lib.h"                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | Allows the Time Base Provider Modules to forward a new Global Time.  E_OK is return on success, E_NOT_OK otherwise.    |
   +------------------+------------------------------------------------------------------------------------------------------------------------+

   .. verify:: VC_SWS_TSYNC_PTP_LIB_0005
      :id: VC_SWS_TSYNC_PTP_LIB_0005

      Check that TSync_BusSetGlobalTime can be used to update local timebase information and returns E_OK on successful completion

.. sw_req:: Read the Timebase information
   :id: SWS_TSYNC_PTP_LIB_0006
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_TSYNC_PTP_LIBRARY

   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                               |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | ``TSync_BusGetGlobalTime``                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | global                                                                                                                 |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``TSync_ReturnType TSync_BusGetGlobalTime(...)``                                                                       |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "tsync_ptp_lib.h"                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | Allows the Time Base Provider and Consumer Module to get a Global Time.  E_OK is return on success, E_NOT_OK otherwise.|
   +------------------+------------------------------------------------------------------------------------------------------------------------+

   .. verify:: VC_SWS_TSYNC_PTP_LIB_0006
      :id: VC_SWS_TSYNC_PTP_LIB_0006

      Check that TSync_BusGetGlobalTime can be used to read local timebase information and returns E_OK on successful completion

.. sw_req:: Trigger ptpd to do transmission
   :id: SWS_TSYNC_PTP_LIB_0007
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_TSYNC_PTP_LIBRARY

   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                               |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | ``TSync_TransmitGlobalTime``                                                                                           |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | global                                                                                                                 |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``TSync_ReturnType TSync_TransmitGlobalTime(TSync_TimeBaseHandleType timeBaseHandle)``                                 |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "tsync_ptp_lib.h"                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | This function shall trigger the transmission of timestamp updates on the bus.                                          |
   |                  | Function shall be only used for a valid timeBaseHandle. E_OK is return on success, E_NOT_OK otherwise.                 |
   +------------------+------------------------------------------------------------------------------------------------------------------------+

   .. verify:: VC_SWS_TSYNC_PTP_LIB_0007
      :id: VC_SWS_TSYNC_PTP_LIB_0007

      Check that TSync_TransmitGlobalTime is used to trigger ptpd for actual transmission

.. sw_req:: Access to VLT
   :id: SWS_TSYNC_PTP_LIB_0008
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_TSYNC_PTP_LIBRARY

   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                               |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | ``TSync_GetCurrentVirtualLocalTime``                                                                                   |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | global                                                                                                                 |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``TSync_ReturnType TSync_GetCurrentVirtualLocalTime(..);``                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "tsync_ptp_lib.h"                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | The tsync-ptp-lib shall provide access to the virtual local time (VLT) for timebase interpolation.                     |
   |                  | E_OK is return on success, E_NOT_OK otherwise.                                                                         |
   +------------------+------------------------------------------------------------------------------------------------------------------------+

   .. verify:: VC_SWS_TSYNC_PTP_LIB_0008
      :id: VC_SWS_TSYNC_PTP_LIB_0008

      Check that TSync_GetCurrentVirtualLocalTime returns the VLT of the referenced Time Base

.. sw_req:: Register callbacks for ptpd
   :id: SWS_TSYNC_PTP_LIB_0009
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_TSYNC_PTP_LIBRARY

   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                               |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | ``TSync_RegisterTransmitGlobalTimeCallback``                                                                           |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | global                                                                                                                 |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``TSync_ReturnType TSync_RegisterTransmitGlobalTimeCallback(...)``                                                     |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "tsync_ptp_lib.h"                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | The tsync-ptp-lib shall provide interfaces that allows PTP Daemon to register                                          |
   |                  | callbacks and make immediate transmissions. E_OK is return on success, E_NOT_OK otherwise.                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+

   .. verify:: VC_SWS_TSYNC_PTP_LIB_0009
      :id: VC_SWS_TSYNC_PTP_LIB_0009

      Verify that a callback function is registered for triggering transmission of timebase information updates on the bus

.. sw_req:: Interface to set Timeout status for a timebase
   :id: SWS_TSYNC_PTP_LIB_0010
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_TSYNC_PTP_LIBRARY

   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                               |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | ``TSync_SetTimeoutStatus``                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | global                                                                                                                 |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``TSync_ReturnType TSync_SetTimeoutStatus(TSync_TimeBaseHandleType timeBaseHandle)``                                   |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "tsync_ptp_lib.h"                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | The tsync-ptp-lib shall provide an interface that allows TimeSync Consumers to set TimebaseStatus to                   |
   |                  | TimeOut. E_OK is returned on success, E_NOT_OK otherwise.                                                              |
   +------------------+------------------------------------------------------------------------------------------------------------------------+

   .. verify:: VC_SWS_TSYNC_PTP_LIB_0010
      :id: VC_SWS_TSYNC_PTP_LIB_0010

      Verify that the Timeout bit is set for the referenced Time Base by reading the time back.

.. sw_req:: Interface to read the configuration of a timebase
   :id: SWS_TSYNC_PTP_LIB_0011
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_TSYNC_PTP_LIBRARY

   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**        | function                                                                                                               |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**      | ``TSync_GetTimebaseConfiguration``                                                                                     |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**       | global                                                                                                                 |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**      | ``TSync_ReturnType TSync_GetTimebaseConfiguration(TSync_TimeBaseHandleType timeBaseHandle,                             |
   |                  |                TSync_TimeBaseConfiguration* config)``                                                                  |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Header file:** | #include "tsync_ptp_lib.h"                                                                                             |
   +------------------+------------------------------------------------------------------------------------------------------------------------+
   | **Description:** | The tsync-ptp-lib shall provide an interface that allows the configuration of a timebase resource to be retrieved.     |
   |                  | E_OK is returned on success, E_NOT_OK otherwise.                                                                       |
   +------------------+------------------------------------------------------------------------------------------------------------------------+

   .. verify:: VC_SWS_TSYNC_PTP_LIB_0011
      :id: VC_SWS_TSYNC_PTP_LIB_0011

      Verify that the configuration of a timebase can be retrieved successfully.
