#ifndef DISPLAY_CLIENT
#define DISPLAY_CLIENT

#include "com/bosch/wave3/dvdiag/dvdiagcmd_proxy.h"
using namespace com::bosch::wave3::dvdiag;

class DisplayClientImpl;

class DisplayClient
{
private:
    std::shared_ptr<DisplayClientImpl> mDisplayClientImplPtr{nullptr};

public:
    DisplayClient();
    RESULT InitDisplay();
    RESULT SetDisplayTestPattern(const DISPLAY_ID display_id, const COLOR color, const TP_STATE state);
};

#endif //DISPLAY_CLIENT
