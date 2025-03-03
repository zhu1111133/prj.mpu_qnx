#ifndef HSM_CLIENT
#define HSM_CLIENT

#include <memory>

class HsmClientImpl;

class HsmClient
{
private:
    std::shared_ptr<HsmClientImpl> mHsmClientImplPtr{nullptr};

public:
    HsmClient();
    /*methods*/
    virtual uint8_t HsmStatus(void);

};

#endif // HSM_CLIENT
