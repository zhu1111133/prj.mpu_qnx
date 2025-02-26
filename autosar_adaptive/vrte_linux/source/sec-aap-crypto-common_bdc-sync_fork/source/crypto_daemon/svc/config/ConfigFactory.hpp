#ifndef CONFIGFACTORY_HPP
#define CONFIGFACTORY_HPP

#include <mutex>

#include "IKeyManagerConfig.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
// parser types
extern const char* kSeccfgParser;
extern const char* kEcucfgParser;

bool Init(const std::string& keyParserType, const std::string& rootPath);

IKeyManagerConfig& GetInstance();

} // namespace config
} // namespace crypto
} // namespace svc

#endif /* CONFIGFACTORY_HPP */
