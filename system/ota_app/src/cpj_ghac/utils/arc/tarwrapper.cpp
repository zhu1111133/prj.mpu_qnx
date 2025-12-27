

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/arc/tarwrapper.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "tarwrapper.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace arc
{
//using namespace bosch::vrte::ucm::libtar;
TarWrapper::List TarWrapper::list(const String& tarfile)
{
    std::ignore = tarfile;
    // auto inList = Wrapper::list(tarfile.c_str());
    List outList{};
    // for (auto& i: inList)
    // {
    //     Item item {i.path, static_cast<UInt64>(i.size)};
    //     outList.push_back(item);
    // }
    return outList;
}
void TarWrapper::extractGlob(const String& tarfile, const String& root, const String& glob)
{
    std::ignore = tarfile;
    std::ignore = root;
    std::ignore = glob;
    //Wrapper::extract_glob(tarfile.c_str(), root.c_str(), glob.c_str());
}
}  // namespace arc
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
