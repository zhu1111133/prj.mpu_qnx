#include "stdio.h"
#include "Crc.h"

uint8 testArray_u8[8] = {0,1,2,3,4,5,6,7};
uint16 testArray_u16[8] = {0,1,2,3,4,5,6,7};

uint8 crcResult_u8 = 0;
uint16 crcResult_u16 = 0;

int main()
{
	crcResult_u8 = Crc_CalculateCRC8(testArray_u8, 8, 0, 1);
	crcResult_u16 = Crc_CalculateCRC16(testArray_u8, 8, 0, 1);

	printf("Result CRC8: %x\n", crcResult_u8);
	printf("Result CRC16: %x\n", crcResult_u16);
}
