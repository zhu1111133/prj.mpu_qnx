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
 * \copyright  (c) 2015-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_MOCKNRCGENERATOR_H_
#define DIA_MOCKNRCGENERATOR_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_NRCGenerator.h>
#include <map>

namespace dia {

namespace engine {

extern uint32_t cnt_MockNRCGenerator_destructor;

class dia_MockNRCGenerator
   : public NRCGenerator
{
public:
   /* singleton implementation */
   static dia_MockNRCGenerator* getInstance( tDiaResult errCode );
   static void deleteInstance( tDiaResult errCode );

public:
   dia_MockNRCGenerator( tDiaResult nrc )
      : NRCGenerator( static_cast<uint8_t>( nrc ) )
   {
      DIA_TR_INF( "dia_MockNRCGenerator::dia_MockNRCGenerator nrc=0x%02X this=0x%08X", nrc, this );
   }

   ~dia_MockNRCGenerator() override
   {
      cnt_MockNRCGenerator_destructor++;
      DIA_TR_INF( "dia_MockNRCGenerator::~dia_MockNRCGenerator nrc=0x%02X this=0x%08X", mNRC, this );
   }

   MOCK_METHOD1( vProcessRequest, void (const std::vector<tArgsType>& vecArgs) );

public:
   static bool preventSingletonCreation;
   static bool useMockObject;

protected:
   //! repository of NCRGenerator instances
   static std::map<uint8_t, dia_MockNRCGenerator*> mMockGeneratorRep;
};

extern ServiceHandler* UTgetInstanceOfNRCGenerator( tDiaResult errCode );
extern void UTreleaseInstanceOfNRCGenerator( tDiaResult errCode );

} // namespace engine

} // namespace dia
#endif /* DIA_MOCKNRCGENERATOR_H_ */
