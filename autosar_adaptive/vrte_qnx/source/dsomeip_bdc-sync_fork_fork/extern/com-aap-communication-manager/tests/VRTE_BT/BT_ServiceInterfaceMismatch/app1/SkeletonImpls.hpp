#include "ara/com/types.h"
#include "com/testing/bt/ipc/interface_1_skeleton.h"
#include "com/testing/bt/ipc/interface_4_skeleton.h"
#include "utils_new.h"

class TestInterface1SkeletonImpl : public com::testing::bt::ipc::skeleton::Interface_1Skeleton
{
    using BaseClass = com::testing::bt::ipc::skeleton::Interface_1Skeleton;

public:
    TestInterface1SkeletonImpl(const ara::com::InstanceIdentifier& f_instance, ara::com::MethodCallProcessingMode mode)
        : BaseClass(f_instance, mode)
    {
        auto testFieldSetter = [&](const TestFieldData_1& dataToBeSet) {
            ara::core::Promise<TestFieldData_1> promise;
            for (uint32_t i = 0, end = static_cast<uint32_t>(fieldData.values.size()); i < end; i++)
            {
                fieldData.values[i] = dataToBeSet.values[i];
            }
            promise.set_value(fieldData);

            fieldSetterParameter.called = true;
            fieldSetterParameter.data = dataToBeSet;

            return promise.get_future();
        };

        auto testFieldGetter = [&]() {
            ara::core::Promise<TestFieldData_1> promise;
            promise.set_value(fieldData);

            return promise.get_future();
        };

        testField.RegisterSetHandler(testFieldSetter);
        testField.RegisterGetHandler(testFieldGetter);
        testField.Update(fieldData);
    }

    ara::core::Future<com::testing::bt::ipc::OutputtestMethod> testMethod(const DataMessage_1 inData) override
    {
        com::testing::bt::ipc::OutputtestMethod outData;
        outData.outData = inData.data[0] + inData.data[1] + inData.data[2] + inData.data[3];

        ara::core::Promise<com::testing::bt::ipc::OutputtestMethod> promise;
        promise.set_value(outData);

        return promise.get_future();
    }

    void testMethodFireAndForget(const DataMessage_1 inData) override
    {
        std::cout << "Fire and forget method called with " << inData.data[0] << " " << inData.data[1] << " "
                  << inData.data[2] << " " << inData.data[3] << std::endl;
        ffMethodParameter.called = true;
        ffMethodParameter.data = inData;
    }

    TestFieldData_1 fieldData;
    struct
    {
        bool called{false};
        DataMessage_1 data;
    } ffMethodParameter;

    struct
    {
        bool called{false};
        TestFieldData_1 data;
    } fieldSetterParameter;
};

class TestInterface4SkeletonImpl : public com::testing::bt::ipc::skeleton::Interface_4Skeleton
{
    using BaseClass = com::testing::bt::ipc::skeleton::Interface_4Skeleton;

public:
    TestInterface4SkeletonImpl(const ara::com::InstanceIdentifier& f_instance, ara::com::MethodCallProcessingMode mode)
        : BaseClass(f_instance, mode)
    {
    }

    // ara::core::Future<com::testing::bt::ipc::OutputtestMethod_4> testMethod_4(const uint64_t inData) override
    // {
    //     com::testing::bt::ipc::OutputtestMethod_4 outData;
    //     outData.outData = inData + 1;

    //     ara::core::Promise<com::testing::bt::ipc::OutputtestMethod_4> promise;
    //     promise.set_value(outData);

    //     return promise.get_future();
    // }
};
