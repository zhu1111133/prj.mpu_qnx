#include "OsMinusConfig.h"
#include "Os_Cfg.h"
#include "IKernel.h"
#include "Target.h"
#include "Ipc_Test.h"
extern volatile uint32 Task_Counter_au32[20];

void Wdg_Ins2IntIsr(void)
{

}

void Wdg_Ins1IntIsr(void)
{

}

void Wdg_Ins0IntIsr(void)
{

}

void Fchm_CfIntIsr(void)
{

}

void Fchm_NcfIntIsr(void)
{

}

void Fchm_MissionIntIsr(void)
{

}


FUNC(void, OS_CODE) Os_Entry_Core0ArchTimer(void)
{
    Task_Counter_au32[7]++;
	ActivateTask(Can_Service0Task);
	// ActivateTask(Can_Service1Task);
    CLEAR_PENDING_INTERRUPT();
}

FUNC(void, OS_CODE) Os_Entry_Core1ArchTimer(void)
{
    Task_Counter_au32[8]++;
    CLEAR_PENDING_INTERRUPT();
}

FUNC(void, OS_CODE) Os_Entry_Core2ArchTimer(void)
{
    Task_Counter_au32[9]++;
    CLEAR_PENDING_INTERRUPT();
}

FUNC(void, OS_CODE) Os_Entry_Bist_Stcu0Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Bist_Stcu10Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Bist_Stcu11Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Bist_Stcu12Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Bist_Stcu1Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Bist_Stcu2Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Bist_Stcu3Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Bist_Stcu4Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Bist_Stcu5Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Bist_Stcu6Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Bist_Stcu7Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Bist_Stcu8Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Bist_Stcu9Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can0_DataIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can0_ErrorIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can0_TimestampIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can0_WakeupIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can1_DataIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can1_ErrorIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can1_TimestampIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can1_WakeupIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can2_DataIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can2_ErrorIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can2_TimestampIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can2_WakeupIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can3_DataIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can3_ErrorIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can3_TimestampIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can3_WakeupIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can4_DataIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can4_ErrorIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can4_TimestampIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can4_WakeupIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can5_DataIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can5_ErrorIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can5_TimestampIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can5_WakeupIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can6_DataIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can6_ErrorIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can6_TimestampIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can6_WakeupIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can7_DataIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can7_ErrorIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can7_TimestampIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can7_WakeupIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can8_DataIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can8_ErrorIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can8_TimestampIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can8_WakeupIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can9_DataIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can9_ErrorIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can9_TimestampIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Can9_WakeupIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins0Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins10Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins11Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins12Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins13Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins14Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins15Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins16Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins17Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins18Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins19Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins1Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins20Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins2Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins3Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins4Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins5Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins6Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins7Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins8Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Cmm_Ins9Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpio_Icu0ExtIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpio_Icu1ExtIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpio_Icu2ExtIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins0Ch0Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins0Ch1Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins0Ch2Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins0Ch3Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins1Ch0Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins1Ch1Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins1Ch2Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins1Ch3Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins2Ch0Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins2Ch1Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins2Ch2Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins2Ch3Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins3Ch0Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins3Ch1Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins3Ch2Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins3Ch3Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins4Ch0Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins4Ch1Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins4Ch2Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins4Ch3Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins5Ch0Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins5Ch1Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins5Ch2Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Gpt_Ins5Ch3Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch0Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch10Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch11Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch12Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch13Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch14Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch15Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch16Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch17Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch18Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch19Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch1Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch20Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch21Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch22Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch23Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch24Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch25Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch26Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch27Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch28Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch29Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch2Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch30Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch31Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch3Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch4Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch5Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch6Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch7Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch8Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_Ch9Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc0Ch0Isr(void)
{
	// LogSync("Start CpuIpc0Ch0\r\n");
	Ipc_CpuIpc0Chan0Handler();
	// LogSync("End CpuIpc0Ch3\r\n");
}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc0Ch10Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc0Ch11Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc0Ch12Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc0Ch13Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc0Ch14Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc0Ch15Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc0Ch1Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc0Ch2Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc0Ch3Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc0Ch4Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc0Ch8Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc0Ch9Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc1Ch0Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc1Ch1Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_CpuIpc1Ch2Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_HsmIpc1Ch4Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Ipc_HsmIpc1Ch5Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Pmc0_Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Pmc1_Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Pmu_Ppu0Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Pmu_ReqDeny0Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Pmu_ReqDeny2Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Pmu_ReqDeny3Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Pmu_ReqDeny4Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Pvt_BpuAlarmIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Pvt_CmnAlarmIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Pvt_McuAlarmIsr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Pwm_Generic0Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Spi0_Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Spi1_Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Spi2_Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Spi3_Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Spi4_Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Spi5_Isr(void)
{

}

FUNC(void, OS_CODE) Os_Entry_Xspi_Isr(void)
{

}

