/*!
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
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include <dia_EventRespTx.h>
#include <dia_MessageBufferUDS.h>

// 3rd library headers
#include <gtest/gtest.h>

// C++ standard library headers
// -

namespace dia {

namespace engine {

class UTEventRespTx
   : public ::testing::Test
{
public:
   UTEventRespTx()
   {
   }

protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }

protected:
};

//-----------------------------------------------------------------------------

TEST_F( UTEventRespTx, base )
{
   std::vector<uint8_t> byteBuffer;
   MessageBufferUDS*    messageBuffer_p { new MessageBufferUDS( byteBuffer, nullptr ) };

   ASSERT_NE( nullptr, messageBuffer_p );
   EventRespTx testObject( messageBuffer_p );

   EXPECT_EQ( messageBuffer_p, testObject.getMsgBuffer() );
   delete messageBuffer_p;
   messageBuffer_p = nullptr;
}

} // namespace engine

} // namespace dia
