#ifndef DRIVEUPDATE_HPP
#define DRIVEUPDATE_HPP

#include <algorithm>
#include <atomic>

#include "api_drive.h"

typedef int slog2_log_t;

typedef struct {
    unsigned int num_buffers;
} slog2_log_info_t;

typedef struct {
    int unused;
} slog2_packet_info_t;

typedef struct {
    int unused;
    std::size_t buffer_size;
    const char* buffer_name;
} slog2_buffer_info_t;

typedef int (*slog2_parse_callback_t)(slog2_packet_info_t* info, void* payload, void* param);

namespace bosch
{
namespace bsw
{
namespace ucm
{

constexpr uint8_t BOOTCHAIN_A = 0;
constexpr uint8_t BOOTCHAIN_B = 1;
constexpr uint8_t BOOTCHAIN_INVALID_ID = 64;

class DriveUpdate final
{
public:
    explicit DriveUpdate(ComponentParameterRef& paraRef);
    DriveUpdate(DriveUpdate&&) = delete;
    DriveUpdate(DriveUpdate const&) = delete;
    DriveUpdate& operator=(DriveUpdate&&) = delete;
    DriveUpdate& operator=(DriveUpdate const&) = delete;
    ~DriveUpdate();

    enum class BootChainType : UInt8
    {
        kSetActive = 0x01,
        kSetInactive = 0x02,
    };

    Bool deploy(const String& zipPath);
    Bool clone();
    Bool revert();
    Bool updateNorFlashBak();
    Bool updateNorFlashMain();
    Bool setNextBootChain(BootChainType bootChain);
    void storeDeployChain();
    Bool checkDeploy();
    Bool getActivateBootChain(UInt8& bootChain) const;
    UInt32 getProgress() { return m_progress; }

    Bool initOTALib() noexcept;
    void deinitOTALib() noexcept;
    Bool checkInit();
    const Char* otaUpdateResult2Str(ota_update_result result);
    Bool monitorUpdate() noexcept;
    void startRemoteLogThread();
    void stopRemoteLogThread();
    void printRemoteLog();
    void findRemoteLogFile();
    void printRemoteLogThroughSlogger2();
    static int printSlogger2LogCallback(slog2_packet_info_t* info, void* payload, void* param);
    void printPayload(const std::string& payload) const;
    Bool processUpdate(const Char* pPkgPath) noexcept;
    Bool checkDeployImpl();
    void clearFlags();
    Bool checkClonePackage();
    Bool partitionsync();

    inline const Char* logComponentName() const { return "DriveUpdate"; }

    ComponentParameterRef& m_paraRef;
    UInt32 m_progress{0};
    Bool m_inited{false};
    std::thread m_remoteLogThread{};
    std::atomic<Bool> m_readingLog{false};
    std::string m_remoteLogFile{};
    std::string m_remoteLogProcess{};
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#define SLOG2_LOG_INFO_INIT {0}
#define SLOG2_PACKET_INFO_INIT {0}
#define SLOG2_BUFFER_INFO_INIT {0, 0U, nullptr}

extern "C" {
int slog2_open_log(const char* path);
int slog2_get_log_info(slog2_log_t log, slog2_log_info_t* info);
int slog2_get_buffer_info(slog2_log_t log, unsigned int buffer_index, slog2_buffer_info_t* info);
int slog2_parse_static_buffer(slog2_log_t log,
                              unsigned int buffer_index,
                              slog2_packet_info_t* packet_info,
                              slog2_parse_callback_t callback,
                              void* param);
int slog2_close_log(slog2_log_t log);
}

#endif