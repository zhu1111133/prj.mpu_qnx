//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/dev/service.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_DEV__SERVICE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_DEV__SERVICE_H_

#include <mutex>
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/string.h"

#include "ucm/lib/dev/device_factory.h"
#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {

class Service final
    : public app::Service
    , virtual protected ucm::mock::Sequence
{
private:
    static constexpr const char* EMPTY_STRING{""};

public:
    using dev_factory_res_t =
        lib::fun::Result<std::reference_wrapper<DeviceFactory>,
                         lib::err::Error>;
    explicit Service()
        : app::Service("dev::Service")
    {}

    Service(Service&&)      = delete;
    Service(const Service&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(const Service&) = delete;

    virtual ~Service() = default;

    void add_factory(std::unique_ptr<DeviceFactory>&&) {};

    dev_factory_res_t
    get_factory(const fun::string&, const fun::string&,
                const fun::string& ipc_params = EMPTY_STRING) noexcept
    {
        (void)(ipc_params);
        bool is_err{pop<bool>()};
        if(is_err) {
        	return dev_factory_res_t::FromError(pop<lib::err::Error>());
        }
        return dev_factory_res_t::FromValue(pop<dev_factory_res_t::value_type>());
    }

protected:
    virtual bool setup_nolock() noexcept { return true; }
    virtual bool startoff_nolock() noexcept { return true; }
    virtual bool shutdown_nolock() noexcept { return true; }
};

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_DEV__SERVICE_H_
