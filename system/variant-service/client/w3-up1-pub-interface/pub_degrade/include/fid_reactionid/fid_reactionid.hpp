#ifndef FAULTFIDREACTIONID_TYPE_HPP
#define FAULTFIDREACTIONID_TYPE_HPP

#include  "faultIdReactionId_types.hpp"
#include "vfc/container/vfc_fixedvector.hpp"

#define FAULTID_REACTIONID_MAXSIZE  (static_cast<uint16_t>(EFaultIdReactionId::EFIDREACTIONID_MAX_COUNT))

namespace Degrade
{
    /* This structure contains all fault id & reaction id sent out from MCU's module Evm */
    struct FidReactionIdList
    {
        vfc::TFixedVector<EFidReactionIdStatus, FAULTID_REACTIONID_MAXSIZE> m_FidReactionIdList;
    };
}

#endif
