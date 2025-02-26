/*!
 * \file
 *
 * \brief      Mock for Factory Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_FACTORY_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_FACTORY_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_Factory.h>
#include <dia_defsUds.h>
#include <utests/mocks/dia_SingletonMock.h>

using namespace testing;

namespace dia {

namespace ukernel {

struct CommonNRCMapping
{
   const std::vector<ukernel::NRCConfig> m_CommonNRCMapping =
   {
      { DIA_E_CONDITIONS_NOT_CORRECT,                         engine::defsUds::DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT                         },
      { DIA_E_OUT_OF_RANGE,                                   engine::defsUds::DIA_E_U8_UDS_OUT_OF_RANGE                                   },
      { DIA_E_SEQUENCE_ERROR,                                 engine::defsUds::DIA_E_U8_UDS_SEQUENCE_ERROR                                 },
      { DIA_E_BUSY_REPEAT,                                    engine::defsUds::DIA_E_U8_UDS_BUSY_REPEAT                                    },
      { DIA_E_GENERAL_REJECT,                                 engine::defsUds::DIA_E_U8_UDS_GENERAL_REJECT                                 },
      { DIA_E_GENERAL_PROGRAMMING_FAILURE,                    engine::defsUds::DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE                    },
      { DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT,       engine::defsUds::DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT       },
      { DIA_E_ROUTINE_NOT_COMPLETE,                           engine::defsUds::DIA_E_U8_UDS_ROUTINE_NOT_COMPLETE                           },
      { DIA_E_SECURITY_ACCESS_DENIED,                         engine::defsUds::DIA_E_U8_UDS_SECURITY_ACCESS_DENIED                         },
      { DIA_E_INVALID_SECURITY_KEY,                           engine::defsUds::DIA_E_U8_UDS_INVALID_KEY                                    },
      { DIA_E_EXCEED_NUMBER_OF_ATTEMPTS,                      engine::defsUds::DIA_E_U8_UDS_EXCEED_NUMBER_OF_ATTEMPTS                      },
      { DIA_E_REQUIRED_TIME_DELAY_NOT_EXPIRED,                engine::defsUds::DIA_E_U8_UDS_REQUIRED_TIME_DELAY_NOT_EXPIRED                },
      { DIA_E_SERVICE_NOT_SUPPORTED,                          engine::defsUds::DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED                          },
      { DIA_E_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION,        engine::defsUds::DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION        },
      { DIA_E_SUBFUNCTION_NOT_SUPPORTED,                      engine::defsUds::DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED                      },
      { DIA_E_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION,    engine::defsUds::DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION    },
      { DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED,                   engine::defsUds::DIA_E_U8_UDS_UPLOAD_DOWNLOAD_NOT_ACCEPTED                   },
      { DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_DIR_READ,          engine::defsUds::DIA_E_U8_UDS_UPLOAD_DOWNLOAD_NOT_ACCEPTED                   },
      { DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_ADD,          engine::defsUds::DIA_E_U8_UDS_UPLOAD_DOWNLOAD_NOT_ACCEPTED                   },
      { DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_DELETE,       engine::defsUds::DIA_E_U8_UDS_UPLOAD_DOWNLOAD_NOT_ACCEPTED                   },
      { DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_READ,         engine::defsUds::DIA_E_U8_UDS_UPLOAD_DOWNLOAD_NOT_ACCEPTED                   },
      { DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_REPLACE,      engine::defsUds::DIA_E_U8_UDS_UPLOAD_DOWNLOAD_NOT_ACCEPTED                   },
      { DIA_E_WRONG_BLOCK_SEQUENCE_NUMBER,                    engine::defsUds::DIA_E_U8_UDS_WRONG_BLOCK_SEQUENCE_NUMBER                    },
      { DIA_E_TRANSFER_DATA_SUSPENDED,                        engine::defsUds::DIA_E_U8_UDS_TRANSFER_DATA_SUSPENDED                        },
      { DIA_E_ENGINE_IS_RUNNING,                              engine::defsUds::DIA_E_U8_UDS_ENGINE_IS_RUNNING                              },
      { DIA_E_VEHICLE_SPEED_TOO_HIGH,                         engine::defsUds::DIA_E_U8_UDS_VEHICLE_SPEED_TOO_HIGH                         },
      { DIA_E_VOLTAGE_TOO_LOW,                                engine::defsUds::DIA_E_U8_UDS_VOLTAGE_TOO_LOW                                },
      { DIA_E_VOLTAGE_TOO_HIGH,                               engine::defsUds::DIA_E_U8_UDS_VOLTAGE_TOO_HIGH                               },
      { DIA_E_ACCESS_SERVICE_NOT_SUPPORTED,                   engine::defsUds::DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED                          },
      { DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION,        engine::defsUds::DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION        },
      { DIA_E_ACCESS_DID_NOT_SUPPORTED,                       engine::defsUds::DIA_E_U8_UDS_OUT_OF_RANGE                                   },
      { DIA_E_ACCESS_DID_NOT_SUPPORTED_BY_SESSION,            engine::defsUds::DIA_E_U8_UDS_OUT_OF_RANGE                                   },
      { DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED,                   engine::defsUds::DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED                      },
      { DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION,        engine::defsUds::DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION    },
      { DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_CALIBRATION,    engine::defsUds::DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT                         },
      { DIA_E_ACCESS_REJECTED_BY_SECURITY_LEVEL,              engine::defsUds::DIA_E_U8_UDS_SECURITY_ACCESS_DENIED                         },
      { DIA_E_ACCESS_INVALID_FORMAT,                          engine::defsUds::DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT       },
      { DIA_E_ACCESS_GENERAL_PROGRAMMING_FAILURE,             engine::defsUds::DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE                    },
      { DIA_E_SERVICE_HANDLER_NOT_AVAILABLE,                  engine::defsUds::DIA_E_U8_UDS_OUT_OF_RANGE                                   },
      { DIA_E_IOCTRL_PRECONDITIONS_NOT_MATCHED,               engine::defsUds::DIA_E_U8_UDS_SEQUENCE_ERROR                                 },
      { DIA_E_UPLOAD_DOWNLOAD_REJECTED_DUE_TO_POWER_LEVEL,    engine::defsUds::DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT                         },
      { DIA_E_UPLOAD_DOWNLOAD_REQUEST_NO_STRATEGY,            engine::defsUds::DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT                         },
      { DIA_E_UPLOAD_DOWNLOAD_TRANSFER_NO_STRATEGY,           engine::defsUds::DIA_E_U8_UDS_SEQUENCE_ERROR                                 },
      { DIA_E_UPLOAD_DOWNLOAD_EXIT_NO_STRATEGY,               engine::defsUds::DIA_E_U8_UDS_SEQUENCE_ERROR                                 },
      { DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED,              engine::defsUds::DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED                      },
      { DIA_E_FAILURE_PREVENTS_EXECUTION_OF_REQUESTED_ACTION, engine::defsUds::DIA_E_U8_UDS_FAILURE_PREVENTS_EXECUTION_OF_REQUESTED_ACTION }
   };
};

class MockFactory
   : public Factory,
     public SingletonMockUTGetter<Factory, MockFactory>
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockFactory );

public:
   MOCK_METHOD( tDiaResult, makePlugins, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, makeAdapters, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, makeConfigurations, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, makeEngines, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, makeProperties, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, makeServiceHandlers, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, makeEvents, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, setup, ( ), ( override ) );
};

Factory* getInstanceOfFactory();
void releaseInstanceOfFactory();

} // namespace ukernel

} // namespace dia
#endif // DIA_UCORE_DIA_MOCK_FACTORY_H_INCLUDED
