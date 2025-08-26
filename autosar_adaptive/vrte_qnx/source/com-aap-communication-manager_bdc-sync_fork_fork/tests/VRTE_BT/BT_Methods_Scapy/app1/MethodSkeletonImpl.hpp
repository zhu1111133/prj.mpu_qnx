#ifndef BT_METHOD_SKELETON_IMPL_HPP
#define BT_METHOD_SKELETON_IMPL_HPP

#include "com/testing/bt/methods/imethods_skeleton.h"

#include <tuple>
#include <vector>

using namespace com::testing::bt::methods;
using namespace com::testing::bt::methods::skeleton;
using namespace ara::com::e2e;

class MethodSkeleton : public IMethodsSkeleton
{
public:
    using IMethodsSkeleton::IMethodsSkeleton;

    ara::core::Future<OutputMethodE2E> MethodE2E(const string StringInput) override
    {
        ara::core::Promise<OutputMethodE2E> promise;
        OutputMethodE2E retValue;
        retValue.StringSize = static_cast<uint32_t>(StringInput.size());
        promise.set_value(retValue);

        listOfMethodData.push_back(StringInput);
        sem.post();
        return promise.get_future();
    }

    ara::core::Future<void> MethodE2EVoidRet() override
    {
        ara::core::Promise<void> promise;
        promise.set_value();
        sem.post();
        return promise.get_future();
    }

    void MethodFFE2E(const string StringInput) override
    {
        listOfMethodFFData.push_back(StringInput);
        sem.post();
    }

    ara::core::Future<OutputMethodMultiArgs> MethodMultiArgs(const string StringInput,
                                                             const uint8_t Counter1,
                                                             const uint32_t Counter2) override
    {
        listOfMultiArgsData.push_back(std::make_tuple(StringInput, Counter1, Counter2));
        sem.post();

        ara::core::Promise<OutputMethodMultiArgs> promise;
        promise.set_value(OutputMethodMultiArgs{3, 1});
        return promise.get_future();
    }

    void MethodFFMultiArgs(const string StringInput, const uint8_t Counter1, const uint32_t Counter2)
    {
        listOfMultiArgsFFData.push_back(std::make_tuple(StringInput, Counter1, Counter2));
        sem.post();
    }

    void E2EErrorHandler(E2EErrorCode errorCode, DataID dataID, MessageCounter messageCounter) override
    {
        if (errorCode == E2EErrc::kNoNewData && dataID == 0 && messageCounter == 0)
        {
            e2eNoNewDataCalled = true;
        }
        else
        {
            listOfE2EError[dataID].push_back(std::make_tuple(errorCode, messageCounter));
            sem.post();
        }
    }

    void MethodFFE2EVoidInput(void) override
    {
        MethodFFE2EVoidInputCalls++;
        sem.post();
    }

    std::map<DataID, std::vector<std::tuple<E2EErrorCode, MessageCounter>>> listOfE2EError;
    std::vector<string> listOfMethodData;
    std::vector<string> listOfMethodFFData;
    std::vector<std::tuple<string, uint8_t, uint32_t>> listOfMultiArgsData;
    std::vector<std::tuple<string, uint8_t, uint32_t>> listOfMultiArgsFFData;
    pipc::utils::Semaphore sem{0, false};
    bool e2eNoNewDataCalled{false};
    uint8_t MethodFFE2EVoidInputCalls{0};
};

#endif
