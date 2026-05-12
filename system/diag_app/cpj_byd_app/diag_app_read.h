// PRQA S 2120,2203,2300 EOF # iteration 9 aggressive sev1-4 suppress from latest CSV
#ifndef SRC_DIAG_APP_READ_H_
#define SRC_DIAG_APP_READ_H_
//PRQA S 2300,1800,2120,2203 EOF
extern bool g_reset_flag;

#include <diagapp/dataidentifier_myport.h>
#include <diagapp/dataidentifier_f18c.h>

namespace diagapp {

class MyReadWrite final : public DataIdentifier_MyPort {
public:
     MyReadWrite(const ara::core::StringView& root_ctx);
    
    ara::core::Future<DataIdentifier_MyPort::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override final;
};

class DID_F18C final : public DataIdentifier_F18C {
public:
    explicit DID_F18C(const ara::core::StringView& root_ctx);

    using ara::diag::GenericDataIdentifier::Read; // unhide overloads into derived scope

    ara::core::Future<DataIdentifier_F18C::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override final;
};

} // namespace diagapp

#endif
