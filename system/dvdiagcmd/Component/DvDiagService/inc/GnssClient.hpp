#ifndef GNSS_CLIENT
#define GNSS_CLIENT

#include "com/bosch/wave3/dvdiag/dvdiagcmd_proxy.h"
#include <unistd.h>

using namespace com::bosch::wave3::dvdiag;

class GnssClientImpl;

class GnssClient
{
private:
    std::shared_ptr<GnssClientImpl> mGnssClientImplPtr{nullptr};

public:
    GnssClient();
    /*methods*/
    GnssPinResult GnssPpsinStatus();
    uint32_t GnssAvailableSatellites(void);
    uint32_t GnssBand(void);
    string GnssPositionInfo(void);
    GnssGyroInfo GnssGyro(void);
    GnssAcceleInfo GnssAccele(void);
};

#endif // GNSS_CLIENT


