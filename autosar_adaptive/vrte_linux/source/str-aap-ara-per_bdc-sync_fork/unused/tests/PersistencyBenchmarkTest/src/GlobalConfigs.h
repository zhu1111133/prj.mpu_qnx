/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef GLOBAL_CONFIGS_H
#define GLOBAL_CONFIGS_H

#include <cstdint>

class GlobalConfigs
{
private:
    int32_t m_genKeys;

public:
    GlobalConfigs();
    ~GlobalConfigs();

    void
    SetGenKeys(const int32_t);

    int32_t
    GetGenKeys(void);
};

#endif  // GLOBAL_CONFIGS_H
