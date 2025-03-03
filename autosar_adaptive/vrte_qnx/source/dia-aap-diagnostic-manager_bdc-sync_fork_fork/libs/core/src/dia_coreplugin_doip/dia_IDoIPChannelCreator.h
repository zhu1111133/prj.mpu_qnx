/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DIA_I_DOIP_CHANNEL_CREATOR_H_INCLUDED
#define DIA_PLUGIN_DOIP_DIA_I_DOIP_CHANNEL_CREATOR_H_INCLUDED

// project headers
#include "doipcommon/DoIP_Types.h"
#include "doipserver/DoIP_Channel.h"
#include <dia_DoIPChannelCreationParams.h>

namespace dia {

namespace doip {

/*
 * Provider of comm-channels have to provide a ChannelCreator object.
 * When DoIP-stack indicates a new tester (connection),
 * dia_DoIP will search a DoIPChannelCreator that fits and ask it to create a channel.
 */
class IDoIPChannelCreator
{
public:
   IDoIPChannelCreator() = default;

   virtual ~IDoIPChannelCreator() = default;

   virtual bool fits( DoIP_ChannelType f_type, uint16_t f_testerSA, uint16_t f_targetSA )      = 0;
   virtual DoIP_Channel* createChannel( DoIPChannelCreationParams const& f_chnCreationParams ) = 0;
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DIA_I_DOIP_CHANNEL_CREATOR_H_INCLUDED
