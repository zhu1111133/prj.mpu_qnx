#ifndef CUST_DIAG_H
#define CUST_DIAG_H

#include <vector>
#include "Dispatcher.h"
#include "diag/clear/dtc/svi_diagcleardtc_skeleton.h"

namespace Diag
{
namespace MDiag
{
using OutputDiagClearDtc = diag::clear::dtc::OutputDiagClearDtc;
class custDiag : public diag::clear::dtc::skeleton::Svi_DiagClearDtcSkeleton
{
private:

    static custDiag* mDiagServicePtr;

public:

    custDiag();
    ~custDiag(); /*PRQA S 2135 #RB_DEVIATION_PJ-W3_qac_2135*/
    custDiag(const custDiag&) = delete;
    custDiag& operator=(const custDiag&) = delete;

    static custDiag* createInstance();
    static custDiag* getInstance();
    void start();
    void stop();
    ara::core::Future<OutputDiagClearDtc> DiagClearDtc(void) override;
};

DEF_DISPACTHER_HANDLER(DiagCustMasterMcuHandlers)

DEF_DISPACTHER_HANDLER(DiagProgrammingSessionCheck)

DEF_DISPACTHER_HANDLER(DiagHardResetCheck)

}   // end of namespace MDiag
}   // end of namespace Diag

#endif
