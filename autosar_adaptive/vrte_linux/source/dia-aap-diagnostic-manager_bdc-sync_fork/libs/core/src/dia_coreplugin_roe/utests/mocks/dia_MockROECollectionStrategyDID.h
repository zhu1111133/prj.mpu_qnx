/*!
 * \file       dia_MockROECollectionStrategyDID.h
 *
 * \brief      Mocks for ROECollectionStrategyDID and DefaultCollectionStrategyDID
 *
 * \details    Mocks for ROECollectionStrategyDID and DefaultCollectionStrategyDID
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_DefaultCollectionStrategyDID.h"

#include <vector>

#include "gmock/gmock.h"

#ifndef DIA_PLUGIN_MOCK_ROE_COLLECTION_STRATEGY_DID_H_INCLUDED
#define DIA_PLUGIN_MOCK_ROE_COLLECTION_STRATEGY_DID_H_INCLUDED

namespace dia {

namespace roe {

class MockROECollectionStrategyDID
   : public DefaultCollectionStrategyDID
{
public:
   MockROECollectionStrategyDID()
      : DefaultCollectionStrategyDID()
   {}

   MOCK_METHOD( tDiaResult, setup, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, tearDown, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, collectDIDsAsync, ( std::vector<uint16_t> && f_didsToQuery ), ( override ) );
};

} // namespace roe

} // namespace dia

#endif // DIA_PLUGIN_MOCK_ROE_COLLECTION_STRATEGY_DID_H_INCLUDED
