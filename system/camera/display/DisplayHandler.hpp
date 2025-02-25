#include <iostream>
#include <unistd.h>
#include <string>
#include "hb_vio_interface.h"

class DisplayHandler
{

public:
    DisplayHandler(uint32_t iduIdx, std::string cfgPath);
    ~DisplayHandler();
    void init();
    void update(void *buf, uint32_t size);
    void* getBuffer();
private:

    uint32_t mIduIdx = 0;
    std::string mCfgPath;
    uint32_t mPipeId = 0;
    hb_vio_buffer_t mDispBuf;
};