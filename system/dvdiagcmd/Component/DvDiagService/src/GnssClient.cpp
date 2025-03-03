#include "GnssClient.hpp"
#include <ara/log/logger.h>
extern "C"{
     #include <nvgpio_lib.h>
}

GnssClient::GnssClient()
{

}

GnssPinResult GnssClient::GnssPpsinStatus()
{
	GnssPinResult result;
	result.soc1_pps_in_3v3_gp28 = 0;
	result.soc2_pps_in_3v3_gp28 = 0;

	NvGpio_Handler gpio_handler;
	const char *devnode_soc1 = "/dev/nvgpio/led_state";

	auto ret = NvGpioOpen(&gpio_handler, devnode_soc1);
	if(ret != NvGpio_Success)
	{
		return result;
	}

	NvGpioLevel gpio_level;
	ret = NvGpioGetLevel(&gpio_handler, &gpio_level);
	if(ret != NvGpio_Success)
	{
		return result;
	}

	if(gpio_level == NvGpioLevel_High)
	{
		result.soc1_pps_in_3v3_gp28 = 1;
	}
	else if(gpio_level == NvGpioLevel_Low)
	{
		result.soc1_pps_in_3v3_gp28 = 0;
	}

	const char *devnode_soc2 = "/dev/nvgpio/led_state";
	ret = NvGpioOpen(&gpio_handler, devnode_soc2);
	if(ret != NvGpio_Success)
	{
		return result;
	}

	ret = NvGpioGetLevel(&gpio_handler, &gpio_level);
	if(ret != NvGpio_Success)
	{
		return result;
	}

	if(gpio_level == NvGpioLevel_High)
	{
		result.soc2_pps_in_3v3_gp28 = 1;
	}
	else if(gpio_level == NvGpioLevel_Low)
	{
		result.soc2_pps_in_3v3_gp28 = 0;
	}

	return result;


}

uint32_t GnssClient::GnssAvailableSatellites(void)
{
	return 10;
}


uint32_t GnssClient::GnssBand(void)
{
	return 1000;
}

string GnssClient::GnssPositionInfo(void)
{
	const string info = "100,100";
	return info;
}

GnssGyroInfo GnssClient::GnssGyro(void)
{
	GnssGyroInfo info;
	info.x = 1.0;
	info.y = 2.0;
	info.z = 3.0;

	return info;
}

GnssAcceleInfo GnssClient::GnssAccele(void)
{
	GnssAcceleInfo info;
	info.x = 1.0;
	info.y = 2.0;
	info.z = 3.0;

	return info;
}


