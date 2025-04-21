#ifndef TRIGGERINOUTWRAPPER_HPP_INCLUDED
#define TRIGGERINOUTWRAPPER_HPP_INCLUDED

#include <chrono>
#include <cstdint>
#include <memory>
#include <vector>

#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "ecucfg/iconfigmanager.hpp"
#include "ecucfg/specificprojectconfig.hpp"

#include "stringutils.hpp"

#include "FutureEventHelper.hpp"
#include "evt/message_fgm.hpp"
#include "utilitymacros.hpp"

namespace stm
{
namespace eh
{

using StateSetResultToErrorCodeMap = std::map<uint64_t, ara::sm::FunctionGroupStateErrorSet>;

// Mapping of Function Group Set Event names to enumeration values of error code.
static const StateSetResultToErrorCodeMap g_stateSetResultToErrorCodeMap
{
    {evt::EV_FGM_SET_FG_STATE_SUCCESS,   ara::sm::FunctionGroupStateErrorSet::kSuccess},
    {evt::EV_FGM_SET_FG_STATE_FAIL,      ara::sm::FunctionGroupStateErrorSet::kFailed},
    {evt::EV_FGM_SET_FG_STATE_INVALID,   ara::sm::FunctionGroupStateErrorSet::kInvalid}
};

template <class TSkeleton, typename TGet, typename TSet>
class CTriggerInOutWrapper
{
public:
    CTriggerInOutWrapper(
        msg_loop::EventId event_id,
        const ecucfg::CIConfigManager& ecucfg_mgr,
        const std::string&             interface_name,
        std::unique_ptr<TSkeleton>&&  f_SkelInstance)
    : _event_helper(event_id)
    , _trigger_in_out(std::move(f_SkelInstance))
    , _fg_data_info{}
    , _interface_name(interface_name)
    // According to TPS_Manifest [TPS_MANI_03195], every Function Group must have an "Off" Mode Declaration which
    // will be the initial state of a Function Group
    , _current_state("Off")
    {
        LOG_DEBUG;

        std::ignore = ecucfg_mgr;
        _event_helper.RegisterEventCallback(MsgId::kFgmFGStateSetResult,
            std::bind(&CTriggerInOutWrapper::handleFGStateSetResultMsg, this, std::placeholders::_1));

        // initializer list is not used as the compiler issues warning stating that explicit constructor
        // will be used for ara::core::String while converting from initializer list to ara::core::String
        auto res = _trigger_in_out->Notifier.Update(TGet());
        if (res.HasValue() == false) {
            const ara::core::ErrorCode error = res.Error();
            LOG_ERROR << "Update failed: " << error.Message() << " [" << error.SupportData() << "]";
        }

        res = _trigger_in_out->Trigger.Update(TSet{});
        if (res.HasValue() == false) {
            const ara::core::ErrorCode error = res.Error();
            LOG_ERROR << "Update failed: " << error.Message() << " [" << error.SupportData() << "]";
        }

        // Register the Get and Set Handlers
        res = _trigger_in_out->Notifier.RegisterGetHandler(
            std::bind(&CTriggerInOutWrapper::handleGet, this));
        if (res.HasValue() == false) {
            const ara::core::ErrorCode error = res.Error();
            LOG_ERROR << "RegisterGetHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
        }

        res = _trigger_in_out->Trigger.RegisterSetHandler(
            std::bind(&CTriggerInOutWrapper::handleSet, this, std::placeholders::_1));

        if (res.HasValue() == false) {
            const ara::core::ErrorCode error = res.Error();
            LOG_ERROR << "RegisterSetHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
        }

        _event_helper.Start();

        // Offer the Service interface
        res = _trigger_in_out->OfferService();
        if (res) {
            LOG_INFO << "Trigger In Out Wrapper " << _interface_name << " offer service successfully";
        } else {
            const ara::core::ErrorCode error = res.Error();
            LOG_ERROR << "Trigger In Out Wrapper " << _interface_name << " offer service failed: " << error.Message() << " [" << error.SupportData() << "]";
        }
    }

    /// @brief    Destructor
    ~CTriggerInOutWrapper() noexcept
    {
        try {
            //LOG_DEBUG;
            _trigger_in_out->StopOfferService();

            _event_helper.Stop();
        }
        catch (const std::exception& e) {
            //std::cerr << e.what() << '\n';
        }
        catch (...) {
            //std::cerr << "Unknown exception caught in destructor.'\n'";
        }

    }

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CTriggerInOutWrapper);

    void handleFGStateSetResultMsg(Message &msg)
    {
        auto& msgFGStateSetResult = static_cast<evt::FgmFGStateSetResult&>(msg);    /*PRQA S 3076*/

        const auto info = msgFGStateSetResult.getFgmResultInfo();
        const auto result = msgFGStateSetResult.getFgmResultType();
        if ((evt::EV_FGM_SET_FG_STATE_FAIL == result) ||
            (evt::EV_FGM_SET_FG_STATE_SUCCESS == result) ||
            (evt::EV_FGM_SET_FG_STATE_INVALID == result)) {
            notifyStateSetResult(result, info);
        } else {
            LOG_ERROR << "unsupport result";
        }
    }
    /// @brief      Notify result to all registered ara::com clients
    /// @details    This function extracts the state and error code from the FGM event. This detail is packed in the
    ///             StateResult structure of the service interface. A notification is then sent to all the registered
    ///             ara::com clients of this interface.
    /// @param[in]  result : set state result
    /// @param[in]  data :  data field of FGM event
    void notifyStateSetResult(uint64_t result, const std::string &data)
    {
        if (data.empty()) {
            LOG_DEBUG << "CTriggerInOutWrapper " << _interface_name
                        << " is skipped because data field of event is empty";
            return;
        }

        std::vector<std::string> fgNames;
        std::string state;
        if (!ParseFGRequestData(data, fgNames, state)) {
            LOG_ERROR << "CTriggerInOutWrapper " << _interface_name << " Could not parse data: " << quote(data);
            return;
        }

        if (fgNames.size() != 1U) {
            LOG_ERROR << "CTriggerInOutWrapper " << _interface_name << " Expected one FG. Received "
                << fgNames.size();
            return;
        }

        if (_interface_name != fgNames.front()) /*PRQA S 1208*/ {
            LOG_DEBUG << "CTriggerInOutWrapper " << _interface_name << " is skipped.";
            return;
        }

        const auto iter = g_stateSetResultToErrorCodeMap.find(result);
        if (iter != g_stateSetResultToErrorCodeMap.end()) {
            const auto error_code = iter->second;
            if (ara::sm::FunctionGroupStateErrorSet::kSuccess == error_code) {
                // State change was successful. Update local variable
                _current_state = state;
            }
            sendUpdateNotification(state, error_code);
        } else {
            LOG_DEBUG << "CTriggerInOutWrapper " << _interface_name << " cannot map event to error code";
        }
    }

    /// @brief      Send Notifier filed update over ara::com
    /// @details    This function sends the Update notification to ara::com clients. This function is called by
    ///             notifyStateSetResult() function or directly in case an invalid state change was requested. In that
    ///             request is not forwarded to FGM
    /// @param[in]  state     : Requested state
    /// @param[in]  error_code : Error code
    void sendUpdateNotification(const std::string &state, ara::sm::FunctionGroupStateErrorSet error_code) const
    {
        TGet notify_result;
        notify_result.FGError = error_code;
        notify_result.FGStateinResult = state;
        // send update
        const auto res = _trigger_in_out->Notifier.Update(notify_result);
        if (res.HasValue() == false) {
            const ara::core::ErrorCode error = res.Error();
            LOG_ERROR << "Update failed: " << error.Message() << " [" << error.SupportData() << "]";
        }
    }

    /// @brief  Get the current Function Group State
    /// @return Future object containing the Current Function Group State
    ara::core::Future<TGet> handleGet()
    {
        LOG_INFO << "CTriggerInOutWrapper Notifier Get called for interface " << _interface_name;
        const auto task = [this] (msg_loop::SeqId seq_id) -> void
        {
            auto holder = _event_helper.template Pop<TGet>(seq_id);
            auto* const promise = holder.GetPromise();
            if (promise == nullptr) {
                LOG_WARN << "handleGet promise nullptr, pls check";
                return;
            }
            TGet stateResult;
            // Return the current state
            stateResult.FGError = ara::sm::FunctionGroupStateErrorSet::kSuccess;
            stateResult.FGStateinResult = _current_state;
            promise->set_value(stateResult);
        };

        ara::core::Future<TGet> future;
        _event_helper.HandleFutureTask(task, future);
        return future;
    }

    // not suppported
    ara::core::Future<TSet> handleSet(const TSet &new_state) const
    {
        ara::core::Promise<TSet> promise;
        promise.set_value(new_state);
        return promise.get_future();
    }

    void configureFGDataInfo(const ecucfg::FunctionGroupInfo& fg_data_info)
    {
        _fg_data_info = fg_data_info;
    }

private:
    using DoPromiseType = ara::core::Variant<ara::core::Promise<TGet>>;
    msg_loop::SyncEventHelper<DoPromiseType> _event_helper;

    std::unique_ptr<TSkeleton> _trigger_in_out;

    ecucfg::FunctionGroupInfo _fg_data_info;

    std::string _interface_name;
    std::string _current_state;
};

}  // namespace eh
}  // namespace stm


#endif  // TRIGGERINOUTWRAPPER_HPP_INCLUDED
