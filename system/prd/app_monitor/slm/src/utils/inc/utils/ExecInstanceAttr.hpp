#ifndef UTILS_EXECINSTANCEATTR_HPP_INCLUDED
#define UTILS_EXECINSTANCEATTR_HPP_INCLUDED

#include <string>

#include "utils/Credentials.hpp"
#include "utils/NumCores.hpp"
#include "utils/PrimaryConfig.hpp"
#include "utils/ProcessLimits.hpp"
#include "utils/SchedulingParameters.hpp"

namespace prd
{
namespace utils
{

class ExecInstanceAttr
{

public:
    virtual ~ExecInstanceAttr() = default;

    ExecInstanceAttr()
        : cpumask_(NumCores().to_mask())
        , scheduling_param_()
        , credentials_()
        , plimits_() {}

    ExecInstanceAttr(const ExecInstanceAttr& execInsattr) = delete;
    ExecInstanceAttr& operator=(const ExecInstanceAttr&) = delete;

    bool set_cpumask(uint32_t const mask)
    {
        const bool valid = NumCores().validate_mask(mask);
        if (not valid) {
            return false;
        }
        cpumask_ = mask;
        return true;
    }

    uint32_t get_cpumask() const { return cpumask_; }

    bool set_sched(int32_t const policy, int32_t const priority)
    {
        return scheduling_param_.set_scheduling_parameters(policy, priority);
    }

    bool set_sched_default()
    {
        return scheduling_param_.set_default();
    }

    void get_scheduling_parameters(SchedulingParameters &scheduling_param) const
    {
        scheduling_param = scheduling_param_;
    }

    uid_t get_uid() const { return credentials_.get_uid(); }

    gid_t get_gid() const { return credentials_.get_gid(); }

    Credentials::Groups& get_glist() { return credentials_.get_glist(); }

    void set_credentials(const uid_t uid, const gid_t gid) { credentials_.set_credentials(uid, gid); }
    void set_credentials(const uid_t uid, const gid_t gid, int32_t ngroups, const gid_t* const glist)
    {
        credentials_.set_credentials(uid, gid, ngroups, glist);
    }

    std::string const& get_qnx_secpol_type_name() const { return qnx_secpol_type_name_; }

    void set_qnx_secpol_type(const std::string &qnx_secpol_type_name) { qnx_secpol_type_name_ = qnx_secpol_type_name; }

    void set_process_limit(const ProcessLimit& plimit) { const auto ignored = plimits_.push_limit(plimit); static_cast<void>(ignored); }

    const utils::ProcessLimits& get_process_limits() const { return plimits_; }

private:
    uint32_t cpumask_{0};
    SchedulingParameters scheduling_param_{};
    Credentials credentials_{};
    std::string qnx_secpol_type_name_{};

    ProcessLimits plimits_{};
};

} // namespace utils
} // namespace prd

#endif
