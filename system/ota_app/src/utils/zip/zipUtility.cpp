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

/// @file         src/lib/zip/zipUtility.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "zipUtility.hpp"
#include "poco/poco_zip_includes.hpp"
#include "fileUtility.hpp"
#include <fstream>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace zip
{
class DelegateResult
{
public:
    explicit DelegateResult(DecompressHandler& handler)
        : m_handler{handler}
    {
    }
    /* PRQA S 4283 EOF #RB_DEVIATION_PJ-W3_qacpp_4283 */
    void onError(const void*, std::pair<const Poco::Zip::ZipLocalFileHeader, const std::string>& info)
    {
        m_handler.m_ok = false;
        m_handler.m_info = info.second;
    }
    /* PRQA S 4283 EOF #RB_DEVIATION_PJ-W3_qacpp_4283 */
    void onOk(const void*, std::pair<const Poco::Zip::ZipLocalFileHeader, const Poco::Path>& info)
    {
        m_handler.m_ok = true;
        m_handler.m_info = info.second.toString(Poco::Path::PATH_UNIX);
    }

private:
    DecompressHandler& m_handler;
};
Bool DecompressHandler::decompress()
{
    if (m_filePath.empty()) {
        m_ok = false;
        m_info = "input file path is empty";
        return m_ok;
    }

    std::ifstream in(m_filePath.c_str(), std::ios::binary);
    if (!in.is_open()) {  // fix for coverity high impact, CID: 3619251
        m_ok = false;
        m_info = "input file not exist or cannot be opened";
        return m_ok;
    }

    Poco::Path outputDir;
    {
        std::ignore = outputDir.parseDirectory(m_outDir.c_str());
    }
    Poco::Zip::Decompress c(in, outputDir);
    DelegateResult result(*this);
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    c.EError += Poco::Delegate<DelegateResult, std::pair<const Poco::Zip::ZipLocalFileHeader, const std::string> >(&result, &DelegateResult::onError);
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    c.EOk += Poco::Delegate<DelegateResult, std::pair<const Poco::Zip::ZipLocalFileHeader, const Poco::Path> >(&result, &DelegateResult::onOk);
    {
        std::ignore = c.decompressAllFiles();
    }
    c.EError -= Poco::Delegate<DelegateResult, std::pair<const Poco::Zip::ZipLocalFileHeader, const std::string> >(&result, &DelegateResult::onError);
    c.EOk -= Poco::Delegate<DelegateResult, std::pair<const Poco::Zip::ZipLocalFileHeader, const Poco::Path> >(&result, &DelegateResult::onOk);
    return m_ok;
}

Bool DecompressHandler::decompress(const String& singleFile)
{
    if (m_filePath.empty()) {
        m_ok = false;
        m_info = "input file path is empty";
        return m_ok;
    }

    std::ifstream in(m_filePath.c_str(), std::ios::binary);
    if (!in.is_open()) {  // fix for coverity high impact, CID: 3619251
        m_ok = false;
        m_info = "input file not exist or cannot be opened";
        return m_ok;
    }

    const Poco::Zip::ZipArchive arch(in);
    /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
    const Poco::Zip::ZipArchive::FileHeaders::const_iterator it = arch.findHeader(singleFile.c_str());
    if (it == arch.headerEnd()) {
        m_ok = false;
        m_info = "no such single file in zip package";
        return m_ok;
    }
    in.clear();
    Poco::Zip::ZipInputStream zipin(in, it->second);
    const String outFile = m_outDir + "/" + utl::fileGetName(singleFile);
    std::ofstream out;
    /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
    out.open(outFile.c_str(), std::ios::binary);
    if (!out.is_open()) {
        m_ok = false;
        m_info = String("could not create ") + outFile;
        return m_ok;
    }
    if (Poco::StreamCopier::copyStream(zipin, out) == 0) {
        m_ok = false;
        m_info = "copy stream error";
        return m_ok;
    }
    m_ok = true;
    m_info = outFile;
    return m_ok;
}

}  // namespace zip
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
