#ifndef UCMM_VPKGFUNCTIONMANAGER_MANIFESTPARSER_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_MANIFESTPARSER_STUB_HPP

#include <fstream>
#include "componentParameterRef.hpp"
#include "typesdefine.hpp"
#include "configstorer.hpp"
#include "pkgmgr.hpp"
#include "submgr.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
class StepMgr;

namespace mnf_parser
{
class ManifestParser
{
public:
    ManifestParser(ComponentParameterRef& paraRef, PkgMgr::Ptr& pkgMgr, StepMgr& stepMgr, SubMgr& subMgr)
        : m_paraRef{paraRef}
        , m_pkgMgr{pkgMgr}
        , m_stepMgr{stepMgr}
        , m_subMgr{subMgr}
    {
    }

    virtual ~ManifestParser() = default;
    virtual Bool loadConfigFile(String const& path);

    /* UT-only: production private methods exposed as public in this stub header
       to allow direct testing of parse() double-call and saveConfig() data paths. */
    void open(StringView configPath);
    Bool parse();
    void saveConfig();

private:
    ComponentParameterRef& m_paraRef;
    PkgMgr::Ptr m_pkgMgr;
    StepMgr& m_stepMgr;
    SubMgr& m_subMgr;
    std::ifstream m_strm{};
    bool m_parsed{false};
};

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
