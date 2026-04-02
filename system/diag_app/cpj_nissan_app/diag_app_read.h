#ifndef SRC_DIAG_APP_READ_H_
#define SRC_DIAG_APP_READ_H_

#include <diagapp/dataidentifier_myport.h>
#include <diagapp/dataidentifier_f012.h>
#include <diagapp/dataidentifier_f194.h>
#include <diagapp/dataidentifier_f195.h>


namespace diagapp {

class MyReadWrite : public DataIdentifier_MyPort {
public:
    explicit MyReadWrite(const ara::core::StringView& root_ctx);
    
    using ara::diag::GenericDataIdentifier::Read; // unhide overloads into derived scope

    ara::core::Future<DataIdentifier_MyPort::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;
};

class DID_F012 : public DataIdentifier_F012 {
public:
    explicit DID_F012(const ara::core::StringView& root_ctx);

    using ara::diag::GenericDataIdentifier::Read; // unhide overloads into derived scope

    ara::core::Future<DataIdentifier_F012::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;
};

class DID_F194 : public DataIdentifier_F194 {
public:
    explicit DID_F194(const ara::core::StringView& root_ctx);

    using ara::diag::GenericDataIdentifier::Read; // unhide overloads into derived scope

    ara::core::Future<DataIdentifier_F194::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;
};

class DID_F195 : public DataIdentifier_F195 {
public:
    explicit DID_F195(const ara::core::StringView& root_ctx);

    using ara::diag::GenericDataIdentifier::Read; // unhide overloads into derived scope

    ara::core::Future<DataIdentifier_F195::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;
};
} // namespace diagapp

#endif