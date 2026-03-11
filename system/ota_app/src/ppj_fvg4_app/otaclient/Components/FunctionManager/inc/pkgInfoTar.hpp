

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/FunctionManager/inc/pkgInfoTar.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef PKGINFOTAR_HPP
#define PKGINFOTAR_HPP

#include "pkginfo.hpp"
#include <fstream>

namespace bosch
{
namespace bsw
{
namespace otaclient
{
class PkgInfoTar : public PkgInfo
{
public:
    PkgInfoTar(ComponentParameterRef& paraRef, const String& packageFullPath);
    /// Copy Semantics
    PkgInfoTar(const PkgInfoTar&) = delete;
    /// Move Semantics
    PkgInfoTar(PkgInfoTar&& that) noexcept = delete;
    /// Copy Semantics
    PkgInfoTar& operator=(const PkgInfoTar& that) = delete;
    /// Move Semantics
    PkgInfoTar& operator=(PkgInfoTar&&) = delete;
    /// Virtual destructor
    ~PkgInfoTar() override
    {
        try {
            m_ifs.close();
        }
        // coverity[unclassified_parse_warning] Suppressed false positive: Exception parameter 'e' is intentionally unnamed in logic but kept for potential future logging or debugging. The current block only handles control flow upon failure.
        catch (const std::exception& e) {
            //std::cerr << e.what() << '\n';
        }
        catch (...) {
            //std::cerr << "Unknown exception caught in destructor.'\n'";
        }
    }

    Bool open() override;
    size_t read(Vector<uint8_t>& dataBlock, UInt32 blockSize) override;
    Bool eof() override;
    void close() override;
    void remove() override;
    UInt64 packageSize() override { return m_packageSize; }

private:
    std::ifstream m_ifs{};
    UInt64 m_packageSize;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //PKGINFO_HPP
