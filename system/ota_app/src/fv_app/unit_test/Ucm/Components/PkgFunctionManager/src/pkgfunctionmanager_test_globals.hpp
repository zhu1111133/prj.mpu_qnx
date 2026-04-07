#ifndef PKGFUNCTIONMANAGER_TEST_GLOBALS_HPP
#define PKGFUNCTIONMANAGER_TEST_GLOBALS_HPP

#include "test_types.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{
namespace test_state
{
inline bool parseAppManifestResult{true};
inline bool parsePackageResult{true};
inline bool enableRollback{true};
inline bool hasSocArtifact{true};
inline bool hasParameterArtifact{false};
inline UInt8 extractPercent{100U};
inline String socZipPath{"/tmp/soc.zip"};
inline String paraZipPath{"/tmp/para.zip"};
inline String paraManifestPath{"/tmp/para_manifest.json"};
inline bool getSocZipFileResult{true};
inline bool getParaZipFileResult{true};
inline bool getParaManifestFileResult{true};

inline void reset()
{
    parseAppManifestResult = true;
    parsePackageResult = true;
    enableRollback = true;
    hasSocArtifact = true;
    hasParameterArtifact = false;
    extractPercent = 100U;
    socZipPath = "/tmp/soc.zip";
    paraZipPath = "/tmp/para.zip";
    paraManifestPath = "/tmp/para_manifest.json";
    getSocZipFileResult = true;
    getParaZipFileResult = true;
    getParaManifestFileResult = true;
}
}  // namespace test_state
}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif
