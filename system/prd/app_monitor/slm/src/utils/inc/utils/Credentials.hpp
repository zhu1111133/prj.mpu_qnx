#ifndef UTILS_CREDENTIALS_HPP_INCLUDED
#define UTILS_CREDENTIALS_HPP_INCLUDED

#include <unistd.h>

#include <vector>

namespace prd
{
namespace utils
{
/// @brief public class which holds the credentials (UID, GID and supplementary groups_) of a process
class Credentials
{
public:
    typedef std::vector<gid_t> Groups;

    /// @brief Constructor
    Credentials()
        : uid_(0), gid_(0) {}

    /// @brief Destructor
    ~Credentials() = default;

    Credentials(const Credentials&) = delete;
    Credentials& operator=(const Credentials&) = delete;
    Credentials(Credentials&&) = delete;
    Credentials& operator=(Credentials&&) = delete;

    gid_t get_gid() const { return gid_; }
    uid_t get_uid() const { return uid_; }

    Groups& get_glist()
    {
        return groups_; /*PRQA S 4024 ++ #RB_DEVIATION_PJ-W3_qacpp_4024*/
    }

    void set_credentials(uid_t uid, gid_t gid)
    {
        uid_ = uid;
        gid_ = gid;
    }

    void push_suppl_group(const gid_t suppl_gid)
    {
        groups_.push_back(suppl_gid);
    }

    void set_credentials(uid_t uid, uid_t gid, int32_t ngroups, const gid_t *glist)
    {
        uid_ = uid;
        gid_ = gid;
        if (nullptr == glist) {
            return;
        }

        for (int32_t i = 0; i < ngroups; ++i) {
            push_suppl_group(glist[i]);
        }
    }

private:
    uid_t uid_{0};
    gid_t gid_{0};
    Groups groups_{};
};
} // namespace utils
} // namespace prd

#endif // UTILS_CREDENTIALS_HPP_INCLUDED

