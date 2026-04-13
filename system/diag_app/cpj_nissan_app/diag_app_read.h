#ifndef SRC_DIAG_APP_READ_H_
#define SRC_DIAG_APP_READ_H_

#include <diagapp/dataidentifier_2700.h>
#include <diagapp/dataidentifier_f011.h>
#include <diagapp/dataidentifier_f012.h>
#include <diagapp/dataidentifier_f062.h>
#include <diagapp/dataidentifier_f18c.h>
#include <diagapp/dataidentifier_f194.h>
#include <diagapp/dataidentifier_f195.h>


namespace diagapp {

class DID_F011 : public DataIdentifier_F011 {
public:
    explicit DID_F011(const ara::core::StringView& root_ctx);

    using ara::diag::GenericDataIdentifier::Read; // unhide overloads into derived scope

    ara::core::Future<DataIdentifier_F011::Output> Read(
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

class DID_2700 : public DataIdentifier_2700 {
public:
    explicit DID_2700(const ara::core::StringView& root_ctx);

    // unhide overloads into derived scope
    using ara::diag::GenericDataIdentifier::Read;
    using ara::diag::GenericDataIdentifier::Write; 

    ara::core::Future<DataIdentifier_2700::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;

    // PRQA S 2120 4 # Write override hides base overloads; using directive above unhides them
    ara::core::Future<void> Write(
        DFL_2700_DataType value,
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;
};

class DID_F062 : public DataIdentifier_F062 {
public:
    explicit DID_F062(const ara::core::StringView& root_ctx);

    // unhide overloads into derived scope
    using ara::diag::GenericDataIdentifier::Read;
    using ara::diag::GenericDataIdentifier::Write; 
    
    ara::core::Future<DataIdentifier_F062::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;

    // PRQA S 2120 4 # Write override hides base overloads; using directive above unhides them
    ara::core::Future<void> Write(
        std::uint8_t value,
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
