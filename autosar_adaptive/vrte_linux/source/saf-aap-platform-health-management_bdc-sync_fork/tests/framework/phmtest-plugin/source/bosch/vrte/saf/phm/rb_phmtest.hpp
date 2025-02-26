//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RB_PHMTEST_HPP_INCLUDED
#define RB_PHMTEST_HPP_INCLUDED

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "bosch/vrte/saf/ted/rb_ted_api.hpp"

using namespace bosch::vrte::saf;

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

// PHM plugin class
class CPhmPlugin : public ted::CPlugin
{
public:
    CPhmPlugin();
    ~CPhmPlugin();
    const char* getVersionInfo(void);
    void getCmdInfo(const ted::CCmdInfo** f_cmdInfo_pa, uint8_t* f_count_pu8);
    int execCmd(const std::vector<std::string>& f_cmdArgs_r, std::string& f_cmdResultDetails_r,
                ted::CommandQueue& queue);

private:
};

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch

#endif  // RB_PHMTEST_HPP_INCLUDED
