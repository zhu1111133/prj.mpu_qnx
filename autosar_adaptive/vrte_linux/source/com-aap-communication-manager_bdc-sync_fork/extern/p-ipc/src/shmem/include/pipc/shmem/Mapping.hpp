/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_SHMEM_MAPPING_HPP
#define PIPC_SHMEM_MAPPING_HPP

#include "pipc/psx/Psx.hpp"
#include "pipc/utils/ErrnoToReturnCode.hpp"
#include "pipc/utils/String.hpp"
#include "pipc/utils/StringView.hpp"

#include <string.h>
#include <unistd.h>

namespace pipc
{
namespace shmem
{
/**
 * @brief Wrapper for a POSIX shared memory mapping.
 *
 * Creates or opens a mapping in the process' address space based on a file
 * name.
 *
 * @todo
 * Provide a clear definition for "name" and "path" and translations (which is portable).
 * For now we prepend everything with a slash coming into this class.
 */
class Mapping
{
public:
    Mapping() noexcept : name_(), size_(), addr_(nullptr), fd_(), created_()
    {
    }

    /** @brief Constructor for immediate creation. */
    Mapping(const utils::StringView& name, int oflag = O_RDWR, mode_t mode = 0666U, size_t size = 4096UL) noexcept
        : name_("/" + name), size_(size), addr_(nullptr)
    {
        create(oflag, mode, size);
    }

    /** @brief No copy operations. */
    Mapping(const Mapping&) = delete;
    Mapping& operator=(const Mapping&) = delete;

    /** @brief Move constructor. */
    Mapping(Mapping&& other) noexcept
        : name_(other.name_), size_(other.size_), addr_(other.addr_), created_(other.created_)
    {
        other.addr_ = nullptr;
    }

    /** @brief Move assignment operator. */
    Mapping& operator=(Mapping&& other) noexcept
    {
        if (this != &other)
        {
            name_       = other.name_;
            size_       = other.size_;
            addr_       = other.addr_;
            created_    = other.created_;
            other.addr_ = nullptr;
        }
        return *this;
    }

    ~Mapping()
    {
        close();
    }

    /** @brief Get the underlying file descriptor. */
    int getFd()
    {
        return fd_;
    }

    /** @brief Get the name of the mapping. */
    const utils::String& getName() const
    {
        return name_;
    }

    /** @brief Set the name of the mapping separately. */
    void setName(const utils::StringView& name)
    {
        name_ = "/" + name;
    }

    /**
     * @brief Create a new mapping with resetting the name.
     *
     * @return kOk if create succeeded, posix error translated to the corresponding ReturnCode otherwise.
     */
    ReturnCode create(const char* name, int oflag, mode_t mode, size_t size)
    {
        name_ = "/";
        name_ += name;
        return create(oflag, mode, size);
    }

    /**
     * @brief Create a new mapping without resetting the name.
     *
     * @return kOk if create succeeded, posix error translated to the corresponding ReturnCode otherwise.
     */
    ReturnCode create(int oflag, mode_t mode, size_t size)
    {
        close();
        size_    = size;
        created_ = true;

        /* RULECHECKER_comment(1, 1, check_bitop_type, "operators use signed operands because we are not allowed to modify their values", true_no_defect) */
        fd_ = psx::shm_open(name_.c_str(), O_CREAT | O_RDWR, mode);
        if (fd_ < 0)
        {
            return utils::ErrnoToReturnCode(errno);
        }

        auto ret = psx::ftruncate(fd_, static_cast<off_t>(size));
        if (ret != 0)
        {
            psx::close(fd_);
            return utils::ErrnoToReturnCode(errno);
        }
        auto err = mapAndLock(oflag);
        if (err)
        {
            return utils::ErrnoToReturnCode(err);
        }
        return ReturnCode::kOk;
    }

    /**
     * @brief Open a new mapping with resetting the name.
     *
     * @return kOk if open succeeded, posix error translated to the corresponding ReturnCode otherwise.
     */
    ReturnCode open(const char* name, int oflag, size_t size)
    {
        name_ = "/";
        name_ += name;
        return open(oflag, size);
    }

    /**
     * @brief Open the mapping without resetting the name.
     *
     * @return kOk if open succeeded, posix error translated to the corresponding ReturnCode otherwise.
     */		 

	ReturnCode open(int oflag, size_t size)
    {
        static_cast<void>(close());
        size_    = size;
        created_ = false;
		uint8_t i; // Error count
		for (i = 0U; i < 40U; i++)
		{		
			fd_  = psx::shm_open(name_.c_str(), oflag, 0U);
			if (fd_ < 0)
			{	
				// Print errorcode for each failure case	
				std::cout << "ErrnoToReturnCode : count =" << i << "errno=" << errno << std::endl;				
			}
			else 
			{
				break;
			}
			usleep(1000);
		}
		if (i>= 40)
		{			
			//Printing the error count
			std::cout << "ErrnoToReturnCode : Over (" << i <<" ) times" << std::endl;
			{
				//#include <sys/stat.h>
				struct stat buf;
				std:: cout << "ErrnoToReturnCode : checking shm object :" << name_.c_str() << std::endl;
				int ret = ::stat(name_.c_str(), &buf);
				if (ret < 0) {
					std::cout << "ErrnoToReturnCode : stat return " << errno << std::endl;
				} else {
					std::cout << "ErrnoToReturnCode : st_mode = " << buf.st_mode << std::endl;
					std::cout << "ErrnoToReturnCode : st_uid = " << buf.st_uid << std::endl;
					std::cout << "ErrnoToReturnCode : st_gid = " << buf.st_gid << std::endl;
					std::cout << "ErrnoToReturnCode : st_size = " << buf.st_size << std::endl;
				}
			}
			return utils::ErrnoToReturnCode(errno);
		}
		if ( i > 1) {
			std::cout << "ErrnoToReturnCode : success with retries =" << i << std::endl;				
		}
        auto err = mapAndLock(oflag);
        if (err != 0)
        {
            return utils::ErrnoToReturnCode(err);
        }
        return ReturnCode::kOk;
    }
    /**
     * @brief Close the mapping.
     *
     * @return kOk if close succeeded, posix error translated to the corresponding ReturnCode otherwise.
     */
    ReturnCode close()
    {
        ReturnCode result = ReturnCode::kOk;
        if (addr_)
        {
            psx::close(fd_);
            psx::munmap(addr_, size_);
            if (created_)
            {
                if (psx::shm_unlink(name_.c_str()) == -1)
                {
                    result = utils::ErrnoToReturnCode(errno);
                }
            }
            addr_ = nullptr;
        }
        return result;
    }

    /** @brief Get the mapped address. */
    inline void* get() const noexcept
    {
        return addr_;
    }

private:
    /**
     * @brief Convert an oflag value to a prot value.
     *
     * @param oflag The oflag value.
     * @return int The prot value.
     */
    static int OflagToProt(int oflag)
    {
        switch (oflag)
        {
        case O_RDONLY:
            return PROT_READ;
        case O_WRONLY:
            return PROT_WRITE;
        case O_RDWR:
        default:
            /* RULECHECKER_comment(1, 1, check_bitop_type, "operators use signed operands because we are not allowed to modify their values", true_no_defect) */
            return (PROT_READ | PROT_WRITE);
        }
    }

    /**
     * @brief Helper function to map and lock the memory.
     *
     * @return int Posix errno.
     */
    int mapAndLock(int oflag)
    {
        addr_ = psx::mmap(nullptr, size_, OflagToProt(oflag), MAP_SHARED, fd_, 0);
        if (addr_ == MAP_FAILED)
        {
            auto errnoValue = errno;
            addr_ = nullptr;
            psx::close(fd_);
            return errnoValue;
        }
        if (psx::mlock(addr_, size_) == -1)
        {
            auto errnoValue = errno;
            psx::munmap(addr_, size_);
            addr_ = nullptr;
            psx::close(fd_);
            return errnoValue;
        }
        return 0;
    }

    /** @brief Name of the associated file. */
    utils::String name_;
    /** @brief Size in Bytes of the mapping. */
    size_t size_;
    /** @brief Start address of the mapping. */
    void* addr_;
    /** @brief The underlying file descriptor. */
    int fd_;
    /** @brief Flag to check whether the file was created (false=open, true=create). */
    bool created_;
};

} // namespace shmem
} // namespace pipc

#endif // PIPC_SHMEM_MAPPING_HPP
