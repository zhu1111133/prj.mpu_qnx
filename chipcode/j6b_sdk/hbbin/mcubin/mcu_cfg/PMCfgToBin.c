#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "PMConfig.h"
#include "Pmu_Lld_J6ePdId.h"
#include "PMTypes.h"

PartitionManagement_StaticSetRegInfoType StaticSetRegs[15] =
{
#ifdef CONFIG_CPU_CLUSTER0_SPLIT_MODE
	{PD_ID_CPU_CLUST0_TOP, 0x30030208, 0x20000000, 0x60000000},
#elif CONFIG_CPU_CLUSTER0_HYBRID_MODE
	{PD_ID_CPU_CLUST0_TOP, 0x30030208, 0x40000000, 0x60000000},
#elif CONFIG_CPU_CLUSTER0_LOCK_MODE
	{PD_ID_CPU_CLUST0_TOP, 0x30030208, 0x60000000, 0x60000000},
#endif
#ifdef CONFIG_CPU_CLUSTER1_SPLIT_MODE
	{PD_ID_CPU_CLUST1_TOP, 0x30830208, 0x20000000, 0x60000000},
#elif CONFIG_CPU_CLUSTER1_HYBRID_MODE
	{PD_ID_CPU_CLUST1_TOP, 0x30830208, 0x40000000, 0x60000000},
#elif CONFIG_CPU_CLUSTER1_LOCK_MODE
	{PD_ID_CPU_CLUST1_TOP, 0x30830208, 0x60000000, 0x60000000},
#endif
	{PD_ID_HSPERI_TOP, 0x3300002c, 0x00000000, 0xffffffff},
	{PD_ID_HSPERI_TOP, 0x3327e000, 0x00000002, 0x00000002},
	{PD_ID_HSPERI_TOP, 0x332fe000, 0x00000002, 0x00000002},
	{PD_ID_HSPERI_TOP, 0x3327e248, 0x00000578, 0x00001fff},
	{PD_ID_HSPERI_TOP, 0x3327e258, 0x0000000e, 0x0000007f},
	{PD_ID_HSPERI_TOP, 0x3327e194, 0x00000013, 0x0000001f},
	{PD_ID_HSPERI_TOP, 0x332fe248, 0x00000578, 0x00001fff},
	{PD_ID_HSPERI_TOP, 0x332fe258, 0x0000000e, 0x0000007f},
	{PD_ID_HSPERI_TOP, 0x332fe194, 0x00000013, 0x0000001f},
	{PD_ID_HSPERI_TOP, 0x3327e000, 0x00000000, 0x00000002},
	{PD_ID_HSPERI_TOP, 0x332fe000, 0x00000000, 0x00000002},
	{PD_ID_HSPERI_TOP, 0x3327e000, 0x00008000, 0x00008000},
	{PD_ID_HSPERI_TOP, 0x332fe000, 0x00008000, 0x00008000},
};

int main() {
    uint32_t Index = 0;
    uint32_t StaticSetRegsNum;
    uint32_t RegGroupNum = 0;
    uint32_t CurRegNum;
    uint32_t CurPwrDomId;
    uint32_t NextOffset = 0;
    long RegGroupNumOffset;
    PartitionManagement_PowerDomainRegGroupType RegGroup;

    FILE* File = fopen("PMCfg.bin", "wb");
    if (File == NULL) {
        printf("Can not open file\n");
        return -1;
    }

    /* Get StaticSetRegsNum */
    StaticSetRegsNum = (uint32_t)(sizeof(StaticSetRegs) / sizeof(StaticSetRegs[0]));
    fwrite(&StaticSetRegsNum, sizeof(uint32_t), 1, File);

    fwrite(StaticSetRegs, sizeof(StaticSetRegs), 1, File);

    RegGroupNumOffset = ftell(File);

    fwrite(&RegGroupNum, sizeof(uint32_t), 1, File);

    NextOffset = (uint32_t)(sizeof(uint32_t));

    /* Get RegGroup */
    while (Index < StaticSetRegsNum)
    {
        CurRegNum = 0;
        CurPwrDomId = StaticSetRegs[Index].PwrDomId;
        RegGroup.Offset = NextOffset;
        RegGroup.PwrDomId = CurPwrDomId;
        while (CurPwrDomId == StaticSetRegs[Index].PwrDomId)
        {
            CurRegNum++;
            Index++;
        }
        RegGroupNum++;
        RegGroup.RegNum = CurRegNum;
        fwrite(&RegGroup, sizeof(PartitionManagement_PowerDomainRegGroupType), 1, File);
        NextOffset += (uint32_t)(CurRegNum * sizeof(PartitionManagement_StaticSetRegInfoType));
    }

    if (fseek(File, RegGroupNumOffset, SEEK_SET) != 0) {
        return -1;
    }
    fwrite(&RegGroupNum, sizeof(uint32_t), 1, File);

    fclose(File);

    return 0;
}
