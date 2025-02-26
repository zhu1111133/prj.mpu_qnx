/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DOIP_UTESTS_MOCKS_DOIP_CHANNEL_CREATOR_H_
#define DIA_COREPLUGIN_DOIP_UTESTS_MOCKS_DOIP_CHANNEL_CREATOR_H_

// project headers
#include <dia_IDoIPChannelCreator.h>

// 3rd library headers
#include "gmock/gmock.h"

namespace dia {

namespace doip {

class MockIDoIPChannelCreator
   : public IDoIPChannelCreator
{
public:
   MOCK_METHOD( bool, fits, ( DoIP_ChannelType type, uint16_t testerSA, uint16_t targetSA ) );
   MOCK_METHOD( DoIP_Channel*, createChannel, ( DoIPChannelCreationParams const& chnCreationParams ) );
};

} // namespace doip

} // namespace dia

#endif // DIA_COREPLUGIN_DOIP_UTESTS_MOCKS_DOIP_CHANNEL_CREATOR_H_
