/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "GlobalConfigs.h"
#include "PersistencyBenchmarkConfig.h"

GlobalConfigs::GlobalConfigs() : m_genKeys(DEFAULT_GEN_KEYS)
{ }

GlobalConfigs::~GlobalConfigs()
{ }

void
GlobalConfigs::SetGenKeys(const int32_t genKeys)
{
    m_genKeys = genKeys;
}

int32_t
GlobalConfigs::GetGenKeys(void)
{
    return m_genKeys;
}
