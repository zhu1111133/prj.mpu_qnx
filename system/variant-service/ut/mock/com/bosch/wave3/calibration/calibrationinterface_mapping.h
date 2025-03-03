/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/

#ifndef COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_MAPPING_HPP_INCLUDED
#define COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/Service.hpp"

namespace com {
namespace bosch {
namespace wave3 {
namespace calibration {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: CalibrationInterface
 * 
 * *****************************/


 /***************
 * Events
 * **************/

/** \brief SomeIp event configuration */
static ::com::config::someip::Event CalibrationInterface_EventConfigs[]
{
    {"xxtrinsic", 1U, 10240U, false, ara::com::TransportLayerProtocolEnum::UDP, 1404U}
};


 /***************
 * Methods
 * **************/

/** \brief SomeIp method configuration */
static ::com::config::someip::Method CalibrationInterface_MethodConfigs[]
{
    {"EolCalibResultSet", 1U, 10240U, 10240U},
    {"EolCalibResultGet", 2U, 10240U, 10240U},
    {"SensorXxtrinsicSet", 3U, 20480U, 20480U},
    {"SensorXxtrinsicGet", 4U, 20480U, 20480U},
    {"calibrationFileSet", 5U, 10240U, 10240U},
    {"calibrationFileGet", 6U, 10240U, 10240U},
    {"provisionDataGet", 7U, 10240U, 10240U}
};



/******************************
 *
 * Service Configuration: CalibrationInterface
 * 
 * *****************************/
 /** \brief Configuration Container */
static ::com::config::someip::ServiceInterface CalibrationInterface_ServiceIntfCfg
{
    20U,
    1U,
    1U,
    CalibrationInterface_EventConfigs,
    CalibrationInterface_MethodConfigs,
    nullptr
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR SOMEIP
 *
 * ***************************************************************/

static ::com::config::someip::ProvidedServiceInstance CalibrationInterface_ProvidedSomeIpServiceInstances[]
{
    {
        &CalibrationInterface_ServiceIntfCfg,
        18U
    }
};


/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR SOMEIP
 *
 * ***************************************************************/

static ::com::config::someip::RequiredServiceInstance CalibrationInterface_RequiredSomeIpServiceInstances[]
{
    {
        &CalibrationInterface_ServiceIntfCfg,
        18U,
        0U,
        true,
        {
        }
    }
};

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service CalibrationInterfaceCfg
{
    "CalibrationInterface",
    nullptr,
    nullptr,
    CalibrationInterface_ProvidedSomeIpServiceInstances,
    CalibrationInterface_RequiredSomeIpServiceInstances
};

} // namespace calibration
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
