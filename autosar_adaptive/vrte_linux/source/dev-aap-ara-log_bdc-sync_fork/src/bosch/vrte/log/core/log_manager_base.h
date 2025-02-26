//==============================================================================
//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef BOSCH_VRTE_LOG_CORE_LOG_MANAGER_BASE_H_
#define BOSCH_VRTE_LOG_CORE_LOG_MANAGER_BASE_H_

#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <unordered_map>

#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "ara/core/vector.h"
#include "ara/log/common.h"
#include "core/i_log_consumer.h"
#include "core/i_log_receiver.h"
#include "core/internal_log.h"
#include "core/log_config_default.h"
#include "core/matcher_operators.h"
#include "core/stream_sink.h"
#include "dlt/dlt_utils.h"
#include "i_log_channel.h"
#include "i_log_factory.h"
#include "i_log_manager.h"
#include "ipc/remote_sink.h"

using ara::core::StringView;
using ara::log::LogLevel;


namespace bosch {
namespace vrte {
namespace log {

static LogConfigDefault default_config;

/**
 * @brief LogManagerBase class
 *
 * Template class holding the main logic of the logging framework.
 * It handles the de-/registration of the application against the DLT back-end
 * and is responsible for the logger contexts object life time.
 * It also manages initialization and configuration through
 * ara::core::Initialize() with the initialize function.
 * LogLevel changes can be received and forwarded through it's loglevel change
 * funtionality.
 *
 * @version LOGMANAGERBASE_MAJOR 1
 * @version LOGMANAGERBASE_MINOR 0
 */

template <typename LogConfig>
class LogManagerBase final : public ILogManager {
   public:
    /**
     * @brief Dtor
     *
     * Will unregister remaining log contexts and the application before
     * shutting down.
     */
    ~LogManagerBase() override {
        if (is_deinitializing_ == false) {
            Deinitialize();
        }

        std::lock_guard<std::mutex> guard(logContextsMutex_);
        contexts_.clear();
    };

    /**
     * @brief Logging framework configuration
     *
     * This function is called from the ara::core::Initialize() hook and will
     * update the default variables to the values configured through the config
     * adaptor.
     */
    void Initialize() {
        if (isInitialized_) {
            return;
        }
        (void)buffer_->Resize(GetLibQueueSize());

        auto apid = GetApplicationId();
        auto adesc = GetApplicationDescription();

        consoleSink_->SetApid(apid, adesc);
        remoteSink_->SetApid(apid, adesc);

        for (auto& ctx : contexts_) {
            auto log_channel = ctx.second.get();
            SetupSink(log_channel);
        }
        isInitialized_ = true;

        for (auto& consumer : log_consumers_) {
            consumer->SetLogBuffer(buffer_);
            consumer->SetLogSink(remoteSink_);
            consumer->Start(this);
        }

        for (auto& receiver : log_receivers_) {
            receiver->Setup();
        }
    };

    /**
     * @brief Second stage of Initialize
     *
     * This is can be executed in a different execution environment, usually in
     * the consumer thread.
     * Can be used for calls that should not block initialize.
     **/
    void SecondInit() override {
        if (IsDLTDUsed()) {
            (void)remoteSink_->RegisterApp(getpid(), GetApplicationDescription());
        }

        for (auto& receiver : log_receivers_) {
            receiver->Start();
        }
    };

    /**
     * @brief Logging framework shutdown start
     *
     * This function is called from the ara::core::Deinitialize() hook and will
     * disable the creation of new log messages and start the framework
     * deinitialization.
     */
    void Deinitialize() {
        if (is_deinitializing_) {
            return;
        }
        is_deinitializing_ = true;

        for (auto& consumer : log_consumers_) {
            consumer->DrainLogBufferAndStop();
        }

        for (auto& receiver : log_receivers_) {
            receiver->Stop();
        }
    };

    /**
     * @brief Second stage of Deinitialize
     *
     * This is can be executed in a different execution environment, usually in
     * the consumer thread.
     * Can be used for calls that should not block deinitialize.
     **/
    void SecondDeinit() override {
        std::lock_guard<std::mutex> guard(logContextsMutex_);
        for (auto& ctx : contexts_) {
            auto lc = ctx.second.get();
            if (lc != nullptr && lc->IsRegistered()) {
                lc->SetRegistered(false);
                remoteSink_->UnregisterContext(lc->GetId(), getpid());
            }
        }
    };

    /**
     * @brief Add LogMessage Consumer
     *
     * The consumer will drain the buffer and process log messages.
     * It might be implemented as a separate thread.
     * Used to Inject the Consumer.
     **/
    void AddLogConsumer(std::unique_ptr<ILogConsumer> consumer) {
        if (log_consumers_.size() >= 1U) {
            ERROR_LOG("tried to add a second consumer, this should not happen.");
            return;
        }
        log_consumers_.push_back(std::move(consumer));
    };

    /**
     * @brief Add Control Message Receiver
     *
     * Add receiver thread to the logging framework.
     **/
    void AddLogReceiver(std::unique_ptr<core::ILogReceiver> receiver) {
        if (log_receivers_.size() >= 1U) {
            ERROR_LOG("tried to add a second receiver, this should not happen.");
            return;
        }
        log_receivers_.push_back(std::move(receiver));
    };

    /**
     * @brief Creates a logger, representing a DLT context.
     *
     * Does internally track all created contexts and cares for their
     * deregistration. It also checks weather requested ID isn't created yet,
     * and if so it returns the already available logger as reference.
     *
     * Implementation is multi-thread safe via serialization.
     *
     * Is able to set the logger factory, in case the default one isn't
     * suitable. Can be used to inject a mock of the factory.
     * The ownership of the pointer is transferred to the LogManagerBase;
     *
     * @param[in] factory                Factory to create LogStream and Logger objects
     * @param[in] id                     The _up to four-character_ ID
     * @param[in] description            Context description
     * @param[in] console_log_level      The context's default log reporting level for console mode
     * @param[in] remote_log_level       The context's default log reporting level for remote mode
     * @param[in] file_log_level         The context's default log reporting level for file mode
     * @return                   Reference to the logger object
     */
    ILogChannel* CreateLogContext(std::shared_ptr<ILogFactory> factory, ara::core::StringView ctxId,
                                  ara::core::StringView description, ara::log::LogLevel console_log_level,
                                  ara::log::LogLevel remote_log_level, ara::log::LogLevel file_log_level) {
        ara::core::String id{dltId(ctxId)};

        std::lock_guard<std::mutex> guard(logContextsMutex_);

        auto ctx_iter = contexts_.find(id);
        if (ctx_iter != contexts_.end()) {
            return ctx_iter->second.get();
        }

        if (!isInitialized_) {
            std::stringstream ss;
            ss << "ara::log::CreateLogger(" << id
               << ") used before ara::core::Initialize(), logging configuration could be wrong.";
            WARN_LOG(ss.str());
        }

        auto ctx_description = GetChannelDescription(id);
        if (ctx_description == kLogDefaultChannelContextDescription) {
            ctx_description = ara::core::String(description);
        }

        if (config_->GetDisableLogging().ValueOr(false)) {
            console_log_level = LogLevel::kOff;
            remote_log_level = LogLevel::kOff;
            file_log_level = LogLevel::kOff;
        }

        try {
            (void)contexts_.emplace(id, factory->CreateLogChannel(
                                      id, ctx_description,
                                      ara::log::LogChannelLevel{console_log_level, remote_log_level, file_log_level}));
        } catch (const std::system_error& e) {
            std::stringstream ss;
            ss << "Caught system_error exception: " << e.what() << ", " << e.code().value();
            ERROR_LOG(ss.str());
        } catch (const std::bad_alloc& e) {
            std::stringstream ss;
            ss << "Caught bad_alloc exception: " << e.what();
            ERROR_LOG(ss.str());
        } catch (const std::exception& e) {
            std::stringstream ss;
            ss << "Caught unexpected exception." << e.what();
            ERROR_LOG(ss.str());
        } catch (...) {
            ERROR_LOG("Caught unexpected error.");
        }

        auto ct = contexts_.find(id);
        if (ct == contexts_.end()) {
            return nullptr;
        }

        auto lgr = ct->second.get();
        if (lgr != nullptr && isInitialized_) {
            SetupSink(lgr);
        }

        return lgr;
    };

    ILogChannel* CreateLogContext(std::shared_ptr<ILogFactory> factory, ara::core::StringView id,
                                  ara::core::StringView description) {
        return CreateLogContext(factory, id, description,
                                GetChannelDefaultLogLevelWithMode(id, ara::log::LogMode::kConsole),
                                GetChannelDefaultLogLevelWithMode(id, ara::log::LogMode::kRemote),
                                GetChannelDefaultLogLevelWithMode(id, ara::log::LogMode::kFile));
    }

    ILogChannel* CreateLogContext(std::shared_ptr<ILogFactory> factory, ara::core::StringView id,
                                  ara::core::StringView description, ara::log::LogLevel log_level) {
        // NOTE: When user provides log_level via CreateLogger() API
        // remote/console/file levels are set to same given level.
        return CreateLogContext(factory, id, description, log_level, log_level, log_level);
    }

    /**
     * @brief Update logger loglevel
     * This function is called from libdlt throught the callback wrapper, which
     * was registered in the LogChannel ctor.
     * @param[in] context_id DLT Context ID
     * @param[in] log_level new log level for the context
     * @param[in] trace_status function trace status (not used in Adaptive)
     */
    void LogLevelChangedCb(const char* context_id, std::uint8_t log_level, std::uint8_t trace_status) override {
        (void)trace_status;
        // context_id might not be 0 terminated, so dltId is needed here.
        ara::core::String cid{dltId(context_id)};

        auto it = contexts_.find(cid);
        if (it == contexts_.end()) {
            return;
        }
        auto* lc = it->second.get();

        DltLogLevelType dlt_lvl = static_cast<DltLogLevelType>(log_level);
        ara::log::LogLevel lvl;
        if (dlt_lvl >= DLT_LOG_OFF && dlt_lvl <= DLT_LOG_VERBOSE) {
            lvl = ara::log::internal::ConvertToLogLevel(dlt_lvl);
        } else {
                std::stringstream ss;
                ss << "Callback with invalid log_level=" << log_level;
                WARN_LOG(ss.str());
                return;
        }

        if (IsDLTDUsed()) {
            lc->SetRemoteLogLevel(lvl);
            lc->SetFileLogLevel(lvl);
        }

        if (IsConsoleUsed()) {
            lc->SetConsoleLogLevel(lvl);
        }
    };

    /**
     * @brief Update log level of a channel
     *
     * Looks up the context based on the position and then informs the
     * LogChannel of the new level.
     * @param[in] log_level_pos Offset into the context structure
     * @param[in] log_level new log level for the context
     * @param[in] trace_status function trace status (not used in Adaptive)
     */
    void LogLevelChange(std::int32_t log_level_pos, std::uint8_t log_level, std::uint8_t trace_status) override {
        auto it = std::find_if(contexts_.begin(), contexts_.end(),
                               [log_level_pos](const auto& e) { return e.second->GetOffset() == log_level_pos; });

        auto search_failed = (it == contexts_.end());
        if (search_failed) {
            std::stringstream ss;
            ss << "Could not find context id for log_level_pos=" << log_level_pos;
            WARN_LOG(ss.str());
        } else {
            auto context_id = it->first;
            LogLevelChangedCb(context_id.c_str(), log_level, trace_status);
        }
    };

    /**
     * @brief Update log state of the framework
     *
     * @param[in] state New log state
     */
    void LogStateChange(ara::log::ClientState state) override {
#ifdef DEBUG_CONTROL_THREAD
        std::stringstream ss;
        ss << "Receive State Change request";
        DEBUG_LOG(ss.str());
#endif  // DEBUG_CONTROL_THREAD
        if (client_state_ != state) {
            client_state_ = state;
            FireConnectionStateHandler();
        }
    };

    /**
     * @brief Enqueue log message data to Ring buffer, invoked from LogMessage class
     *
     * @param[in] logger      Logger object
     * @param[in] logLevel    DltLogLevelType
     * @param[in] buffer      One log message payload buffer
     * @param[in] bufSize     Buffer size
     * @param[in] argsNum     Number of arguments
     */
    void EnqueueLogMessage(ILogChannel* logger, DltLogLevelType logLevel, char* buf, size_t bufSize,
                           std::int32_t argsNum) {
        if (is_deinitializing_) {
            ERROR_LOG("cannot enqueue data after ara::core::Deinitialize was called");
            return;
        }

        this->buffer_->EnqueueLogMessage(logger, logLevel, buf, bufSize, argsNum);
    };

    /**
     * @brief Enqueue sync message to Ring buffer, invoked from ara::log::Sync() call
     */
    void EnqueueSyncMessage() const {
        if (!isInitialized_) {
            ERROR_LOG("cannot Sync before ara::core::Initialize was called");
            return;
        }

        if (is_deinitializing_) {
            ERROR_LOG("cannot Sync after ara::core::Deinitialize was called");
            return;
        }

        buffer_->EnqueueSyncMessage();
        std::cout << std::flush;
    };

    /**
     * @brief Create sink chain for a logger and assign it.
     * @param[in] logger LogChannel for which the sink should be created
     */
    void SetupSink(ILogChannel* logger) {
        std::shared_ptr<ILogSink> lgr_sink = nullptr;

        auto log_mode = GetAllChannelLogMode(logger->GetId());

        if (log_mode & ara::log::LogMode::kConsole) {
            lgr_sink = std::make_shared<OrderedSinkSet>(lgr_sink, consoleSink_);
        }
        if (log_mode & ara::log::LogMode::kRemote || log_mode & ara::log::LogMode::kFile) {
            lgr_sink = std::make_shared<OrderedSinkSet>(lgr_sink, remoteSink_);
        }
        logger->setSink(lgr_sink);
    };

    /**
     * @brief check whether LogMode remote exits or not
     * @returns true if the application is configured with remote/file logging
     */
    bool IsDLTDUsed() const {
        return config_->IsDLTDUsed();
    };

    /**
     * @brief check whether LogMode console exits or not
     * @returns true if the application is configured with console logging
     */
    bool IsConsoleUsed() const {
        return config_->IsConsoleUsed();
    };

    /**
     * @brief check whether flatcfg config is loaded or not
     * @returns true if flatcfg config is loaded else false
     */
    bool IsConfigLoaded() const {
        return config_->IsConfigLoaded();
    };

    LogManagerBase() noexcept {
        // Read flatcfg configuration
        config_ = std::make_unique<LogConfig>();
        if (!config_->IsConfigLoaded()) {
            config_ = std::make_unique<LogConfigDefault>();
        }

        /**
         * If the global unordered_map object is not allocated beforehand, and the call to CreateLogger pre-empts it-
         * the unordered_map bucket number is zero. In the CreateLogger call execution, the find() method using
         * the const iterator will cause the kernel to issue a SIGFPE because the default hashing algorithm used in
         * the std implementation of unordered_map divides the total size of the map by the number of buckets.
         * Since the bucket number is zero, the division by zero throws the floating point exception. To avoid
         * this exception from ever being generated, we forcefully call the reserve() method which allocates the map
         * according to the size specified- 20 (which translates to max number of contexts per application = 20).
         * If the INTM context is created beforehand, then this reserve call will have no impact on future behavior-
         * since the availability of the internal context confirms that the global unordered_map is also created.
         * This has been tested, with the behavior of the library verified according to the expected output.
         */
        contexts_.reserve(kExpectedContexts);

        /** AZB 20908: Setup the default C++ streams to enable early-logging -
         * Due to global static initialization order being undefined, creating a global logger obj
         * with calls to CreateLogger() could lead to a segfault when writing logs to the console.
         * We perform the below explicit call to std::ios_base::Init to initialize the C++ streams
         * (std::cin, cout etc.) before they are used inside the log library for console printing.
         * This is not a Defect, but a feature extension to support the library use-case.
         */
        std::ios_base::Init();
        auto app_id = GetApplicationId();
        consoleSink_ = std::make_shared<StreamSink>(std::cout, app_id.data());

        // NOTE: Log Message FIFO is created/removed by dlt daemon, ara::log will take care
        // of creating/removing Application Control FIFO (ACF)
        remoteSink_ = std::make_shared<ipc::RemoteSink>(bosch::vrte::log::kLogIPCBasePath);

        buffer_ = std::make_shared<RingBuffer>();
    }

    /**
     * @brief Set the callback to be invoked whenever connection state changes
     * @returns None
     */
    void SetConnectionStateHandler(ara::log::ConnectionStateHandler callback) override {
        connection_state_handler_ = callback;
    }

    /**
     * @brief Invokes the callback registered by user whenever connection state changes
     * @returns None
     */
    void FireConnectionStateHandler() override {
        if (connection_state_handler_) {
#ifdef DEBUG_CONTROL_THREAD
            std::stringstream ss;
            ss << "Connection state is changed. Invoking callback...";
            DEBUG_LOG(ss.str());
            ss.str(std::string());
#endif  // DEBUG_CONTROL_THREAD
            connection_state_handler_(client_state_);
#ifdef DEBUG_CONTROL_THREAD
            ss << "ConnectionStateHandler is executed successfully";
            DEBUG_LOG(ss.str());
#endif  // DEBUG_CONTROL_THREAD
        }
    }

   private:
    std::unique_ptr<ILogConfig> config_;

    std::mutex logContextsMutex_;
    std::unordered_map<ara::core::String, std::unique_ptr<ILogChannel>> contexts_;

    std::shared_ptr<ILogBuffer> buffer_;

    ara::core::Vector<std::unique_ptr<ILogConsumer>> log_consumers_;
    ara::core::Vector<std::unique_ptr<core::ILogReceiver>> log_receivers_;

    bool isInitialized_ = false;
    bool is_deinitializing_ = false;

    std::shared_ptr<ILogSink> dltSink_;
    std::shared_ptr<ILogSink> remoteSink_;
    std::shared_ptr<StreamSink> consoleSink_;

    ara::log::ConnectionStateHandler connection_state_handler_;

    // Getters: First try flatcfg config, then return defaults
    ara::core::String GetApplicationId() const {
        auto rs = config_->GetApplicationId();
        return rs.ValueOr(kLogDefaultApplicationId);
    };

    ara::core::String GetApplicationDescription() const {
        auto rs = config_->GetApplicationDescription();
        return rs.ValueOr(kLogDefaultApplicationDescription);
    }

    size_t GetLibQueueSize() const {
        auto rs = config_->GetLibQueueSize();
        return rs.ValueOr(kLogDefaultLibQueueSize);
    };

    ara::core::String GetChannelDescription(ara::core::StringView ctx_id) const {
        if (config_->IsConfigLoaded()) {
            auto mode_channels_map = config_->GetAllLogChannelConfig(ctx_id);
            if (!mode_channels_map.empty()) {
                auto it = mode_channels_map.begin();
                if (it->second != nullptr) {
                    return it->second->GetContextDescription().ValueOr(kLogDefaultChannelContextDescription);
                }
            }
        }

        return kLogDefaultChannelContextDescription;
    }

    ara::log::LogLevel GetChannelDefaultLogLevelWithMode(ara::core::StringView ctid, ara::log::LogMode mode) const {
        if (config_->GetDisableLogging().ValueOr(false)) {
            return ara::log::LogLevel::kOff;
        }
        ara::log::LogLevel default_lvl = kLogDefaultChannelLogLevel;
        bool is_remote_sink = mode == ara::log::LogMode::kRemote || mode == ara::log::LogMode::kFile;
        if (is_remote_sink) {
            default_lvl = ara::log::LogLevel::kOff;
        }

        if (config_->IsConfigLoaded()) {
            auto cc = config_->GetLogChannelConfigWithMode(ctid, mode);
            if (cc != nullptr) {
                auto rs = cc->GetDefaultLogLevel();
                return rs.ValueOr(default_lvl);
            } else {
                auto default_cc = config_->GetLogChannelConfigWithMode("", mode);
                if (default_cc != nullptr) {
                    auto rs = default_cc->GetDefaultLogLevel();
                    return rs.ValueOr(default_lvl);
                }
            }
        }

        return default_lvl;
    };

    // Returns a combination of log mode
    ara::log::LogMode GetAllChannelLogMode(ara::core::StringView ctid) const {
        ara::log::LogMode log_mode = ara::log::LogMode(0);
        auto cc_map = config_->GetAllLogChannelConfig(ctid);
        if (!cc_map.empty()) {
            for (auto mode_it : cc_map) {
                log_mode = log_mode | mode_it.first;
            }
            return log_mode;
        } else {
            auto default_cc_map = config_->GetAllLogChannelConfig("");
            if (!default_cc_map.empty()) {
                for (auto mode_it : default_cc_map) {
                    log_mode = log_mode | mode_it.first;
                }
                return log_mode;
            }
        }
        return kLogDefaultChannelLogMode;
    }

    /* Log Client State of the framework, updated by backend */
    ara::log::ClientState client_state_{ara::log::ClientState::kUnknown};
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_MANAGER_BASE_H_
