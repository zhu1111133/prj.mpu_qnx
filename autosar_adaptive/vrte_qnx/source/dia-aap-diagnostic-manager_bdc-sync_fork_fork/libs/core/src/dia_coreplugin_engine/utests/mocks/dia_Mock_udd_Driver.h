/**
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights Reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_MOCK_DIA_MOCK_UDD_DRIVER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_MOCK_DIA_MOCK_UDD_DRIVER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <udd_IDriver.h>

namespace dia {

namespace engine {

class MockUDDDriver
   : public dia::udd::udd_IDriverImpl
{
   using Base = dia::udd::udd_IDriverImpl;
public:
   MockUDDDriver()
      : Base()
   {
   }

   MOCK_METHOD( tDiaResult, sendAsync, ( dia::UID uid, const ::dia::udd::udd_CommData& data ), ( override ) );
   MOCK_METHOD( tDiaResult, sendAsync, ( dia::UID uid, const uint8_t data[], uint16_t length ), ( override ) );
   MOCK_METHOD( tDiaResult, sendAsync, ( dia::UID uid, std::shared_ptr<ukernel::Message>, dia::udd::udd_IDriver::CbFuncAck ), ( override ) );
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_MOCK_DIA_MOCK_UDD_DRIVER_H_INCLUDED
