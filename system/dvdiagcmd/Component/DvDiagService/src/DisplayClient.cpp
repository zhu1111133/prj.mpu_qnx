#include "DisplayClient.hpp"
#include <string>
#include <iostream>

#include <ara/log/logger.h>


class DisplayClientImpl
{
protected:
    ara::log::Logger &myLogger;

public:
    DisplayClientImpl();
    virtual ~DisplayClientImpl() = default;
    virtual bool InitDisplay();
    virtual bool SetDisplayTestPattern(const uint32_t display_id, const uint32_t color, const uint32_t state);
};

DisplayClientImpl::DisplayClientImpl()
        :myLogger { ara::log::CreateLogger("DVDIAG", "DisplayClientImpl",
                                        ara::log::LogLevel::kVerbose) }
{

}

bool DisplayClientImpl::SetDisplayTestPattern(const uint32_t display_id, const uint32_t color, const uint32_t state)
{

    int retVal = EXIT_SUCCESS;
    if(state == 0){
        retVal = system("slay openwfd_nvsci");
    }
    else if (state == 1)
    {
        std::string mCmd {"./openwfd_nvsci "};
        mCmd.append("-s ");
        mCmd.append(std::to_string(color + 6));
        mCmd.append(" &");
        myLogger.LogInfo() << "ShowCameraOnDisplay mCmd: " + mCmd;
        retVal = system(mCmd.c_str());
    }

    if (EXIT_SUCCESS != retVal)
    {
         return false;
    }
    return true;

}

bool DisplayClientImpl::InitDisplay()
{
    int retVal = EXIT_SUCCESS;
    retVal = system("sh dv_file/display.sh 96745 &");
    if (EXIT_SUCCESS != retVal)
    {
        return false;
    }

    return true;

}


class DisplayClientSlaveImpl: public DisplayClientImpl
{

public:
    DisplayClientSlaveImpl()
    {

    }
    virtual ~DisplayClientSlaveImpl() = default;
    virtual bool InitDisplay()
    {
        return false;
    }
    virtual bool SetDisplayTestPattern(const uint32_t display_id, const uint32_t color, const uint32_t state)
    {
        (void)(display_id);
        (void)(color);
        (void)(state);
        return false;
    }
};


DisplayClient::DisplayClient()
{
    #ifdef WAVE3_3S
        mDisplayClientImplPtr = std::make_shared<DisplayClientSlaveImpl>();
    #else
        mDisplayClientImplPtr = std::make_shared<DisplayClientImpl>();
    #endif
}

RESULT DisplayClient::SetDisplayTestPattern(const DISPLAY_ID display_id, const COLOR color, const TP_STATE state)
{

    bool ret = mDisplayClientImplPtr->SetDisplayTestPattern(static_cast<uint32_t>(display_id),
        static_cast<uint32_t>(color), static_cast<uint32_t>(state));

	if (!ret)
    {
		return RESULT::FAIL;
    }
    return RESULT::SUCCESS;

}

RESULT DisplayClient::InitDisplay()
{
    bool ret = mDisplayClientImplPtr->InitDisplay();

	if (!ret)
    {
		return RESULT::FAIL;
    }
    return RESULT::SUCCESS;

}
