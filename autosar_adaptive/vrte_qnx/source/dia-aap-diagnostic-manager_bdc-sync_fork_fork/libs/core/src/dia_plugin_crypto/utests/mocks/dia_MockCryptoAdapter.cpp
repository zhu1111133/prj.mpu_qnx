/*!
 * \file
 *
 * \brief      Crypto Adapter
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_crypto_MOCK
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include "dia_MockCryptoAdapter.h"

// 3rd library headers
#include "gmock/gmock.h"

// C++ standard library headers

namespace dia {

namespace crypto {

// ------------------------------------------------------------------------------------------------

MockCryptoAdapter::MockCryptoAdapter( std::string const f_adapterName )
   : ICryptoAdapter( f_adapterName )
{
   DIA_TR_INF( "MOCK" );
}

// ------------------------------------------------------------------------------------------------

MockCryptoAdapter::~MockCryptoAdapter()
{
}

// ------------------------------------------------------------------------------------------------

} // namespace crypto

} // namespace dia
