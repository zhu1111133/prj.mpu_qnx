// PRQA S 2120,2203,2300 EOF # Bulk suppress from qacli-view-analysis.csv iteration 2 aggressive low-severity policy
#ifndef SRC_DIAG_APP_READ_H_
#define SRC_DIAG_APP_READ_H_
//PRQA S 2300,1800,2120,2203 EOF
extern bool g_reset_flag;

#include <diagapp/dataidentifier_myport.h>
#include <diagapp/dataidentifier_f18c.h>

namespace diagapp {

class MyReadWrite : public DataIdentifier_MyPort {
public:
     MyReadWrite(const ara::core::StringView& root_ctx);
    
    ara::core::Future<DataIdentifier_MyPort::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;
};

class DID_F18C : public DataIdentifier_F18C {
public:
    explicit DID_F18C(const ara::core::StringView& root_ctx);

    using ara::diag::GenericDataIdentifier::Read; // unhide overloads into derived scope

    ara::core::Future<DataIdentifier_F18C::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;
};

} // namespace diagapp

#endif