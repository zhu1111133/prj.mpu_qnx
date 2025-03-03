/*!
 * \file
 *
 * \brief      ECU Reset Strategy Immediate
 *
 * \details    ECU Reset Strategy Immediate
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_ECURESETSTRATEGY_IMMEDIATE__
#define __INCLUDED_DIA_ECURESETSTRATEGY_IMMEDIATE__
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <dia_EcuReset.h>
#include <dia_EcuResetImmediateFSM.h>
#include <dia_EcuResetStrategy.h>
namespace dia {

namespace ecureset {
class EcuResetStrategyImmediate : public EcuResetStrategy {
public:
EcuResetStrategyImmediate(const std::string& f_name, ResetType f_resetType){
    const std::string name = f_name;
    uint8_t reset_type = f_resetType;
    EcuResetStrategy(name, reset_type);
}
virtual ~EcuResetStrategyImmediate ( )
{
}
//-----------------------------------------------------------------------------

/*tDiaResult acceptEvent ( dia_EcuResetImmediateFSM::FsmEvent event, void* pArg, tDiaResult initialErrorCode )
{
   return DIA_SUCCESS;
}*/
MOCK_METHOD3(acceptEvent, tDiaResult (dia_EcuResetImmediateFSM::FsmEvent event, void* pArg, tDiaResult initialErrorCode ));
protected:

virtual void vFsmPreProcessReset(void*) = 0;
virtual void vFsmProcessReset(void*) = 0;
virtual void vFsmCancelProcessing(void*) = 0;

};
} // namespace ecureset

} // namespace dia
#endif /* __INCLUDED_DIA_ECURESETSTRATEGY_IMMEDIATE__ */
