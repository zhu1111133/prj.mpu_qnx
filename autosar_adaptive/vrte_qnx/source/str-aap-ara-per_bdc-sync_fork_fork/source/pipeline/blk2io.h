/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_BLK2IO_H
#define PIPELINE_BLK2IO_H

#include "pipeline/idriver.h"
#include "pipeline/ipipe_mediator.h"
#include "pipeline/pipe.h"
#include "pipeline/stream_buffer.h"
#include "utils/pmr.h"

#include "ara/per/read_accessor.h"
#include "ara/per/read_write_accessor.h"

#include "ara/core/result.h"
#include "ara/core/string.h"
#include <ara/core/pmr/memory_resource.h>

namespace pipeline
{

/// @brief Blk2Io - Entry interface into the file handling pipeline, propagating file I/O operations down the pipeline
/// for consumers.
///
/// @details This is the entry point for a pipeline built for FileStorage. Any further pipes and drivers are connected
/// from this pipe onwards.
///
/// The next pipe is connected to this pipe with connectPipe(). Any operations that are intended to go through the
/// pipeline are propagated through the pipeline via the m_next pointer.
///
/// Read and write operations are handled in 4kB blocks, which are read from and written to using an internal buffer in
/// this class. The actual file write and read operations on the OS level are invoked by the last driver in the pipeline
/// (BlockDriver). These operations are triggered by calling m_next functions when:
/// - The internal buffer size is exceeded by a read or write operation in this class, or
/// - SyncToFile() is called
/* RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "Inheriting a class with special member functions is not considered an Interface class.", false) */
class CBlk2Io
    : public CIPipe
    , public virtual ara::per::ReadWriteAccessor
    , public IPipeMediator
{
public:
    CBlk2Io(ara::core::StringView filePath,
            const utils::ExtnOpenMode& openMode,
            const ara::core::pmr::polymorphic_allocator<void>& alloc);
    ~CBlk2Io() override;
    // Prevent copy and move
    CBlk2Io(const CBlk2Io&) = delete;
    CBlk2Io&
    operator=(const CBlk2Io&) = delete;
    CBlk2Io(CBlk2Io&&) = delete;
    CBlk2Io&
    operator=(CBlk2Io&&) = delete;

    /// Virtual CIPipe interfaces that have to be overridden, but do nothing in this pipe.

    /// @brief No-op function to connect a driver to this pipe.
    /// @returns If this is called, PerErrc::kExtInternal is returned.
    ara::core::Result<void> connectDriver(std::shared_ptr<CIDriver>) override;

    /// @brief No-op function to read from this pipe.
    /// @returns If this is called, PerErrc::kExtInternal is returned.
    ara::core::Result<uint32_t>
    read(uint8_t*, const uint32_t, CheckValidity) override;

    /// @brief No-op function to recover from this pipe.
    /// @returns If this is called, PerErrc::kExtInternal is returned.
    ara::core::Result<uint32_t>
    recover(uint8_t*, const uint32_t) override;

    /// @brief No-op function to write to this pipe.
    /// @returns If this is called, PerErrc::kExtInternal is returned.
    ara::core::Result<uint32_t>
    write(uint8_t*, const uint32_t, uint32_t, CheckValidity) override;

    /// @brief No-op function to seek in this pipe.
    /// @returns If this is called, PerErrc::kExtInternal is returned.
    ara::core::Result<void>
    seek_p(const uint32_t) override;

    /// @brief No-op function to tell in this pipe.
    /// @returns If this is called, PerErrc::kExtInternal is returned.
    ara::core::Result<uint32_t>
    tell_p() override;

    /// @brief Sends input/output control commands down the pipeline
    /// @param[in] cmd the command to send
    /// @param[in] args arguments to be given to the command (optional)
    /// @returns A result of void, never returns an error
    ara::core::Result<void>
    ioctl(PipeIoctl cmd, void* args = nullptr) override;

    /// @brief Connects the next pipe in the pipeline to this pipe.
    /// @details The given pipe is connected to this one by moving the pointer to m_next.
    /// @param[in] pipe     pipe to be connected
    /// @returns A result of void, never returns an error
    ara::core::Result<void>
    connectPipe(std::unique_ptr<CIPipe> pipe) override;

    /// @brief Writes a text String to a file
    /// @details The text is written to an internal buffer. If the write operation would cause the internal buffer to
    /// overflow, the buffer is written into a file by propagating the write operation down the pipeline.
    /// @param[in] s A StringView containing the characters to be written.
    /// @returns A Result of void, or an error in case of an error
    ara::core::Result<void>
    WriteText(ara::core::StringView s) noexcept override;

    /// @brief Writes binary text to a file
    /// @details The text is written to an internal buffer. If the write operation would cause the internal buffer to
    /// overflow, the buffer is written into a file by propagating the write operation down the pipeline.
    /// @param[in] b A Span of Byte containing the bytes to be written.
    /// @returns A Result of void, or an error in case of an error
    ara::core::Result<void>
    WriteBinary(ara::core::Span<const ara::core::Byte> b) noexcept override;

    /// @brief Writes a text String to a file using the insertion operator
    /// @details The text is written to an internal buffer. If the write operation would cause the internal buffer to
    /// overflow, the buffer is written into a file by propagating the write operation down the pipeline.
    /// @param[in] string A StringView containing the characters to be written.
    /// @returns A reference to ara::per::ReadWriteAccessor
    ara::per::ReadWriteAccessor&
    operator<<(ara::core::StringView string) noexcept override;

    /// @brief Passes the write buffer to the operating system for writing to the disk
    /// @details Passes CheckValidity::ENABLE to SyncToFileImpl() and thus allows using the SyncToFile() inherited from
    /// ara::per::ReadWriteAccessor without passing the CheckValidity enum to it.
    /// @returns A Result of void, or an error in case of an error
    ara::core::Result<void>
    SyncToFile() noexcept override;

    /// @brief Passes the write buffer to the operating system for writing to the disk
    /// @details The internal write buffer is passed to the next pipe in the pipeline, to flush the buffer into the
    /// actual file on the operating system.
    /// @returns A Result of void, or an error in case of an error
    ara::core::Result<void>
    SyncToFileImpl(CheckValidity checkValidity) noexcept;

    /// @brief Not yet implemented
    /// @param[in] size Size to set for the file
    /// @returns A Result of void, or an error in case of an error
    ara::core::Result<void>
    SetFileSize(uint64_t size) noexcept override;

    /// @brief Reads a character without advancing the current position
    /// @details The character is read from the internal buffer. If the buffer has not been populated yet, a read
    /// operation is propagated down the pipeline to read the actual file.
    /// @returns A Result containing the peeked character, or an error in case of an error
    ara::core::Result<char>
    PeekChar() const noexcept override;

    /// @brief Reads a byte without advancing the current position
    /// @details Calls PeekChar() internally, converting the read char value to a byte
    /// @returns A Result containing the peeked byte, or an error in case of an error
    ara::core::Result<ara::core::Byte>
    PeekByte() const noexcept override;

    /// @brief Reads a character, advancing the current position
    /// @details The character is read from the internal buffer, and the current position is advanced. If the buffer has
    /// not been populated yet, a read operation is propagated down the pipeline to read the actual file. If the current
    /// position is moved outside of the buffer, the next block is read from the file.
    /// @returns A Result containing the read character, or an error in case of an error
    ara::core::Result<char>
    GetChar() noexcept override;

    /// @brief Reads a byte, advancing the current position
    /// @details Calls GetChar()internally, converting the read char value to a byte
    /// @returns A Result containing the read byte, or an error in case of an error
    ara::core::Result<ara::core::Byte>
    GetByte() noexcept override;

    /// @brief Reads all remaining characters from the file, advancing the current position to the end of the file on
    /// success
    /// @details Reads whatever is left in the internal buffer, and keeps propagating read operations down the pipeline,
    /// until the end of file is reached.
    /// @returns A Result containing the read String, or an error in case of an error
    ara::core::Result<ara::core::String>
    ReadText() noexcept override;

    /// @brief Reads a maximum of n characters from the file, advancing the current position accordingly on success
    /// @details Reads from the internal buffer, and if n is larger than the remaining characters in the buffer,
    /// propagates read operations down the pipeline until n characters have been read.
    /// @param[in] n Number of characters to read
    /// @returns A Result containing the read String, or an error in case of an error
    ara::core::Result<ara::core::String>
    ReadText(uint64_t n) noexcept override;

    /// @brief Reads a single block of data from the file
    /// @details Calls ReadText(n), with n=blocksize. The m_recovery flag is set to true before the ReadText(n) call,
    /// causing a recovery() call to be propagated down the pipeline instead of read().
    /// @param[in] n Number of characters to read
    /// @returns A Result containing the read String, or an error in case of an error
    ara::core::Result<ara::core::String>
    RecoverData() noexcept;

    /// @brief Reads a vector of bytes from the file, advancing the current position to the end of the file on success
    /// @details Calls ReadText() internally, converting the read String to a vector of Bytes
    /// @returns A Result containing the read byte, or an error in case of an error
    ara::core::Result<ara::core::Vector<ara::core::Byte>>
    ReadBinary() noexcept override;

    /// @brief Reads a maximum of n bytes from the file, advancing the current position accordingly on success
    /// @details Calls ReadText(n) internally, converting the read String to a vector of bytes
    /// @returns A Result containing the read byte, or an error in case of an error
    ara::core::Result<ara::core::Vector<ara::core::Byte>>
    ReadBinary(uint64_t n) noexcept override;

    /// @brief Reads a line of characters into a String, advancing the current position accordingly on success
    /// @details The delimiter is discarded before returning the String to the user. In case of an error, the current
    /// position is not changed.
    /// @param[in] delim The character that is used as delimiter.
    /// @returns A Result containing the read String, or an error in case of an error
    ara::core::Result<ara::core::String>
    ReadLine(char delim) noexcept override;

    /// @brief Gets the current position relative to the beginning of the file
    /// @returns The current position in the file in bytes from the beginning of the file
    uint64_t
    GetPosition() const noexcept override;

    /// @brief Sets the current position relative to the beginning of the file
    /// @param[in] position The position to set as the current position
    /// @returns A Result of void, or an error in case of an error
    ara::core::Result<void>
    SetPosition(uint64_t position) noexcept override;

    /// @brief Sets the current position relative to the given origin
    /// @param[in] origin Starting point from which to offset bytes
    /// @param[in] offset Offset in bytes relative to origin
    /// @returns A Result containing the new position in bytes from the beginning of the file, or an error in case of an
    /// error
    ara::core::Result<uint64_t>
    MovePosition(ara::per::Origin origin, int64_t offset) noexcept override;

    /// @brief Checks if the current position is at the end of the file
    /// @returns True if position is at the end of the file, or false in case of an error
    bool
    IsEof() const noexcept override;

    /// @brief Not yet implemented
    /// @returns Size of the file in bytes
    uint64_t
    GetSize() const noexcept override;

    /// @brief Proxy function for cstreambuffer to forward a call the next pipe's read function
    /// @details If m_recovery is set to true, calls the next pipe's recover function instead of read
    /// @param[in] block buffer into which data to be recovered
    /// @param[in] blockId identifier to the block index to be recovered
    /// @returns Result of the call made to the next pipe's read or recover function
    ara::core::Result<uint32_t>
    PipeReadFwd(uint8_t* block, const uint32_t blockId) override;

    /// @brief Proxy function for cstreambuffer to forward a call the next pipe's write function
    /// @param[in] block buffer from which data is to be written
    /// @param[in] blockId identifier to the block index to be written to
    /// @param[in] datasize size of data to write, in bytes
    /// @returns Result of the call made to the next pipe's write function
    ara::core::Result<uint32_t>
    PipeWriteFwd(uint8_t* block, const uint32_t blockId, uint32_t datasize) override;

    /// @brief Proxy function for cstreambuffer to forward a call the next pipe's ioctl function
    /// @param[in] cmd ioctl command to be executed
    /// @returns Result of the call made to the next pipe's ioctl function
    ara::core::Result<void>
    PipeIoctlFwd(PipeIoctl cmd) override;

    /// @brief Proxy function for calling GetSize() via IPipeMediator
    /// @returns Size of the file in bytes
    uint64_t
    GetFileContentSize() const noexcept override;

    /// @brief Proxy function to get the m_recoveredFlag from the next pipe
    /// @returns Result of true if m_recoveredFlag is true, otherwise false
    ara::core::Result<bool>
    getRecoveredFlag() override;

    /// @brief Proxy function to clear the m_recoveredFlag in the next pipe
    /// @returns Result of true on success, otherwise false
    ara::core::Result<void>
    clearRecoveredFlag() override;

private:
    // TODO: removed with fstream rework as they're no longer needed
    enum class AlignPos : uint8_t
    {
        eGetToPut = 0,
        ePutToGet = 1,
    };
    std::iostream::pos_type
    AlignPutGetPos(AlignPos alignPos);

    /// function to write user data to iostream
    ara::core::Result<void>
    Write(const char* s, std::streamsize n, ara::core::String str);

    /// Function to get a single character from iostream
    ara::core::Result<char>
    GetCharImpl();

private:
    ara::core::pmr::polymorphic_allocator<void> m_alloc;
    std::unique_ptr<std::iostream> myStream;
    std::unique_ptr<cstreambuffer> myStreambuffer;

    utils::ExtnOpenMode m_openMode;
    utils::pmr::String m_masterFilePath;
    ara::core::Result<uint32_t> m_nextPipeError;
    bool m_recovery;

    // Workaround to be able to pass the checkValidity value to the redundancy pipeline via cstreambuffer
    CheckValidity m_checkValidity { CheckValidity::ENABLE };
};

}  // namespace pipeline

#endif  // PIPELINE_BLK2IO_H
