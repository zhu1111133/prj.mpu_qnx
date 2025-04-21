#ifndef INCLUDE_RETRIED_REQUESTER_HPP
#define INCLUDE_RETRIED_REQUESTER_HPP

#include <chrono>
#include <memory>
#include <string>
#include "EventHelper.hpp"
#include "utilitymacros.hpp"

namespace stm
{
enum class Status : uint8_t
{
    INIT,
    PROCESSING,
    DONE
};
/// @brief used to send request which may be lost in the way and can trigger the retry- mechanism
class RetriedRequester
{
public:
    RetriedRequester(
        msg_loop::EventHelper &event_helper,
        uint32_t max_retries,
        std::chrono::milliseconds duration);

    // has failed callback version
    RetriedRequester(
        msg_loop::EventHelper &event_helper,
        uint32_t max_retries,
        std::chrono::milliseconds duration,
        std::function<void()> &&failed_cb);

    ~RetriedRequester() noexcept;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(RetriedRequester);

    /// @brief technically, timer allowed to attach after event_helper start() called
    void Init() const;
    void DeInit() const;

    void RequestState(std::function<void()> &&request);

    void Done();

    bool IsDone() const
    {
        return _status == Status::DONE;
    }
    bool IsProcessing() const
    {
        return _status == Status::PROCESSING;
    }
private:
    void timeoutRetry();
private:
    Status _status{Status::INIT};
    using RepeatedTimer = msg_loop::RepeatedTimer<RetriedRequester>;
    RepeatedTimer::Ptr _requst_timer{nullptr};
    msg_loop::EventHelper &_event_helper;
    const uint32_t _max_retries;
    uint32_t _attempts{0};
    std::function<void()> _request{};
    std::function<void()> _failed_cb{};
};

}  // namespace stm


#endif // INCLUDE_RETRIED_REQUESTER_HPP
