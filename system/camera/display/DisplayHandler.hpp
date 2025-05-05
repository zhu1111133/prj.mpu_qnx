#ifndef DISPLAYHANDLER_HPP
#define DISPLAYHANDLER_HPP

#include <iostream>
#include <unistd.h>
#include <string>
#include "hb_vio_interface.h"
#include "hb_disp_interface.h"

class DisplayHandler
{

public:
    DisplayHandler(uint32_t iduIdx, std::string cfgPath);
    ~DisplayHandler();
    void update(void *buf);
    void init();
    void deInit();

private:

    uint32_t mIduIdx = 0;
    std::string mCfgPath;
    output_cfg_t output_cfg = {0};
};

#endif // DISPLAYHANDLER_HPP