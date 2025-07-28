/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_IDENT_READ_H_INCLUDED
#define DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_IDENT_READ_H_INCLUDED

#include <dia_ServiceHandlerUDS.h>

namespace dia {
namespace engine {

class ServiceHandlerGenericIdentRead : public engine::ServiceHandlerUDS
{
public:
   ServiceHandlerGenericIdentRead(const char* name, uint8_t sid, uint8_t did) : ServiceHandlerUDS(name,sid,(uint8_t) did) {}
   ServiceHandlerGenericIdentRead(const char* name, uint8_t sid, uint16_t did) : ServiceHandlerUDS(name,sid,did) {}
   virtual ~ServiceHandlerGenericIdentRead() {}
};

} // namespace engine
} // namespace dia {

#endif // DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_IDENT_READ_H_INCLUDED
