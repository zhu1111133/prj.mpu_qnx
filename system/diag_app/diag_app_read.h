#ifndef SRC_DIAG_APP_READ_H_
#define SRC_DIAG_APP_READ_H_

#include <diagapp/dataidentifier_myport.h>
#include <diagapp/dataidentifier_etasport.h>

namespace diagapp {

class MyReadWrite_DID_F120 : public DataIdentifier_MyPort {
public:
     MyReadWrite_DID_F120(const ara::core::StringView& root_ctx);
    
    ara::core::Future<DataIdentifier_MyPort::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;
};

class MyReadWrite_DID_F122 : public DataIdentifier_ETASPort {
public:
     MyReadWrite_DID_F122(const ara::core::StringView& root_ctx);
    
    ara::core::Future<DataIdentifier_ETASPort::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;
};

} // namespace diagapp

#endif