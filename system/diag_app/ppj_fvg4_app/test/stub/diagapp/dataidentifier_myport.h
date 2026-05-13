#include <string>
#include <initializer_list>
#include <tuple>
#include "ara/core/future.h"
#include "ara/core/promise.h"
#include "ara/core/instance_specifier.h"
#include "ara/diag/meta_info.h"
#include "ara/diag/cancellation_handler.h"
#include "ara/diag/reentrancy.h"


class DataIdentifier_MyPort
{
public:
    struct Output {
        int value;
    };
    
    
    DataIdentifier_MyPort(ara::core::InstanceSpecifier instance, std::initializer_list<ara::diag::ReentrancyType> reentrancy) {}

    virtual ~DataIdentifier_MyPort() = default;

    bool Offer() const
    {
        return true;
    }

    virtual ara::core::Future<DataIdentifier_MyPort::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) = 0;
};

