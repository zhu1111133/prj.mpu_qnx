/*
 * ServiceResponse.h
 *
 *  Created on: 05.08.2020
 *      Author: SOG1WA3
 */

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_SERVICERESPONSE_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_SERVICERESPONSE_H_

#include <ara/core/vector.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceNegativeResponseCode.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

class ServiceResponse
{
public:
   ara::core::Vector<uint8_t>     response_data;
   UdsServiceNegativeResponseCode response_code;
};

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
