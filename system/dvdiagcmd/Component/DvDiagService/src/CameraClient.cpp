#include "CameraClient.hpp"
#include "CameraClientImpl.hpp"

CameraClient::CameraClient()
{
    #ifdef WAVE3_3S
        //mCameraClientImplPtr =  std::make_shared<CameraClientSlaveImpl>();
		mCameraClientImplPtr =  std::make_shared<CameraClientSlaveEmcImpl>();
    #else
        //mCameraClientImplPtr =  std::make_shared<CameraClientImpl>();
		mCameraClientImplPtr =  std::make_shared<CameraClientEmcImpl>();
    #endif
}

RESULT CameraClient::SetLedState(const LED_ID led_id, const STATE_OF_LED state)
{
	bool ret = mCameraClientImplPtr->SetLedState(static_cast<uint32_t>(led_id), static_cast<uint32_t>(state));
	if(!ret)
	{
		return RESULT::FAIL;
	}
	return RESULT::SUCCESS;
}

STATE_OF_LED CameraClient::GetLedState(const LED_ID led_id)
{
	int state = mCameraClientImplPtr->GetLedState(static_cast<uint32_t>(led_id));
	if(state == 1)
	{
		return STATE_OF_LED::LED_ON;
	}
	return STATE_OF_LED::LED_OFF;

}

RESULT CameraClient::SlayCamera()
{
    bool ret = mCameraClientImplPtr->SlayCamera();
	if(!ret)
	{
		return RESULT::FAIL;
	}
	return RESULT::SUCCESS;

}

RESULT CameraClient::SetCameraTestPattern(const CAMERA_ID camera_id, const TP_STATE state)
{
	bool ret = mCameraClientImplPtr->SetCameraTestPattern(static_cast<uint32_t>(camera_id), static_cast<uint32_t>(state));
	if(!ret)
	{
		return RESULT::FAIL;
	}
	return RESULT::SUCCESS;

}

RESULT CameraClient::ShowCameraOnDisplay(const CAMERA_ID camera_id, const DISPLAY_ID display_id)
{
	bool ret = mCameraClientImplPtr->ShowCameraOnDisplay(static_cast<uint32_t>(camera_id), static_cast<uint32_t>(display_id));
	if(!ret)
	{
		return RESULT::FAIL;
	}
	return RESULT::SUCCESS;

}

RESULT CameraClient::DumpCameraYuv(const CAMERA_ID camera_id)
{

	bool ret = mCameraClientImplPtr->DumpCameraYuv(static_cast<uint32_t>(camera_id));
	if(!ret)
	{
		return RESULT::FAIL;
	}
	return RESULT::SUCCESS;

}

RESULT CameraClient::PullCameraYuv(const string path, const string user_name, const string pass_word, const string sftp_ip, const uint32_t sftp_port)
{

	bool ret = mCameraClientImplPtr->PullCameraYuv(path.c_str(), user_name.c_str(), pass_word.c_str(),
		sftp_ip.c_str(), sftp_port);

	if(!ret)
	{
		return RESULT::FAIL;
	}
	return RESULT::SUCCESS;

}


RESULT CameraClient::DeleteCameraYuv()
{
	bool ret = mCameraClientImplPtr->DeleteCameraYuv();
	if(!ret)
	{
		return RESULT::FAIL;
	}
	return RESULT::SUCCESS;

}

RESULT CameraClient::CombineAllCamerasToDisplay(const DISPLAY_ID display_id)
{
	bool ret = mCameraClientImplPtr->CombineAllCamerasToDisplay(static_cast<uint32_t>(display_id));
	if(!ret)
	{
		return RESULT::FAIL;
	}
	return RESULT::SUCCESS;

}

RESULT CameraClient::CombineCameraGroupToDisplay(const CAMERA_GROUP_ID camera_group_id, const DISPLAY_ID display_id)
{
	bool ret = mCameraClientImplPtr->CombineCameraGroupToDisplay(static_cast<uint32_t>(camera_group_id), static_cast<uint32_t>(display_id));
	if(!ret)
	{
		return RESULT::FAIL;
	}
	return RESULT::SUCCESS;

}

RESULT CameraClient::StopCameraPreview(void)
{
	bool ret = mCameraClientImplPtr->StopCameraPreview();
	if(!ret)
	{
		return RESULT::FAIL;
	}
	return RESULT::SUCCESS;
}

DUMP_RESULT CameraClient::RequestDumpResult(const CAMERA_ID camera_id)
{
	uint32_t ret = mCameraClientImplPtr->RequestDumpResult(static_cast<uint32_t>(camera_id));
	if(ret == 0)
	{
		return DUMP_RESULT::FINISH;
	}
	if(ret == 1)
	{
		return DUMP_RESULT::ON_PROGRESS;
	}

	return DUMP_RESULT::FAIL;

}

PocStatus CameraClient::GetPocStatus()
{
    PocStatus poc;

	uint8_t* status = new uint8_t[CAMERA_PLATFORM_NUM];
	mCameraClientImplPtr->GetPocStatus(status);

	poc.CAM_PWR_POC02 = status[0];
	poc.CAM_PWR_POC04 = status[1];
	poc.CAM_PWR_POC03 = status[2];
	poc.CAM_PWR_POC01 = status[3];
	poc.CAM_PWR_POC06 = status[4];
	poc.CAM_PWR_POC08 = status[5];
	poc.CAM_PWR_POC07 = status[6];
	poc.CAM_PWR_POC05 = status[7];
	poc.CAM_PWR_POC10 = status[8];
	poc.CAM_PWR_POC12 = status[9];
	poc.CAM_PWR_POC11 = status[10];
	poc.CAM_PWR_POC09 = status[11];
	poc.CAM_PWR_POC13 = status[12];

	delete[] status;

	return poc;

}

