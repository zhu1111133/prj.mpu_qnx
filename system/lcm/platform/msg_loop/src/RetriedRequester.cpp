#include <chrono>
#include <utility>
#include "RetriedRequester.hpp"

namespace stm
{

RetriedRequester::RetriedRequester(
    msg_loop::EventHelper &event_helper,
    uint32_t max_retries,
    std::chrono::milliseconds duration)
: _event_helper{event_helper}
, _max_retries{max_retries}
{
    _requst_timer = std::make_unique<RepeatedTimer>(duration.count(), *this, &RetriedRequester::timeoutRetry);
}

RetriedRequester::RetriedRequester(
    msg_loop::EventHelper &event_helper,
    uint32_t max_retries,
    std::chrono::milliseconds duration,
    std::function<void()> &&failed_cb)
: _event_helper{event_helper}
, _max_retries{max_retries}
, _failed_cb{std::move(failed_cb)}
{
    _requst_timer = std::make_unique<RepeatedTimer>(duration.count(), *this, &RetriedRequester::timeoutRetry);
    _event_helper.AttachTimer(*_requst_timer);
}

RetriedRequester::~RetriedRequester()
{
    constexpr uint32_t unused = 0;
    if (unused >= 0)
    {
    }
}

void RetriedRequester::Init() const
{
    constexpr uint32_t unused = 0;
    if (unused >= 0)
    {
    }
}

void RetriedRequester::DeInit() const
{
    _event_helper.DeattachTimer(*_requst_timer);
}

void RetriedRequester::RequestState(std::function<void()> &&request)
{
    _event_helper.PostTask([this, request] () -> void
    {
        if (_status == Status::PROCESSING) {
            return;
        }
        _status = Status::PROCESSING;
        _attempts = 0;
        _request = request;
        _request();

        std::ignore = _requst_timer->Enable();
    });
}

void RetriedRequester::Done()
{
    _event_helper.PostTask([this] () -> void
    {
        if (_status == Status::DONE) {
            return;
        }
        _status = Status::DONE;

        std::ignore = _requst_timer->Disable();
    });
}

void RetriedRequester::timeoutRetry()
{
    ++_attempts;
    if (_attempts >= _max_retries) {
        std::ignore = _requst_timer->Disable();
        if (_failed_cb) {
            _failed_cb();
        }
    } else {
        _request();
    }
}

}  // namespace stm
