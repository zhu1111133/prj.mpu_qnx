#ifndef DIAG_LOG_H
#define DIAG_LOG_H

#include "ara/log/logger.h"

#include <atomic>
#include <cstdint>
#include <string>
#include <vector>
#include <iostream>
#include <mutex>
#include <memory>

/* PRQA S 2400 EOF #RB_DEVIATION_PJ-W3_qacpp_2400 */
struct DiagAny
{
// public:
    struct Base
    {
        virtual Base* clone() const = 0;
        virtual ~Base() = default;
    };

    template<typename T>
    struct Argument : Base
    {
        Argument(T t) : mData(t){};
        Base* clone()
        {
            return new Argument<T>(mData);
        }
        ~Argument() noexcept = default;
        T mData;
    };

    template<typename T>
    explicit DiagAny(T t) noexcept
    : mPtr(new Argument<T>(t))
    {
    }

    DiagAny(const DiagAny& rhs)
        : mPtr{rhs.mPtr != nullptr ? rhs.mPtr->clone() : nullptr}
    {
    }

    DiagAny& operator=(const DiagAny& rhs) &
    {
        if (this != &rhs) {
            mPtr.reset(rhs.mPtr != nullptr ? rhs.mPtr->clone() : nullptr);
        }
        return *this;
    }

    DiagAny(DiagAny&& rhs) noexcept = default;
    DiagAny& operator=(DiagAny&& rhs) noexcept = default;

    template<typename T>
    T get() const
    {
        auto derivedPtr = dynamic_cast<Argument<T>*>(mPtr);
        if (!derivedPtr) {
            throw std::bad_cast(); 
        }
        return derivedPtr->mData;
    }

    ~DiagAny() = default;

private:
    std::unique_ptr<Base> mPtr;
};

// PRQA S 2203 ++ #RB_DEVIATION_PJ-W3_qacpp_2203
struct PrintableDiagAny /*PRQA S 2110 #RB_DEVIATION_PJ-W3_qacpp_2110*/ /*PRQA S 2111 #RB_DEVIATION_PJ-W3_qacpp_2111*/
{
    using LogStream = ara::log::LogStream;
    template<typename T>
    PrintableDiagAny(T t) :mVal(t)
    {
        m_print_fn = [](LogStream& os, DiagAny& val)
        {
            os << val.get<std::decay_t<T>>();
        };
    }

    PrintableDiagAny(const PrintableDiagAny& rhs) = default;

    ~PrintableDiagAny() = default;

    PrintableDiagAny& operator=(const PrintableDiagAny& rhs) = delete;

private:
    // using print_fn_t = void(*)(std::ostream&, const DiagAny);
    using Print_fn_t = void(*)(LogStream&, DiagAny&);
    Print_fn_t m_print_fn;
    DiagAny mVal;

    friend LogStream& operator<<(LogStream& os, PrintableDiagAny val) {  /*PRQA S 2072 #RB_DEVIATION_PJ-W3_qacpp_2072*/ /*PRQA S 2107 #RB_DEVIATION_PJ-W3_qacpp_2107*/ /*PRQA S 4222 #RB_DEVIATION_PJ-W3_qacpp_4222*/
        val.m_print_fn(os, val.mVal);
        return os;
    }

};

enum class DiagLogLevel : uint8_t
{
    DIAG_LOG_LEVEL_VERBOSE = 0,
    DIAG_LOG_LEVEL_DEBUG,
    DIAG_LOG_LEVEL_INFO,
    DIAG_LOG_LEVEL_WARNING,
    DIAG_LOG_LEVEL_ERROR,
    DIAG_LOG_LEVEL_FATAL
};

template <typename T>
class SafeVector
{
private:
    std::vector<T> mVec;
    std::mutex mMtx;
public:
    void clear()
    {
        const std::unique_lock<std::mutex> lk(mMtx);
        mVec.clear();
    };
    std::vector<T> get()
    {
        std::unique_lock<std::mutex> lk(mMtx);
        std::vector<T> vec = mVec;
        mVec.clear();
        return vec;
    };
    void push_back(T v)
    {
        std::unique_lock<std::mutex> lk(mMtx);
        mVec.push_back(v);
    };

    size_t size()
    {
        const std::unique_lock<std::mutex> lk(mMtx);
        return mVec.size();
    }
    T operator[](uint32_t n) //PRQA S 2140 #RB_DEVIATION_PJ-W3_qacpp_2140
    {
        const std::unique_lock<std::mutex> lk(mMtx);
        return mVec[n];
    }
};

class DiagLogger
{
public:
    constexpr static const char* VERBOSE = "-verbose";
    constexpr static const char* DEBUG = "-debug";
    constexpr static const char* INFO = "-info";
    constexpr static const char* WARNING = "-warning";
    constexpr static const char* ERROR = "-error";
    constexpr static const char* FATAL = "-fatal";

private:
    // template<typename T>
    using Logs = SafeVector<PrintableDiagAny>;
    Logs mLogs;
    template<typename LOG>
    void put(LOG _log)
    {
        mLogs.push_back(_log);
    }

    void Flush()
    {
        switch(mLogs.size())
        {
        case 1:
        {
            getLogger(mLevel) << mLogs[0];
            break;
        }
        case 2:
        {
            getLogger(mLevel) << mLogs[0] << mLogs[1];
            break;
        }
        case 3:
        {
            getLogger(mLevel) << mLogs[0] << mLogs[1] << mLogs[2];
            break;
        }
        case 4:
        {
            getLogger(mLevel) << mLogs[0] << mLogs[1] << mLogs[2] << mLogs[3];
            break;
        }
        case 5:
        {
            getLogger(mLevel) << mLogs[0] << mLogs[1] << mLogs[2] << mLogs[3] << mLogs[4];
            break;
        }
        case 6:
        {
            getLogger(mLevel) << mLogs[0] << mLogs[1] << mLogs[2] << mLogs[3] << mLogs[4] << mLogs[5];
            break;
        }
        case 7:
        {
            getLogger(mLevel) << mLogs[0] << mLogs[1] << mLogs[2] << mLogs[3] << mLogs[4] << mLogs[5] << mLogs[6];
            break;
        }
        case 8:
        {
            getLogger(mLevel) << mLogs[0] << mLogs[1] << mLogs[2] << mLogs[3] << mLogs[4] << mLogs[5] << mLogs[6] << mLogs[7];
            break;
        }
        case 9:
        {
            getLogger(mLevel) << mLogs[0] << mLogs[1] << mLogs[2] << mLogs[3] << mLogs[4] << mLogs[5] << mLogs[6] << mLogs[7] << mLogs[8];
            break;
        }
        case 10:
        {
            getLogger(mLevel) << mLogs[0] << mLogs[1] << mLogs[2] << mLogs[3] << mLogs[4] << mLogs[5] << mLogs[6] << mLogs[7] << mLogs[8] << mLogs[9];
            break;
        }
        case 11:
        {
            getLogger(mLevel) << mLogs[0] << mLogs[1] << mLogs[2] << mLogs[3] << mLogs[4] << mLogs[5] << mLogs[6] << mLogs[7] << mLogs[8] << mLogs[9] << mLogs[10];
            break;
        }
        default:
        {
            break;
        }
        }
        mLogs.clear();
    }

public:
    DiagLogger(ara::core::StringView ctxId,
                    ara::core::StringView ctxDescription,
                    ara::log::LogLevel  ctxDefLogLevel = ara::log::LogLevel::kInfo)
    : mLogs{}
    , mLogger{ara::log::CreateLogger(ctxId, ctxDescription, ctxDefLogLevel)}
    {
        mLogs.clear();
    }

    static DiagLogger& getDiagLogger()
    {
        static DiagLogger sInstance(mCtxId, mCtxDescription, mCtxDefLogLevel);
        return sInstance;
    }

    static DiagLogger& createDiagLogger(ara::core::StringView _ctxId,
                    ara::core::StringView _ctxDescription,
                    ara::log::LogLevel  _ctxDefLogLevel = ara::log::LogLevel::kInfo)
    {
        mCtxId = _ctxId;
        mCtxDescription = _ctxDescription;
        mCtxDefLogLevel = _ctxDefLogLevel;
        return getDiagLogger();
    }

    void setLimitLevel(DiagLogLevel _limit)
    {
        mLimitLevel = _limit;
    }

    ara::log::LogStream getLogger(DiagLogLevel _level)
    {
        if(DiagLogLevel::DIAG_LOG_LEVEL_VERBOSE == _level)
        {
            return mLogger.LogVerbose();
        }
        else if(DiagLogLevel::DIAG_LOG_LEVEL_DEBUG == _level)
        {
            return mLogger.LogDebug();
        }
        else if(DiagLogLevel::DIAG_LOG_LEVEL_INFO == _level)
        {
            return mLogger.LogInfo();
        }
        else if(DiagLogLevel::DIAG_LOG_LEVEL_WARNING == _level)
        {
            return mLogger.LogWarn();
        }
        else if(DiagLogLevel::DIAG_LOG_LEVEL_ERROR == _level)
        {
            return mLogger.LogError();
        }
        else
        {
            return mLogger.LogError();
        }
    }

    template<typename T>
    DiagLogger& operator<<(T _t)
    {
        if(mLevel >= mLimitLevel)
        {
            // put log into fifo instead of logging
            // will logging when all parameters are ready
            put(_t);
            // getLogger(mLevel) << _t;
        }

        return *this;
    }

    // DiagLogger& Log(DiagLogLevel _level)
    // {
    //     // start a new logging process, output the log stored
    //     Flush();
    //     mLevel = _level;
    //     return *this;
    // }

    ara::log::LogStream Log(DiagLogLevel _level)
    {
        switch(_level)
        {
            case DiagLogLevel::DIAG_LOG_LEVEL_VERBOSE:
            {
                return mLogger.LogVerbose();
            }
            case DiagLogLevel::DIAG_LOG_LEVEL_DEBUG:
            {
                return mLogger.LogDebug();
            }
            case DiagLogLevel::DIAG_LOG_LEVEL_INFO:
            {
                return mLogger.LogInfo();
            }
            case DiagLogLevel::DIAG_LOG_LEVEL_WARNING:
            {
                return mLogger.LogWarn();
            }
            case DiagLogLevel::DIAG_LOG_LEVEL_ERROR:
            {
                return mLogger.LogError();
            }
            default:
            {
                return  mLogger.LogError();
            }
        }

    }
private:
    std::atomic<DiagLogLevel> mLevel{DiagLogLevel::DIAG_LOG_LEVEL_VERBOSE};
    // log nothing for default
    DiagLogLevel mLimitLevel{DiagLogLevel::DIAG_LOG_LEVEL_ERROR};
    ara::log::Logger& mLogger;
    static ara::core::StringView mCtxId;
    static ara::core::StringView mCtxDescription;
    static ara::log::LogLevel  mCtxDefLogLevel;
};

#define DIAG_LOG_V (DiagLogger::getDiagLogger().Log(DiagLogLevel::DIAG_LOG_LEVEL_VERBOSE)<<__FILE__<<"<"<<__LINE__<<">:")
#define DIAG_LOG_D (DiagLogger::getDiagLogger().Log(DiagLogLevel::DIAG_LOG_LEVEL_DEBUG)<<__FILE__<<"<"<<__LINE__<<">:")
#define DIAG_LOG_I (DiagLogger::getDiagLogger().Log(DiagLogLevel::DIAG_LOG_LEVEL_INFO)<<__FILE__<<"<"<<__LINE__<<">:")
#define DIAG_LOG_W (DiagLogger::getDiagLogger().Log(DiagLogLevel::DIAG_LOG_LEVEL_WARNING)<<__FILE__<<"<"<<__LINE__<<">:")
#define DIAG_LOG_E (DiagLogger::getDiagLogger().Log(DiagLogLevel::DIAG_LOG_LEVEL_ERROR)<<__FILE__<<"<"<<__LINE__<<">:")


#endif
