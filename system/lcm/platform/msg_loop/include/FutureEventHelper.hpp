#ifndef MSG_LOOP_INCLUDE_FUTURE_EVENT_HELPER_HPP
#define MSG_LOOP_INCLUDE_FUTURE_EVENT_HELPER_HPP

#include "EventHelper.hpp"

#include "ara/core/future.h"
#include "ara/core/promise.h"
#include "ara/core/variant.h"

namespace stm
{
namespace msg_loop
{

template<typename T>
using Future = ara::core::Future<T>;

template<typename T>
using Promise = ara::core::Promise<T>;

template<typename... Args>
using Variant = ara::core::Variant<Args...>;

template<typename T>
struct is_variant : std::false_type {};

template<typename... Args>
struct is_variant<Variant<Args...>> : std::true_type {};

template<typename DoPromiseType, typename = std::enable_if_t<is_variant<DoPromiseType>::value>>
class SyncEventHelper : public EventHelper
{
public:
    explicit SyncEventHelper(EventId event_id)
    : EventHelper(event_id)
    {
        
    }

    ~SyncEventHelper() = default;

    // sync request
    template<typename DataT>
    void HandleFutureTask(
        std::function<void(SeqId)> &&task,
        Future<DataT> &future)
    {
        Promise<DataT> promise;
        future = promise.get_future();

        SeqId id = getSeqId();
        safeMapEmplace(id, std::move(promise));

        auto task_with_seqid = std::bind(task, id);     /*PRQA S 4126*/
        PostTask(std::move(task_with_seqid));
    }

    template<DstEventId dst_id, typename DataT>
    void HandleFutureEventTo(
        std::unique_ptr<MessageSyncRequestBase> &&msg_ptr,
        Future<DataT> &future)
    {
        Promise<DataT> promise;
        future = promise.get_future();

        SeqId id = setMsgId(*msg_ptr.get());
        safeMapEmplace(id, std::move(promise));
        _sendEventTo<dst_id>(std::move(msg_ptr));
    }

    template<typename DataT>
    class Holder
    {
    public:
        Holder(Holder &&other)
        : _variant{std::move(other._variant)}
        {

        }

        Promise<DataT>* GetPromise()
        {
            return _variant.template get<Promise<DataT>>();
        }

        ~Holder() = default;

        Holder(const Holder&) = delete;
        Holder& operator = (const Holder&) =delete;
    private:
        explicit Holder(DoPromiseType &&variant)
        : _variant{std::forward<DoPromiseType>(variant)}
        {

        }
    private:
        DoPromiseType _variant;
        friend class SyncEventHelper<DoPromiseType>;    /*PRQA S 2107*/
    };

    template<typename DataT>
    Holder<DataT> Pop(const SeqId seq_id)
    {
        const std::lock_guard<std::mutex> lock(_mutex);
        Holder<DataT> holder{std::move(_promises[seq_id])};

        const auto erase_result = _promises.erase(seq_id);
        std::ignore =  erase_result;

        return holder;
    }

private:
    void safeMapEmplace(SeqId seq_id, DoPromiseType&& variant)
    {
        const std::lock_guard<std::mutex> lock(_mutex);
        const auto emplace_result = _promises.emplace(seq_id, std::forward<DoPromiseType>(variant));  /*PRQA S 4126*/
        std::ignore = emplace_result;
    }

private:
    std::mutex _mutex{};
    std::map<SeqId, DoPromiseType> _promises{};

};

}  // namespace msg_loop
}  // namespace stm

#endif  // MSG_LOOP_INCLUDE_FUTURE_EVENT_HELPER_HPP
