/**
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_MOCK_ICOMM_CHANNEL_LISTENER_H_INCLUDED
#define DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_MOCK_ICOMM_CHANNEL_LISTENER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.

#include <udd_CommChannelListener.h>

namespace dia {

namespace udd {

class TestClassCommChannelListener
   : public ICommChannelListenerImpl
{
public:
   TestClassCommChannelListener()
   {
   }

   ~TestClassCommChannelListener()
   {
   }
};

} // namespace udd

} // namespace dia

#endif // DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_MOCK_ICOMM_CHANNEL_LISTENER_H_INCLUDED
