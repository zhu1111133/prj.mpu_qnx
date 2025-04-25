#include "gtest/gtest.h"
#include "gtest_context.hpp"

#include "EventHelper.hpp"

#include "RetriedRequester.hpp"

#include "global_config.hpp"



namespace stm
{
namespace testing
{

auto dummy_cb = []{};
class RetriedRequesterTest : public ::testing::Test
{
public:
    RetriedRequesterTest()
    : _event_helper{EventId::EventAnonymous}
    , _retried_requester{_event_helper, 2, std::chrono::milliseconds(500)}
    , _retried_requester_failed_cb{_event_helper, 2, std::chrono::milliseconds(500), dummy_cb}
    {
    }

    ~RetriedRequesterTest() noexcept override
    {

    }

    virtual void SetUp() override
    {
        _event_helper.Start();
    }

    virtual void TearDown() override
    {
        _event_helper.Stop();
    }

protected:
    msg_loop::EventHelper _event_helper;
    RetriedRequester _retried_requester;
    RetriedRequester _retried_requester_failed_cb;
};

TEST_F(RetriedRequesterTest, TimeoutRetryGeneric)
{
    _retried_requester.RequestState(dummy_cb);
    _retried_requester.Done();

    _event_helper.PostTask([this]() -> void
    {
        _retried_requester.timeoutRetry();
    });

}

TEST_F(RetriedRequesterTest, TimeoutRetryExhausted)
{
    _retried_requester.RequestState(dummy_cb);
    _retried_requester.Done();

    _event_helper.PostTask([this]() -> void
    {
        _retried_requester.timeoutRetry();
        _retried_requester.timeoutRetry();
    });
}

TEST_F(RetriedRequesterTest, TimeoutRetryExhaustedWithCb)
{
    _retried_requester_failed_cb.RequestState(dummy_cb);
    _retried_requester_failed_cb.Done();

    _event_helper.PostTask([this]() -> void
    {
        _retried_requester_failed_cb.timeoutRetry();
        _retried_requester_failed_cb.timeoutRetry();
    });
}

TEST_F(RetriedRequesterTest, Init)
{
    _retried_requester.Init();
    _retried_requester.DeInit();
}

TEST_F(RetriedRequesterTest, Status)
{
    _retried_requester._status = Status::PROCESSING;
    _retried_requester.RequestState(dummy_cb);

    _retried_requester._status = Status::DONE;
    _retried_requester.Done();
}

TEST_F(RetriedRequesterTest, IsDone)
{
    EXPECT_FALSE(_retried_requester.IsDone());
}

}
}
