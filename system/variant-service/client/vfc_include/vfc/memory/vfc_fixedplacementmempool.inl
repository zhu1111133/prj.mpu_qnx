//=============================================================================
/// @copyright Copyright (c) 2007-2020  Robert Bosch GmbH. All rights reserved.
/// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
/// distribution is an offensive act against international law and may be
/// prosecuted under federal law. Its content is company confidential.
/// @author zvh2hi (CR/AEM)
//=============================================================================

#ifndef RB_VFC_FIXEDPLACEMENTMEMPOOL_INL_INCLUDED
#define RB_VFC_FIXEDPLACEMENTMEMPOOL_INL_INCLUDED

#include "vfc/core/vfc_assert.hpp"

template <vfc::int32_t ChunkSizeValue, vfc::int32_t ChunkCountValue>
inline
vfc::TFixedPlacementMempool<ChunkSizeValue, ChunkCountValue>::~TFixedPlacementMempool(void) VFC_NOEXCEPT
{
    VFC_ENSURE2( 0 == baseClass_t::getUsedChunks(), "possible memory leakage in TFixedMempool2<>~TFixedMempool2()" );
}




#endif //RB_VFC_FIXEDPLACEMENTMEMPOOL_INL_INCLUDED
