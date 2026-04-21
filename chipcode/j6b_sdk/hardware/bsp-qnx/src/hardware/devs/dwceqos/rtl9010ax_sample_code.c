// All functions can refer to RTL9010Ax_Sample_Code_Note_v1.1.pdf.

#include "rtl9010ax_sample_code.h"

u16 param_check[1 * 3] = {0x0BC4, 21, 0x16FE};
u16 param_check2[3] = {0xD700, 0x880F, 0x262D};

u16 param_with_NWAY_check[6] = {0x0A54, 21, 0xFA06, 0x0BC4, 21, 0x16FE};
u16 param_with_NWAY_check2[14] = {0x2C03, 0x2C07, 0x2C0B, 0x6054, 0xA701, 0xD500, 0x2108, 0x4054, 0x8701, 0xA74A, 0x20DE, 0xD700, 0x880F, 0x262D};

u16 param_with_NWAY_TC10_check1[12] = {0x0A54, 21, 0xFA06, 0x0BC4, 21, 0x16FE, 0, 0x8585, 0x0803, 0xA4E, 19, 0x0002};
u16 param_with_TC10_SGMII_check1[12] = {0x0A54, 21, 0xFA06, 0x0BC4, 21, 0x16FE, 0, 0x8585, 0x0803, 0xA4E, 19, 0x0002};

u16 param_with_NWAY_TC10_check2[122] = {0xaf86, 0x20af, 0x86b0, 0xaf86, 0xc9af, 0x86c9, 0xe0a4, 0x2ce1, 0xa42d, 0xf62e, 0xe4a4, 0x2ce5,
										0xa42d, 0xef13, 0x3901, 0x9e09, 0xef13, 0x3906, 0x9e39, 0xaf0c, 0x9002, 0x86c9, 0xe0a4, 0x2ce1,
										0xa42d, 0xf72e, 0xe4a4, 0x2ce5, 0xa42d, 0xe0a5, 0xcce1, 0xa5cd, 0xac2c, 0x0ce0, 0xa46e, 0xe1a4,
										0x6f59, 0x389e, 0x44ae, 0xebe0, 0xa46c, 0xe1a4, 0x6df7, 0x23e4, 0xa46c, 0xe5a4, 0x6dae, 0x1102,
										0x86c9, 0xe0a4, 0x2ce1, 0xa42d, 0xf72e, 0xe4a4, 0x2ce5, 0xa42d, 0xeea4, 0x9420, 0xeea4, 0x9507,
										0xe0a4, 0x6ee1, 0xa46f, 0x5938, 0x9e0f, 0x3938, 0x9ff2, 0xeedd, 0x0006, 0xeedd, 0x01d4, 0xaf0d,
										0x78ee, 0xa494, 0x20ee, 0xa495, 0xfaaf, 0x0cbd, 0xeea4, 0x9420, 0xeea4, 0x95fa, 0xe0a4, 0x2ce1,
										0xa42d, 0xf62e, 0xe4a4, 0x2ce5, 0xa42d, 0xaf0d, 0x66f8, 0xf9fa, 0xef69, 0xe0a6, 0x1ee1, 0xa61f,
										0x591f, 0xef31, 0x390f, 0xaaf2, 0xef13, 0x3919, 0xabec, 0xeea5, 0xce00, 0xeea5, 0xcf01, 0xe0a6,
										0x1ee1, 0xa61f, 0x591f, 0x390e, 0x9ff4, 0xeea5, 0xce00, 0xeea5, 0xcf00, 0xef96, 0xfefd, 0xfc04,
										0x0000, 0x0000};
u16 param_with_NWAY_TC10_check3[142] = {0x2c06, 0x2c09, 0x2c39, 0x2c51, 0x2c5f, 0x2c63, 0xd700, 0x880f, 0x262d, 0xd300,
										0xa904, 0xa908, 0xd04c, 0xd188, 0x41ac, 0xd079, 0x4002, 0xd191, 0xd700, 0x31df,
										0x7651, 0xd701, 0x6446, 0x5f79, 0x6158, 0x4001, 0x2c0f, 0xd700, 0x31df, 0x7651,
										0x6098, 0xd701, 0x4302, 0x2c1b, 0xa101, 0xd0ea, 0xd182, 0xc000, 0xc4c0, 0xac80,
										0x16ef, 0xa02f, 0xa301, 0xe027, 0x0221, 0x164a, 0x5ff8, 0x8107, 0xd07a, 0xd185,
										0x164a, 0x5ff8, 0xc000, 0x8267, 0x8301, 0x22ae, 0x22ef, 0xe038, 0x0c08, 0xce04,
										0xcf02, 0xcf01, 0xd704, 0x420b, 0xd70c, 0x5fa6, 0x1653, 0xd0b7, 0xd1c3, 0xd700,
										0x33f8, 0x1c85, 0x63eb, 0xd704, 0x40ab, 0x3149, 0x7c4e, 0x2c45, 0x5ef9, 0xa101,
										0x2c85, 0xe038, 0x0c30, 0xce04, 0xcf02, 0xcf01, 0xd70c, 0xd704, 0x5eeb, 0xd70c,
										0x5fa6, 0x1653, 0xd0b7, 0xd1c3, 0x2c67, 0x6054, 0xa701, 0xd500, 0x2108, 0x4054,
										0x8701, 0xa74a, 0x20de, 0xd704, 0x33f8, 0x1c85, 0x605c, 0x7fab, 0xd0bb, 0xa101,
										0xd1b0, 0xd002, 0xd1c0, 0xd704, 0x317b, 0x0c7d, 0x317c, 0x3c77, 0x2c72, 0xe038,
										0x0c38, 0xd705, 0x4002, 0x1658, 0x2872, 0x8101, 0xd07a, 0xd1b1, 0xd704, 0x33fb,
										0x1c85, 0x5e8b, 0x2c81, 0x8c38, 0xd503, 0xa304, 0xa260, 0xd500, 0xd705, 0x4002,
										0x1658, 0x2886};
u16 param_with_SGMII_check[180] = {0xaf86, 0x20af, 0x862a, 0xaf86, 0x2aaf, 0x862a, 0xee82, 0xf600, 0x0286, 0x2aaf,
								   0x096b, 0xf8f9, 0xef59, 0xf9fa, 0xfbbf, 0x8768, 0x023c, 0x5f00, 0x0000, 0xad28,
								   0x1aae, 0x03af, 0x86e4, 0xe187, 0x6bd0, 0x001b, 0x019e, 0x13d0, 0x011b, 0x019e,
								   0x34d0, 0x021b, 0x019e, 0xe8ee, 0x876b, 0x00af, 0x8748, 0xbf87, 0x5002, 0x3c5f,
								   0xac28, 0x03af, 0x8748, 0xbf87, 0x5302, 0x43bb, 0x0243, 0xc3ee, 0x876b, 0x0102,
								   0x42e7, 0xef47, 0xe487, 0x6ce5, 0x876d, 0xaf87, 0x48bf, 0x8756, 0x023c, 0x5fac,
								   0x281a, 0xe087, 0x6ce1, 0x876d, 0xef64, 0xe087, 0x6ee1, 0x876f, 0xef74, 0x0243,
								   0x02ac, 0x5035, 0x00af, 0x8748, 0xbf87, 0x5902, 0x43bb, 0x0243, 0xc3ee, 0x876b,
								   0x02bf, 0x8765, 0x0243, 0xbbbf, 0x875c, 0x0243, 0xbbbf, 0x8762, 0x0243, 0xbbee,
								   0x8774, 0x0002, 0x42e7, 0xef47, 0xe487, 0x70e5, 0x8771, 0xaf87, 0x48ee, 0x876b,
								   0x00ee, 0x8775, 0x01af, 0x8748, 0xe087, 0x70e1, 0x8771, 0xef64, 0xe087, 0x72e1,
								   0x8773, 0xef74, 0x0243, 0x02ad, 0x504e, 0xbf87, 0x5c02, 0x3c5f, 0x3c00, 0x009f,
								   0x0dbf, 0x875f, 0x023c, 0x5f3c, 0x0000, 0x9f02, 0xae27, 0xbf87, 0x6502, 0x43bb,
								   0xbf87, 0x5c02, 0x43bb, 0xbf87, 0x6202, 0x43bb, 0xe187, 0x7411, 0xe587, 0x7439,
								   0x03aa, 0x19ee, 0x876b, 0x00ee, 0x8776, 0x01ae, 0x0f02, 0x42e7, 0xef47, 0xe487,
								   0x70e5, 0x8771, 0xee87, 0x7400, 0xfffe, 0xfdef, 0x95fd, 0xfc04, 0xeecf, 0x0411,
								   0xcc00, 0x00cc, 0x7a00, 0xd04a, 0xf0cc, 0x40f8, 0xcc42, 0xf0cc, 0x4420, 0xcc70,
								   0x11ce, 0x0000, 0x0000, 0x003c, 0x0000, 0x003c, 0x0000, 0x0000, 0x0000, 0x0000};
u16 param_with_TC10_SGMII_check2[246] = {0xaf86, 0x20af, 0x86b0, 0xaf86, 0xc9af, 0x86d3, 0xe0a4, 0x2ce1, 0xa42d, 0xf62e,
										 0xe4a4, 0x2ce5, 0xa42d, 0xef13, 0x3901, 0x9e09, 0xef13, 0x3906, 0x9e39, 0xaf0c,
										 0x9002, 0x83fe, 0xe0a4, 0x2ce1, 0xa42d, 0xf72e, 0xe4a4, 0x2ce5, 0xa42d, 0xe0a5,
										 0xcce1, 0xa5cd, 0xac2c, 0x0ce0, 0xa46e, 0xe1a4, 0x6f59, 0x389e, 0x44ae, 0xebe0,
										 0xa46c, 0xe1a4, 0x6df7, 0x23e4, 0xa46c, 0xe5a4, 0x6dae, 0x1102, 0x83fe, 0xe0a4,
										 0x2ce1, 0xa42d, 0xf72e, 0xe4a4, 0x2ce5, 0xa42d, 0xeea4, 0x9420, 0xeea4, 0x9507,
										 0xe0a4, 0x6ee1, 0xa46f, 0x5938, 0x9e0f, 0x3938, 0x9ff2, 0xeedd, 0x0006, 0xeedd,
										 0x01d4, 0xaf0d, 0x78ee, 0xa494, 0x20ee, 0xa495, 0xfaaf, 0x0cbd, 0xeea4, 0x9420,
										 0xeea4, 0x95fa, 0xe0a4, 0x2ce1, 0xa42d, 0xf62e, 0xe4a4, 0x2ce5, 0xa42d, 0xaf0d,
										 0x66ee, 0x82f6, 0x0002, 0x86d3, 0xaf09, 0x6bf8, 0xf9ef, 0x59f9, 0xfafb, 0xbf87,
										 0xf102, 0x3c5f, 0x0000, 0x00ad, 0x281a, 0xae03, 0xaf87, 0x6de1, 0x87f4, 0xd000,
										 0x1b01, 0x9e13, 0xd001, 0x1b01, 0x9e34, 0xd002, 0x1b01, 0x9ee8, 0xee87, 0xf400,
										 0xaf87, 0xd1bf, 0x87d9, 0x023c, 0x5fac, 0x2803, 0xaf87, 0xd1bf, 0x87dc, 0x0243,
										 0xbb02, 0x43c3, 0xee87, 0xf401, 0x0242, 0xe7ef, 0x47e4, 0x87f5, 0xe587, 0xf6af,
										 0x87d1, 0xbf87, 0xdf02, 0x3c5f, 0xac28, 0x1ae0, 0x87f5, 0xe187, 0xf6ef, 0x64e0,
										 0x87f7, 0xe187, 0xf8ef, 0x7402, 0x4302, 0xac50, 0x1500, 0xaf87, 0xd102, 0x8439,
										 0x0242, 0xe7ef, 0x47e4, 0x87f9, 0xe587, 0xfaaf, 0x87d1, 0xee87, 0xf400, 0xee87,
										 0xfe01, 0xaf87, 0xd1e0, 0x87f9, 0xe187, 0xfaef, 0x64e0, 0x87fb, 0xe187, 0xfcef,
										 0x7402, 0x4302, 0xad50, 0x4ebf, 0x87e5, 0x023c, 0x5f3c, 0x0000, 0x9f0d, 0xbf87,
										 0xe802, 0x3c5f, 0x3c00, 0x009f, 0x02ae, 0x27bf, 0x87ee, 0x0243, 0xbbbf, 0x87e5,
										 0x0243, 0xbbbf, 0x87eb, 0x0243, 0xbbe1, 0x87fd, 0x11e5, 0x87fd, 0x3903, 0xaa19,
										 0xee87, 0xf400, 0xee87, 0xff01, 0xae0f, 0x0242, 0xe7ef, 0x47e4, 0x87f9, 0xe587,
										 0xfaee, 0x87fd, 0x00ff, 0xfefd, 0xef95, 0xfdfc, 0x04ee, 0xcf04, 0x11cc, 0x0000,
										 0xcc7a, 0x00d0, 0x4af0, 0xcc40, 0xf8cc, 0x42f0, 0xcc44, 0x20cc, 0x7011, 0xce00,
										 0x0000, 0x0000, 0x3c00, 0x0000, 0x3c00, 0x0000};

u16 param_with_TC10_SGMII_check3[53] = {0xf8f9, 0xfaef, 0x69e0, 0xa61e, 0xe1a6, 0x1f59, 0x1fef, 0x3139, 0x0faa, 0xf2ef,
										0x1339, 0x19ab, 0xecee, 0xa5ce, 0x00ee, 0xa5cf, 0x01e0, 0xa61e, 0xe1a6, 0x1f59,
										0x1f39, 0x0e9f, 0xf4ee, 0xa5ce, 0x00ee, 0xa5cf, 0x00ef, 0x96fe, 0xfdfc, 0x04f8,
										0xf9fa, 0xef69, 0xbf87, 0xe202, 0x43bb, 0x0243, 0xc3ee, 0x87f4, 0x02bf, 0x87ee,
										0x0243, 0xbbbf, 0x87e5, 0x0243, 0xbbbf, 0x87eb, 0x0243, 0xbbee, 0x87fd, 0x00ef,
										0x96fe, 0xfdfc, 0x0400};

u16 param_with_TC10_SGMII_check4[142] = {0x2c06, 0x2c09, 0x2c39, 0x2c51, 0x2c5f, 0x2c63, 0xd700, 0x880f, 0x262d, 0xd300,
										 0xa904, 0xa908, 0xd04c, 0xd188, 0x41ac, 0xd079, 0x4002, 0xd191, 0xd700, 0x31df,
										 0x7651, 0xd701, 0x6446, 0x5f79, 0x6158, 0x4001, 0x2c0f, 0xd700, 0x31df, 0x7651,
										 0x6098, 0xd701, 0x4302, 0x2c1b, 0xa101, 0xd0ea, 0xd182, 0xc000, 0xc4c0, 0xac80,
										 0x16ef, 0xa02f, 0xa301, 0xe027, 0x0221, 0x164a, 0x5ff8, 0x8107, 0xd07a, 0xd185,
										 0x164a, 0x5ff8, 0xc000, 0x8267, 0x8301, 0x22ae, 0x22ef, 0xe038, 0x0c08, 0xce04,
										 0xcf02, 0xcf01, 0xd704, 0x420b, 0xd70c, 0x5fa6, 0x1653, 0xd0b7, 0xd1c3, 0xd700,
										 0x33f8, 0x1c85, 0x63eb, 0xd704, 0x40ab, 0x3149, 0x7c4e, 0x2c45, 0x5ef9, 0xa101,
										 0x2c85, 0xe038, 0x0c30, 0xce04, 0xcf02, 0xcf01, 0xd70c, 0xd704, 0x5eeb, 0xd70c,
										 0x5fa6, 0x1653, 0xd0b7, 0xd1c3, 0x2c67, 0x6054, 0xa701, 0xd500, 0x2108, 0x4054,
										 0x8701, 0xa74a, 0x20de, 0xd704, 0x33f8, 0x1c85, 0x605c, 0x7fab, 0xd0bb, 0xa101,
										 0xd1b0, 0xd002, 0xd1c0, 0xd704, 0x317b, 0x0c7d, 0x317c, 0x3c77, 0x2c72, 0xe038,
										 0x0c38, 0xd705, 0x4002, 0x1658, 0x2872, 0x8101, 0xd07a, 0xd1b1, 0xd704, 0x33fb,
										 0x1c85, 0x5e8b, 0x2c81, 0x8c38, 0xd503, 0xa304, 0xa260, 0xd500, 0xd705, 0x4002,
										 0x1658, 0x2886};

s16 RTL9010Ax_Initial_Configuration(struct mii_softc *sc)
{
	u32 mdio_data = 0;
	u32 timer = 2000; // set a 2ms timer

	// PHY Parameter Start //
	PHY_WRITE(sc, 31, 0x0BC4);
	PHY_WRITE(sc, 21, 0x16FE);

	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0010);
	PHY_WRITE(sc, 27, 0xB830);
	PHY_WRITE(sc, 28, 0x8000);
	PHY_WRITE(sc, 27, 0xB800);
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0040);

	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x9100);
	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0001);

	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0290);
	PHY_WRITE(sc, 27, 0xA012);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xA014);
	PHY_WRITE(sc, 28, 0xD700);
	PHY_WRITE(sc, 28, 0x880F);
	PHY_WRITE(sc, 28, 0x262D);
	PHY_WRITE(sc, 27, 0xA01A);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xA000);
	PHY_WRITE(sc, 28, 0x162C);
	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0210);

	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB800);
	timer = 2000; // set a 2ms timer
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0000);
	// End //

	return SUCCESS;
}

s16 RTL9010Ax_Initial_with_NWAY_Configuration(struct mii_softc *sc)
{

	u32 mdio_data = 0;
	u32 timer = 2000; // set a 2ms timer

	// PHY Parameter Start //
	PHY_WRITE(sc, 31, 0x0A54);
	PHY_WRITE(sc, 21, 0xFA06);
	PHY_WRITE(sc, 31, 0x0BC4);
	PHY_WRITE(sc, 21, 0x16FE);

	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0010);
	PHY_WRITE(sc, 27, 0xB830);
	PHY_WRITE(sc, 28, 0x8000);
	PHY_WRITE(sc, 27, 0xB800);

	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0040);

	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x9100);
	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0001);

	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0290);
	PHY_WRITE(sc, 27, 0xA012);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xA014);
	PHY_WRITE(sc, 28, 0x2C03);
	PHY_WRITE(sc, 28, 0x2C07);
	PHY_WRITE(sc, 28, 0x2C0B);
	PHY_WRITE(sc, 28, 0x6054);
	PHY_WRITE(sc, 28, 0xA701);
	PHY_WRITE(sc, 28, 0xD500);
	PHY_WRITE(sc, 28, 0x2108);
	PHY_WRITE(sc, 28, 0x4054);
	PHY_WRITE(sc, 28, 0x8701);
	PHY_WRITE(sc, 28, 0xA74A);
	PHY_WRITE(sc, 28, 0x20DE);
	PHY_WRITE(sc, 28, 0xD700);
	PHY_WRITE(sc, 28, 0x880F);
	PHY_WRITE(sc, 28, 0x262D);
	PHY_WRITE(sc, 27, 0xA01A);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xA004);
	PHY_WRITE(sc, 28, 0x062C);
	PHY_WRITE(sc, 27, 0xA002);
	PHY_WRITE(sc, 28, 0x00DD);
	PHY_WRITE(sc, 27, 0xA000);
	PHY_WRITE(sc, 28, 0x7107);
	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0210);

	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB800);
	timer = 2000; // set a 2ms timer
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0000);
	// End //

	return SUCCESS;
}
s16 RTL9010Ax_Initial_with_NWAY_TC10_Configuration(struct mii_softc *sc)
{
	u32 mdio_data = 0;
	u32 timer = 2000; // set a 2ms timer

	// PHY Parameter Start //
	PHY_WRITE(sc, 31, 0x0A54);
	PHY_WRITE(sc, 21, 0xFA06);
	PHY_WRITE(sc, 31, 0x0BC4);
	PHY_WRITE(sc, 21, 0x16FE);

	PHY_WRITE(sc, 27, 0x8585);
	PHY_WRITE(sc, 28, 0x0803);
	PHY_WRITE(sc, 31, 0x0A4E);
	PHY_WRITE(sc, 19, 0x0002);

	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0010);
	PHY_WRITE(sc, 27, 0xB830);
	PHY_WRITE(sc, 28, 0x8000);
	PHY_WRITE(sc, 27, 0xB800);
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0040);

	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x9100);
	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0001);

	PHY_WRITE(sc, 27, 0x8614);
	PHY_WRITE(sc, 28, 0xaf86);
	PHY_WRITE(sc, 28, 0x20af);
	PHY_WRITE(sc, 28, 0x86b0);
	PHY_WRITE(sc, 28, 0xaf86);
	PHY_WRITE(sc, 28, 0xc9af);
	PHY_WRITE(sc, 28, 0x86c9);
	PHY_WRITE(sc, 28, 0xe0a4);
	PHY_WRITE(sc, 28, 0x2ce1);
	PHY_WRITE(sc, 28, 0xa42d);
	PHY_WRITE(sc, 28, 0xf62e);
	PHY_WRITE(sc, 28, 0xe4a4);
	PHY_WRITE(sc, 28, 0x2ce5);
	PHY_WRITE(sc, 28, 0xa42d);
	PHY_WRITE(sc, 28, 0xef13);
	PHY_WRITE(sc, 28, 0x3901);
	PHY_WRITE(sc, 28, 0x9e09);
	PHY_WRITE(sc, 28, 0xef13);
	PHY_WRITE(sc, 28, 0x3906);
	PHY_WRITE(sc, 28, 0x9e39);
	PHY_WRITE(sc, 28, 0xaf0c);
	PHY_WRITE(sc, 28, 0x9002);
	PHY_WRITE(sc, 28, 0x86c9);
	PHY_WRITE(sc, 28, 0xe0a4);
	PHY_WRITE(sc, 28, 0x2ce1);
	PHY_WRITE(sc, 28, 0xa42d);
	PHY_WRITE(sc, 28, 0xf72e);
	PHY_WRITE(sc, 28, 0xe4a4);
	PHY_WRITE(sc, 28, 0x2ce5);
	PHY_WRITE(sc, 28, 0xa42d);
	PHY_WRITE(sc, 28, 0xe0a5);
	PHY_WRITE(sc, 28, 0xcce1);
	PHY_WRITE(sc, 28, 0xa5cd);
	PHY_WRITE(sc, 28, 0xac2c);
	PHY_WRITE(sc, 28, 0x0ce0);
	PHY_WRITE(sc, 28, 0xa46e);
	PHY_WRITE(sc, 28, 0xe1a4);
	PHY_WRITE(sc, 28, 0x6f59);
	PHY_WRITE(sc, 28, 0x389e);
	PHY_WRITE(sc, 28, 0x44ae);
	PHY_WRITE(sc, 28, 0xebe0);
	PHY_WRITE(sc, 28, 0xa46c);
	PHY_WRITE(sc, 28, 0xe1a4);
	PHY_WRITE(sc, 28, 0x6df7);
	PHY_WRITE(sc, 28, 0x23e4);
	PHY_WRITE(sc, 28, 0xa46c);
	PHY_WRITE(sc, 28, 0xe5a4);
	PHY_WRITE(sc, 28, 0x6dae);
	PHY_WRITE(sc, 28, 0x1102);
	PHY_WRITE(sc, 28, 0x86c9);
	PHY_WRITE(sc, 28, 0xe0a4);
	PHY_WRITE(sc, 28, 0x2ce1);
	PHY_WRITE(sc, 28, 0xa42d);
	PHY_WRITE(sc, 28, 0xf72e);
	PHY_WRITE(sc, 28, 0xe4a4);
	PHY_WRITE(sc, 28, 0x2ce5);
	PHY_WRITE(sc, 28, 0xa42d);
	PHY_WRITE(sc, 28, 0xeea4);
	PHY_WRITE(sc, 28, 0x9420);
	PHY_WRITE(sc, 28, 0xeea4);
	PHY_WRITE(sc, 28, 0x9507);
	PHY_WRITE(sc, 28, 0xe0a4);
	PHY_WRITE(sc, 28, 0x6ee1);
	PHY_WRITE(sc, 28, 0xa46f);
	PHY_WRITE(sc, 28, 0x5938);
	PHY_WRITE(sc, 28, 0x9e0f);
	PHY_WRITE(sc, 28, 0x3938);
	PHY_WRITE(sc, 28, 0x9ff2);
	PHY_WRITE(sc, 28, 0xeedd);
	PHY_WRITE(sc, 28, 0x0006);
	PHY_WRITE(sc, 28, 0xeedd);
	PHY_WRITE(sc, 28, 0x01d4);
	PHY_WRITE(sc, 28, 0xaf0d);
	PHY_WRITE(sc, 28, 0x78ee);
	PHY_WRITE(sc, 28, 0xa494);
	PHY_WRITE(sc, 28, 0x20ee);
	PHY_WRITE(sc, 28, 0xa495);
	PHY_WRITE(sc, 28, 0xfaaf);
	PHY_WRITE(sc, 28, 0x0cbd);
	PHY_WRITE(sc, 28, 0xeea4);
	PHY_WRITE(sc, 28, 0x9420);
	PHY_WRITE(sc, 28, 0xeea4);
	PHY_WRITE(sc, 28, 0x95fa);
	PHY_WRITE(sc, 28, 0xe0a4);
	PHY_WRITE(sc, 28, 0x2ce1);
	PHY_WRITE(sc, 28, 0xa42d);
	PHY_WRITE(sc, 28, 0xf62e);
	PHY_WRITE(sc, 28, 0xe4a4);
	PHY_WRITE(sc, 28, 0x2ce5);
	PHY_WRITE(sc, 28, 0xa42d);
	PHY_WRITE(sc, 28, 0xaf0d);
	PHY_WRITE(sc, 28, 0x66f8);
	PHY_WRITE(sc, 28, 0xf9fa);
	PHY_WRITE(sc, 28, 0xef69);
	PHY_WRITE(sc, 28, 0xe0a6);
	PHY_WRITE(sc, 28, 0x1ee1);
	PHY_WRITE(sc, 28, 0xa61f);
	PHY_WRITE(sc, 28, 0x591f);
	PHY_WRITE(sc, 28, 0xef31);
	PHY_WRITE(sc, 28, 0x390f);
	PHY_WRITE(sc, 28, 0xaaf2);
	PHY_WRITE(sc, 28, 0xef13);
	PHY_WRITE(sc, 28, 0x3919);
	PHY_WRITE(sc, 28, 0xabec);
	PHY_WRITE(sc, 28, 0xeea5);
	PHY_WRITE(sc, 28, 0xce00);
	PHY_WRITE(sc, 28, 0xeea5);
	PHY_WRITE(sc, 28, 0xcf01);
	PHY_WRITE(sc, 28, 0xe0a6);
	PHY_WRITE(sc, 28, 0x1ee1);
	PHY_WRITE(sc, 28, 0xa61f);
	PHY_WRITE(sc, 28, 0x591f);
	PHY_WRITE(sc, 28, 0x390e);
	PHY_WRITE(sc, 28, 0x9ff4);
	PHY_WRITE(sc, 28, 0xeea5);
	PHY_WRITE(sc, 28, 0xce00);
	PHY_WRITE(sc, 28, 0xeea5);
	PHY_WRITE(sc, 28, 0xcf00);
	PHY_WRITE(sc, 28, 0xef96);
	PHY_WRITE(sc, 28, 0xfefd);
	PHY_WRITE(sc, 28, 0xfc04);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xb818);
	PHY_WRITE(sc, 28, 0x0c86);
	PHY_WRITE(sc, 27, 0xb81a);
	PHY_WRITE(sc, 28, 0x0cc6);
	PHY_WRITE(sc, 27, 0xb81c);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xb81e);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xb832);
	PHY_WRITE(sc, 28, 0x0003);

	PHY_WRITE(sc, 27, 0xb820);
	PHY_WRITE(sc, 28, 0x0290);
	PHY_WRITE(sc, 27, 0xa012);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xa014);
	PHY_WRITE(sc, 28, 0x2c06);
	PHY_WRITE(sc, 28, 0x2c09);
	PHY_WRITE(sc, 28, 0x2c39);
	PHY_WRITE(sc, 28, 0x2c51);
	PHY_WRITE(sc, 28, 0x2c5f);
	PHY_WRITE(sc, 28, 0x2c63);
	PHY_WRITE(sc, 28, 0xd700);
	PHY_WRITE(sc, 28, 0x880f);
	PHY_WRITE(sc, 28, 0x262d);
	PHY_WRITE(sc, 28, 0xd300);
	PHY_WRITE(sc, 28, 0xa904);
	PHY_WRITE(sc, 28, 0xa908);
	PHY_WRITE(sc, 28, 0xd04c);
	PHY_WRITE(sc, 28, 0xd188);
	PHY_WRITE(sc, 28, 0x41ac);
	PHY_WRITE(sc, 28, 0xd079);
	PHY_WRITE(sc, 28, 0x4002);
	PHY_WRITE(sc, 28, 0xd191);
	PHY_WRITE(sc, 28, 0xd700);
	PHY_WRITE(sc, 28, 0x31df);
	PHY_WRITE(sc, 28, 0x7651);
	PHY_WRITE(sc, 28, 0xd701);
	PHY_WRITE(sc, 28, 0x6446);
	PHY_WRITE(sc, 28, 0x5f79);
	PHY_WRITE(sc, 28, 0x6158);
	PHY_WRITE(sc, 28, 0x4001);
	PHY_WRITE(sc, 28, 0x2c0f);
	PHY_WRITE(sc, 28, 0xd700);
	PHY_WRITE(sc, 28, 0x31df);
	PHY_WRITE(sc, 28, 0x7651);
	PHY_WRITE(sc, 28, 0x6098);
	PHY_WRITE(sc, 28, 0xd701);
	PHY_WRITE(sc, 28, 0x4302);
	PHY_WRITE(sc, 28, 0x2c1b);
	PHY_WRITE(sc, 28, 0xa101);
	PHY_WRITE(sc, 28, 0xd0ea);
	PHY_WRITE(sc, 28, 0xd182);
	PHY_WRITE(sc, 28, 0xc000);
	PHY_WRITE(sc, 28, 0xc4c0);
	PHY_WRITE(sc, 28, 0xac80);
	PHY_WRITE(sc, 28, 0x16ef);
	PHY_WRITE(sc, 28, 0xa02f);
	PHY_WRITE(sc, 28, 0xa301);
	PHY_WRITE(sc, 28, 0xe027);
	PHY_WRITE(sc, 28, 0x0221);
	PHY_WRITE(sc, 28, 0x164a);
	PHY_WRITE(sc, 28, 0x5ff8);
	PHY_WRITE(sc, 28, 0x8107);
	PHY_WRITE(sc, 28, 0xd07a);
	PHY_WRITE(sc, 28, 0xd185);
	PHY_WRITE(sc, 28, 0x164a);
	PHY_WRITE(sc, 28, 0x5ff8);
	PHY_WRITE(sc, 28, 0xc000);
	PHY_WRITE(sc, 28, 0x8267);
	PHY_WRITE(sc, 28, 0x8301);
	PHY_WRITE(sc, 28, 0x22ae);
	PHY_WRITE(sc, 28, 0x22ef);
	PHY_WRITE(sc, 28, 0xe038);
	PHY_WRITE(sc, 28, 0x0c08);
	PHY_WRITE(sc, 28, 0xce04);
	PHY_WRITE(sc, 28, 0xcf02);
	PHY_WRITE(sc, 28, 0xcf01);
	PHY_WRITE(sc, 28, 0xd704);
	PHY_WRITE(sc, 28, 0x420b);
	PHY_WRITE(sc, 28, 0xd70c);
	PHY_WRITE(sc, 28, 0x5fa6);
	PHY_WRITE(sc, 28, 0x1653);
	PHY_WRITE(sc, 28, 0xd0b7);
	PHY_WRITE(sc, 28, 0xd1c3);
	PHY_WRITE(sc, 28, 0xd700);
	PHY_WRITE(sc, 28, 0x33f8);
	PHY_WRITE(sc, 28, 0x1c85);
	PHY_WRITE(sc, 28, 0x63eb);
	PHY_WRITE(sc, 28, 0xd704);
	PHY_WRITE(sc, 28, 0x40ab);
	PHY_WRITE(sc, 28, 0x3149);
	PHY_WRITE(sc, 28, 0x7c4e);
	PHY_WRITE(sc, 28, 0x2c45);
	PHY_WRITE(sc, 28, 0x5ef9);
	PHY_WRITE(sc, 28, 0xa101);
	PHY_WRITE(sc, 28, 0x2c85);
	PHY_WRITE(sc, 28, 0xe038);
	PHY_WRITE(sc, 28, 0x0c30);
	PHY_WRITE(sc, 28, 0xce04);
	PHY_WRITE(sc, 28, 0xcf02);
	PHY_WRITE(sc, 28, 0xcf01);
	PHY_WRITE(sc, 28, 0xd70c);
	PHY_WRITE(sc, 28, 0xd704);
	PHY_WRITE(sc, 28, 0x5eeb);
	PHY_WRITE(sc, 28, 0xd70c);
	PHY_WRITE(sc, 28, 0x5fa6);
	PHY_WRITE(sc, 28, 0x1653);
	PHY_WRITE(sc, 28, 0xd0b7);
	PHY_WRITE(sc, 28, 0xd1c3);
	PHY_WRITE(sc, 28, 0x2c67);
	PHY_WRITE(sc, 28, 0x6054);
	PHY_WRITE(sc, 28, 0xa701);
	PHY_WRITE(sc, 28, 0xd500);
	PHY_WRITE(sc, 28, 0x2108);
	PHY_WRITE(sc, 28, 0x4054);
	PHY_WRITE(sc, 28, 0x8701);
	PHY_WRITE(sc, 28, 0xa74a);
	PHY_WRITE(sc, 28, 0x20de);
	PHY_WRITE(sc, 28, 0xd704);
	PHY_WRITE(sc, 28, 0x33f8);
	PHY_WRITE(sc, 28, 0x1c85);
	PHY_WRITE(sc, 28, 0x605c);
	PHY_WRITE(sc, 28, 0x7fab);
	PHY_WRITE(sc, 28, 0xd0bb);
	PHY_WRITE(sc, 28, 0xa101);
	PHY_WRITE(sc, 28, 0xd1b0);
	PHY_WRITE(sc, 28, 0xd002);
	PHY_WRITE(sc, 28, 0xd1c0);
	PHY_WRITE(sc, 28, 0xd704);
	PHY_WRITE(sc, 28, 0x317b);
	PHY_WRITE(sc, 28, 0x0c7d);
	PHY_WRITE(sc, 28, 0x317c);
	PHY_WRITE(sc, 28, 0x3c77);
	PHY_WRITE(sc, 28, 0x2c72);
	PHY_WRITE(sc, 28, 0xe038);
	PHY_WRITE(sc, 28, 0x0c38);
	PHY_WRITE(sc, 28, 0xd705);
	PHY_WRITE(sc, 28, 0x4002);
	PHY_WRITE(sc, 28, 0x1658);
	PHY_WRITE(sc, 28, 0x2872);
	PHY_WRITE(sc, 28, 0x8101);
	PHY_WRITE(sc, 28, 0xd07a);
	PHY_WRITE(sc, 28, 0xd1b1);
	PHY_WRITE(sc, 28, 0xd704);
	PHY_WRITE(sc, 28, 0x33fb);
	PHY_WRITE(sc, 28, 0x1c85);
	PHY_WRITE(sc, 28, 0x5e8b);
	PHY_WRITE(sc, 28, 0x2c81);
	PHY_WRITE(sc, 28, 0x8c38);
	PHY_WRITE(sc, 28, 0xd503);
	PHY_WRITE(sc, 28, 0xa304);
	PHY_WRITE(sc, 28, 0xa260);
	PHY_WRITE(sc, 28, 0xd500);
	PHY_WRITE(sc, 28, 0xd705);
	PHY_WRITE(sc, 28, 0x4002);
	PHY_WRITE(sc, 28, 0x1658);
	PHY_WRITE(sc, 28, 0x2886);
	PHY_WRITE(sc, 27, 0xa01a);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xa00a);
	PHY_WRITE(sc, 28, 0x00dd);
	PHY_WRITE(sc, 27, 0xa008);
	PHY_WRITE(sc, 28, 0x0107);
	PHY_WRITE(sc, 27, 0xa006);
	PHY_WRITE(sc, 28, 0x0849);
	PHY_WRITE(sc, 27, 0xa004);
	PHY_WRITE(sc, 28, 0x081b);
	PHY_WRITE(sc, 27, 0xa002);
	PHY_WRITE(sc, 28, 0x32ee);
	PHY_WRITE(sc, 27, 0xa000);
	PHY_WRITE(sc, 28, 0xf62c);
	PHY_WRITE(sc, 27, 0xb820);
	PHY_WRITE(sc, 28, 0x0210);
	PHY_WRITE(sc, 27, 0xa598);
	PHY_WRITE(sc, 28, 0x0002);
	PHY_WRITE(sc, 27, 0x8585);
	PHY_WRITE(sc, 28, 0x0803);

	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB800);
	timer = 2000; // set a 2ms timer
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0000);
	// End //

	return SUCCESS;
}
s16 RTL9010Ax_Initial_with_SGMII_Configuration(struct mii_softc *sc)
{ // Refer to Errata_List_v1.0.pdf, Erratum#2
	u32 mdio_data = 0;
	u32 timer = 2000; // set a 2ms timer

	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0010);
	PHY_WRITE(sc, 27, 0xB830);
	PHY_WRITE(sc, 28, 0x8000);
	PHY_WRITE(sc, 27, 0xB800);
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0040);

	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x9100);
	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0001);

	PHY_WRITE(sc, 27, 0x8614);
	PHY_WRITE(sc, 28, 0xAF86);
	PHY_WRITE(sc, 28, 0x20AF);
	PHY_WRITE(sc, 28, 0x862A);
	PHY_WRITE(sc, 28, 0xAF86);
	PHY_WRITE(sc, 28, 0x2AAF);
	PHY_WRITE(sc, 28, 0x862A);
	PHY_WRITE(sc, 28, 0xEE82);
	PHY_WRITE(sc, 28, 0xF600);
	PHY_WRITE(sc, 28, 0x0286);
	PHY_WRITE(sc, 28, 0x2AAF);
	PHY_WRITE(sc, 28, 0x096B);
	PHY_WRITE(sc, 28, 0xF8F9);
	PHY_WRITE(sc, 28, 0xEF59);
	PHY_WRITE(sc, 28, 0xF9FA);
	PHY_WRITE(sc, 28, 0xFBBF);
	PHY_WRITE(sc, 28, 0x8768);
	PHY_WRITE(sc, 28, 0x023C);
	PHY_WRITE(sc, 28, 0x5F00);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 28, 0xAD28);
	PHY_WRITE(sc, 28, 0x1AAE);
	PHY_WRITE(sc, 28, 0x03AF);
	PHY_WRITE(sc, 28, 0x86E4);
	PHY_WRITE(sc, 28, 0xE187);
	PHY_WRITE(sc, 28, 0x6BD0);
	PHY_WRITE(sc, 28, 0x001B);
	PHY_WRITE(sc, 28, 0x019E);
	PHY_WRITE(sc, 28, 0x13D0);
	PHY_WRITE(sc, 28, 0x011B);
	PHY_WRITE(sc, 28, 0x019E);
	PHY_WRITE(sc, 28, 0x34D0);
	PHY_WRITE(sc, 28, 0x021B);
	PHY_WRITE(sc, 28, 0x019E);
	PHY_WRITE(sc, 28, 0xE8EE);
	PHY_WRITE(sc, 28, 0x876B);
	PHY_WRITE(sc, 28, 0x00AF);
	PHY_WRITE(sc, 28, 0x8748);
	PHY_WRITE(sc, 28, 0xBF87);
	PHY_WRITE(sc, 28, 0x5002);
	PHY_WRITE(sc, 28, 0x3C5F);
	PHY_WRITE(sc, 28, 0xAC28);
	PHY_WRITE(sc, 28, 0x03AF);
	PHY_WRITE(sc, 28, 0x8748);
	PHY_WRITE(sc, 28, 0xBF87);
	PHY_WRITE(sc, 28, 0x5302);
	PHY_WRITE(sc, 28, 0x43BB);
	PHY_WRITE(sc, 28, 0x0243);
	PHY_WRITE(sc, 28, 0xC3EE);
	PHY_WRITE(sc, 28, 0x876B);
	PHY_WRITE(sc, 28, 0x0102);
	PHY_WRITE(sc, 28, 0x42E7);
	PHY_WRITE(sc, 28, 0xEF47);
	PHY_WRITE(sc, 28, 0xE487);
	PHY_WRITE(sc, 28, 0x6CE5);
	PHY_WRITE(sc, 28, 0x876D);
	PHY_WRITE(sc, 28, 0xAF87);
	PHY_WRITE(sc, 28, 0x48BF);
	PHY_WRITE(sc, 28, 0x8756);
	PHY_WRITE(sc, 28, 0x023C);
	PHY_WRITE(sc, 28, 0x5FAC);
	PHY_WRITE(sc, 28, 0x281A);
	PHY_WRITE(sc, 28, 0xE087);
	PHY_WRITE(sc, 28, 0x6CE1);
	PHY_WRITE(sc, 28, 0x876D);
	PHY_WRITE(sc, 28, 0xEF64);
	PHY_WRITE(sc, 28, 0xE087);
	PHY_WRITE(sc, 28, 0x6EE1);
	PHY_WRITE(sc, 28, 0x876F);
	PHY_WRITE(sc, 28, 0xEF74);
	PHY_WRITE(sc, 28, 0x0243);
	PHY_WRITE(sc, 28, 0x02AC);
	PHY_WRITE(sc, 28, 0x5035);
	PHY_WRITE(sc, 28, 0x00AF);
	PHY_WRITE(sc, 28, 0x8748);
	PHY_WRITE(sc, 28, 0xBF87);
	PHY_WRITE(sc, 28, 0x5902);
	PHY_WRITE(sc, 28, 0x43BB);
	PHY_WRITE(sc, 28, 0x0243);
	PHY_WRITE(sc, 28, 0xC3EE);
	PHY_WRITE(sc, 28, 0x876B);
	PHY_WRITE(sc, 28, 0x02BF);
	PHY_WRITE(sc, 28, 0x8765);
	PHY_WRITE(sc, 28, 0x0243);
	PHY_WRITE(sc, 28, 0xBBBF);
	PHY_WRITE(sc, 28, 0x875C);
	PHY_WRITE(sc, 28, 0x0243);
	PHY_WRITE(sc, 28, 0xBBBF);
	PHY_WRITE(sc, 28, 0x8762);
	PHY_WRITE(sc, 28, 0x0243);
	PHY_WRITE(sc, 28, 0xBBEE);
	PHY_WRITE(sc, 28, 0x8774);
	PHY_WRITE(sc, 28, 0x0002);
	PHY_WRITE(sc, 28, 0x42E7);
	PHY_WRITE(sc, 28, 0xEF47);
	PHY_WRITE(sc, 28, 0xE487);
	PHY_WRITE(sc, 28, 0x70E5);
	PHY_WRITE(sc, 28, 0x8771);
	PHY_WRITE(sc, 28, 0xAF87);
	PHY_WRITE(sc, 28, 0x48EE);
	PHY_WRITE(sc, 28, 0x876B);
	PHY_WRITE(sc, 28, 0x00EE);
	PHY_WRITE(sc, 28, 0x8775);
	PHY_WRITE(sc, 28, 0x01AF);
	PHY_WRITE(sc, 28, 0x8748);
	PHY_WRITE(sc, 28, 0xE087);
	PHY_WRITE(sc, 28, 0x70E1);
	PHY_WRITE(sc, 28, 0x8771);
	PHY_WRITE(sc, 28, 0xEF64);
	PHY_WRITE(sc, 28, 0xE087);
	PHY_WRITE(sc, 28, 0x72E1);
	PHY_WRITE(sc, 28, 0x8773);
	PHY_WRITE(sc, 28, 0xEF74);
	PHY_WRITE(sc, 28, 0x0243);
	PHY_WRITE(sc, 28, 0x02AD);
	PHY_WRITE(sc, 28, 0x504E);
	PHY_WRITE(sc, 28, 0xBF87);
	PHY_WRITE(sc, 28, 0x5C02);
	PHY_WRITE(sc, 28, 0x3C5F);
	PHY_WRITE(sc, 28, 0x3C00);
	PHY_WRITE(sc, 28, 0x009F);
	PHY_WRITE(sc, 28, 0x0DBF);
	PHY_WRITE(sc, 28, 0x875F);
	PHY_WRITE(sc, 28, 0x023C);
	PHY_WRITE(sc, 28, 0x5F3C);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 28, 0x9F02);
	PHY_WRITE(sc, 28, 0xAE27);
	PHY_WRITE(sc, 28, 0xBF87);
	PHY_WRITE(sc, 28, 0x6502);
	PHY_WRITE(sc, 28, 0x43BB);
	PHY_WRITE(sc, 28, 0xBF87);
	PHY_WRITE(sc, 28, 0x5C02);
	PHY_WRITE(sc, 28, 0x43BB);
	PHY_WRITE(sc, 28, 0xBF87);
	PHY_WRITE(sc, 28, 0x6202);
	PHY_WRITE(sc, 28, 0x43BB);
	PHY_WRITE(sc, 28, 0xE187);
	PHY_WRITE(sc, 28, 0x7411);
	PHY_WRITE(sc, 28, 0xE587);
	PHY_WRITE(sc, 28, 0x7439);
	PHY_WRITE(sc, 28, 0x03AA);
	PHY_WRITE(sc, 28, 0x19EE);
	PHY_WRITE(sc, 28, 0x876B);
	PHY_WRITE(sc, 28, 0x00EE);
	PHY_WRITE(sc, 28, 0x8776);
	PHY_WRITE(sc, 28, 0x01AE);
	PHY_WRITE(sc, 28, 0x0F02);
	PHY_WRITE(sc, 28, 0x42E7);
	PHY_WRITE(sc, 28, 0xEF47);
	PHY_WRITE(sc, 28, 0xE487);
	PHY_WRITE(sc, 28, 0x70E5);
	PHY_WRITE(sc, 28, 0x8771);
	PHY_WRITE(sc, 28, 0xEE87);
	PHY_WRITE(sc, 28, 0x7400);
	PHY_WRITE(sc, 28, 0xFFFE);
	PHY_WRITE(sc, 28, 0xFDEF);
	PHY_WRITE(sc, 28, 0x95FD);
	PHY_WRITE(sc, 28, 0xFC04);
	PHY_WRITE(sc, 28, 0xEECF);
	PHY_WRITE(sc, 28, 0x0411);
	PHY_WRITE(sc, 28, 0xCC00);
	PHY_WRITE(sc, 28, 0x00CC);
	PHY_WRITE(sc, 28, 0x7A00);
	PHY_WRITE(sc, 28, 0xD04A);
	PHY_WRITE(sc, 28, 0xF0CC);
	PHY_WRITE(sc, 28, 0x40F8);
	PHY_WRITE(sc, 28, 0xCC42);
	PHY_WRITE(sc, 28, 0xF0CC);
	PHY_WRITE(sc, 28, 0x4420);
	PHY_WRITE(sc, 28, 0xCC70);
	PHY_WRITE(sc, 28, 0x11CE);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 28, 0x003C);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 28, 0x003C);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB818);
	PHY_WRITE(sc, 28, 0x0967);
	PHY_WRITE(sc, 27, 0xB81A);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB81C);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB81E);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB832);
	PHY_WRITE(sc, 28, 0x0001);

	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB800);
	timer = 2000; // set a 2ms timer
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0000);
	// End //

	return SUCCESS;
}
s16 RTL9010Ax_Initial_with_NWAY_TC10_SGMII_Configuration(struct mii_softc *sc)
{ // Refer to Errata_List_v1.0.pdf, Erratum#3
	u32 mdio_data = 0;
	u32 timer = 2000; // set a 2ms timer

	// PHY Parameter Start //
	PHY_WRITE(sc, 31, 0x0A54);
	PHY_WRITE(sc, 21, 0xFA06);
	PHY_WRITE(sc, 31, 0x0BC4);
	PHY_WRITE(sc, 21, 0x16FE);

	PHY_WRITE(sc, 27, 0x8585);
	PHY_WRITE(sc, 28, 0x0803);
	PHY_WRITE(sc, 31, 0x0A4E);
	PHY_WRITE(sc, 19, 0x0002);

	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0010);
	PHY_WRITE(sc, 27, 0xB830);
	PHY_WRITE(sc, 28, 0x8000);
	PHY_WRITE(sc, 27, 0xB800);
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0040);

	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x9100);
	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0001);

	PHY_WRITE(sc, 27, 0x8614);
	PHY_WRITE(sc, 28, 0xAF86);
	PHY_WRITE(sc, 28, 0x20AF);
	PHY_WRITE(sc, 28, 0x86B0);
	PHY_WRITE(sc, 28, 0xAF86);
	PHY_WRITE(sc, 28, 0xC9AF);
	PHY_WRITE(sc, 28, 0x86D3);
	PHY_WRITE(sc, 28, 0xE0A4);
	PHY_WRITE(sc, 28, 0x2CE1);
	PHY_WRITE(sc, 28, 0xA42D);
	PHY_WRITE(sc, 28, 0xF62E);
	PHY_WRITE(sc, 28, 0xE4A4);
	PHY_WRITE(sc, 28, 0x2CE5);
	PHY_WRITE(sc, 28, 0xA42D);
	PHY_WRITE(sc, 28, 0xEF13);
	PHY_WRITE(sc, 28, 0x3901);
	PHY_WRITE(sc, 28, 0x9E09);
	PHY_WRITE(sc, 28, 0xEF13);
	PHY_WRITE(sc, 28, 0x3906);
	PHY_WRITE(sc, 28, 0x9E39);
	PHY_WRITE(sc, 28, 0xAF0C);
	PHY_WRITE(sc, 28, 0x9002);
	PHY_WRITE(sc, 28, 0x83FE);
	PHY_WRITE(sc, 28, 0xE0A4);
	PHY_WRITE(sc, 28, 0x2CE1);
	PHY_WRITE(sc, 28, 0xA42D);
	PHY_WRITE(sc, 28, 0xF72E);
	PHY_WRITE(sc, 28, 0xE4A4);
	PHY_WRITE(sc, 28, 0x2CE5);
	PHY_WRITE(sc, 28, 0xA42D);
	PHY_WRITE(sc, 28, 0xE0A5);
	PHY_WRITE(sc, 28, 0xCCE1);
	PHY_WRITE(sc, 28, 0xA5CD);
	PHY_WRITE(sc, 28, 0xAC2C);
	PHY_WRITE(sc, 28, 0x0CE0);
	PHY_WRITE(sc, 28, 0xA46E);
	PHY_WRITE(sc, 28, 0xE1A4);
	PHY_WRITE(sc, 28, 0x6F59);
	PHY_WRITE(sc, 28, 0x389E);
	PHY_WRITE(sc, 28, 0x44AE);
	PHY_WRITE(sc, 28, 0xEBE0);
	PHY_WRITE(sc, 28, 0xA46C);
	PHY_WRITE(sc, 28, 0xE1A4);
	PHY_WRITE(sc, 28, 0x6DF7);
	PHY_WRITE(sc, 28, 0x23E4);
	PHY_WRITE(sc, 28, 0xA46C);
	PHY_WRITE(sc, 28, 0xE5A4);
	PHY_WRITE(sc, 28, 0x6DAE);
	PHY_WRITE(sc, 28, 0x1102);
	PHY_WRITE(sc, 28, 0x83FE);
	PHY_WRITE(sc, 28, 0xE0A4);
	PHY_WRITE(sc, 28, 0x2CE1);
	PHY_WRITE(sc, 28, 0xA42D);
	PHY_WRITE(sc, 28, 0xF72E);
	PHY_WRITE(sc, 28, 0xE4A4);
	PHY_WRITE(sc, 28, 0x2CE5);
	PHY_WRITE(sc, 28, 0xA42D);
	PHY_WRITE(sc, 28, 0xEEA4);
	PHY_WRITE(sc, 28, 0x9420);
	PHY_WRITE(sc, 28, 0xEEA4);
	PHY_WRITE(sc, 28, 0x9507);
	PHY_WRITE(sc, 28, 0xE0A4);
	PHY_WRITE(sc, 28, 0x6EE1);
	PHY_WRITE(sc, 28, 0xA46F);
	PHY_WRITE(sc, 28, 0x5938);
	PHY_WRITE(sc, 28, 0x9E0F);
	PHY_WRITE(sc, 28, 0x3938);
	PHY_WRITE(sc, 28, 0x9FF2);
	PHY_WRITE(sc, 28, 0xEEDD);
	PHY_WRITE(sc, 28, 0x0006);
	PHY_WRITE(sc, 28, 0xEEDD);
	PHY_WRITE(sc, 28, 0x01D4);
	PHY_WRITE(sc, 28, 0xAF0D);
	PHY_WRITE(sc, 28, 0x78EE);
	PHY_WRITE(sc, 28, 0xA494);
	PHY_WRITE(sc, 28, 0x20EE);
	PHY_WRITE(sc, 28, 0xA495);
	PHY_WRITE(sc, 28, 0xFAAF);
	PHY_WRITE(sc, 28, 0x0CBD);
	PHY_WRITE(sc, 28, 0xEEA4);
	PHY_WRITE(sc, 28, 0x9420);
	PHY_WRITE(sc, 28, 0xEEA4);
	PHY_WRITE(sc, 28, 0x95FA);
	PHY_WRITE(sc, 28, 0xE0A4);
	PHY_WRITE(sc, 28, 0x2CE1);
	PHY_WRITE(sc, 28, 0xA42D);
	PHY_WRITE(sc, 28, 0xF62E);
	PHY_WRITE(sc, 28, 0xE4A4);
	PHY_WRITE(sc, 28, 0x2CE5);
	PHY_WRITE(sc, 28, 0xA42D);
	PHY_WRITE(sc, 28, 0xAF0D);
	PHY_WRITE(sc, 28, 0x66EE);
	PHY_WRITE(sc, 28, 0x82F6);
	PHY_WRITE(sc, 28, 0x0002);
	PHY_WRITE(sc, 28, 0x86D3);
	PHY_WRITE(sc, 28, 0xAF09);
	PHY_WRITE(sc, 28, 0x6BF8);
	PHY_WRITE(sc, 28, 0xF9EF);
	PHY_WRITE(sc, 28, 0x59F9);
	PHY_WRITE(sc, 28, 0xFAFB);
	PHY_WRITE(sc, 28, 0xBF87);
	PHY_WRITE(sc, 28, 0xF102);
	PHY_WRITE(sc, 28, 0x3C5F);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 28, 0x00AD);
	PHY_WRITE(sc, 28, 0x281A);
	PHY_WRITE(sc, 28, 0xAE03);
	PHY_WRITE(sc, 28, 0xAF87);
	PHY_WRITE(sc, 28, 0x6DE1);
	PHY_WRITE(sc, 28, 0x87F4);
	PHY_WRITE(sc, 28, 0xD000);
	PHY_WRITE(sc, 28, 0x1B01);
	PHY_WRITE(sc, 28, 0x9E13);
	PHY_WRITE(sc, 28, 0xD001);
	PHY_WRITE(sc, 28, 0x1B01);
	PHY_WRITE(sc, 28, 0x9E34);
	PHY_WRITE(sc, 28, 0xD002);
	PHY_WRITE(sc, 28, 0x1B01);
	PHY_WRITE(sc, 28, 0x9EE8);
	PHY_WRITE(sc, 28, 0xEE87);
	PHY_WRITE(sc, 28, 0xF400);
	PHY_WRITE(sc, 28, 0xAF87);
	PHY_WRITE(sc, 28, 0xD1BF);
	PHY_WRITE(sc, 28, 0x87D9);
	PHY_WRITE(sc, 28, 0x023C);
	PHY_WRITE(sc, 28, 0x5FAC);
	PHY_WRITE(sc, 28, 0x2803);
	PHY_WRITE(sc, 28, 0xAF87);
	PHY_WRITE(sc, 28, 0xD1BF);
	PHY_WRITE(sc, 28, 0x87DC);
	PHY_WRITE(sc, 28, 0x0243);
	PHY_WRITE(sc, 28, 0xBB02);
	PHY_WRITE(sc, 28, 0x43C3);
	PHY_WRITE(sc, 28, 0xEE87);
	PHY_WRITE(sc, 28, 0xF401);
	PHY_WRITE(sc, 28, 0x0242);
	PHY_WRITE(sc, 28, 0xE7EF);
	PHY_WRITE(sc, 28, 0x47E4);
	PHY_WRITE(sc, 28, 0x87F5);
	PHY_WRITE(sc, 28, 0xE587);
	PHY_WRITE(sc, 28, 0xF6AF);
	PHY_WRITE(sc, 28, 0x87D1);
	PHY_WRITE(sc, 28, 0xBF87);
	PHY_WRITE(sc, 28, 0xDF02);
	PHY_WRITE(sc, 28, 0x3C5F);
	PHY_WRITE(sc, 28, 0xAC28);
	PHY_WRITE(sc, 28, 0x1AE0);
	PHY_WRITE(sc, 28, 0x87F5);
	PHY_WRITE(sc, 28, 0xE187);
	PHY_WRITE(sc, 28, 0xF6EF);
	PHY_WRITE(sc, 28, 0x64E0);
	PHY_WRITE(sc, 28, 0x87F7);
	PHY_WRITE(sc, 28, 0xE187);
	PHY_WRITE(sc, 28, 0xF8EF);
	PHY_WRITE(sc, 28, 0x7402);
	PHY_WRITE(sc, 28, 0x4302);
	PHY_WRITE(sc, 28, 0xAC50);
	PHY_WRITE(sc, 28, 0x1500);
	PHY_WRITE(sc, 28, 0xAF87);
	PHY_WRITE(sc, 28, 0xD102);
	PHY_WRITE(sc, 28, 0x8439);
	PHY_WRITE(sc, 28, 0x0242);
	PHY_WRITE(sc, 28, 0xE7EF);
	PHY_WRITE(sc, 28, 0x47E4);
	PHY_WRITE(sc, 28, 0x87F9);
	PHY_WRITE(sc, 28, 0xE587);
	PHY_WRITE(sc, 28, 0xFAAF);
	PHY_WRITE(sc, 28, 0x87D1);
	PHY_WRITE(sc, 28, 0xEE87);
	PHY_WRITE(sc, 28, 0xF400);
	PHY_WRITE(sc, 28, 0xEE87);
	PHY_WRITE(sc, 28, 0xFE01);
	PHY_WRITE(sc, 28, 0xAF87);
	PHY_WRITE(sc, 28, 0xD1E0);
	PHY_WRITE(sc, 28, 0x87F9);
	PHY_WRITE(sc, 28, 0xE187);
	PHY_WRITE(sc, 28, 0xFAEF);
	PHY_WRITE(sc, 28, 0x64E0);
	PHY_WRITE(sc, 28, 0x87FB);
	PHY_WRITE(sc, 28, 0xE187);
	PHY_WRITE(sc, 28, 0xFCEF);
	PHY_WRITE(sc, 28, 0x7402);
	PHY_WRITE(sc, 28, 0x4302);
	PHY_WRITE(sc, 28, 0xAD50);
	PHY_WRITE(sc, 28, 0x4EBF);
	PHY_WRITE(sc, 28, 0x87E5);
	PHY_WRITE(sc, 28, 0x023C);
	PHY_WRITE(sc, 28, 0x5F3C);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 28, 0x9F0D);
	PHY_WRITE(sc, 28, 0xBF87);
	PHY_WRITE(sc, 28, 0xE802);
	PHY_WRITE(sc, 28, 0x3C5F);
	PHY_WRITE(sc, 28, 0x3C00);
	PHY_WRITE(sc, 28, 0x009F);
	PHY_WRITE(sc, 28, 0x02AE);
	PHY_WRITE(sc, 28, 0x27BF);
	PHY_WRITE(sc, 28, 0x87EE);
	PHY_WRITE(sc, 28, 0x0243);
	PHY_WRITE(sc, 28, 0xBBBF);
	PHY_WRITE(sc, 28, 0x87E5);
	PHY_WRITE(sc, 28, 0x0243);
	PHY_WRITE(sc, 28, 0xBBBF);
	PHY_WRITE(sc, 28, 0x87EB);
	PHY_WRITE(sc, 28, 0x0243);
	PHY_WRITE(sc, 28, 0xBBE1);
	PHY_WRITE(sc, 28, 0x87FD);
	PHY_WRITE(sc, 28, 0x11E5);
	PHY_WRITE(sc, 28, 0x87FD);
	PHY_WRITE(sc, 28, 0x3903);
	PHY_WRITE(sc, 28, 0xAA19);
	PHY_WRITE(sc, 28, 0xEE87);
	PHY_WRITE(sc, 28, 0xF400);
	PHY_WRITE(sc, 28, 0xEE87);
	PHY_WRITE(sc, 28, 0xFF01);
	PHY_WRITE(sc, 28, 0xAE0F);
	PHY_WRITE(sc, 28, 0x0242);
	PHY_WRITE(sc, 28, 0xE7EF);
	PHY_WRITE(sc, 28, 0x47E4);
	PHY_WRITE(sc, 28, 0x87F9);
	PHY_WRITE(sc, 28, 0xE587);
	PHY_WRITE(sc, 28, 0xFAEE);
	PHY_WRITE(sc, 28, 0x87FD);
	PHY_WRITE(sc, 28, 0x00FF);
	PHY_WRITE(sc, 28, 0xFEFD);
	PHY_WRITE(sc, 28, 0xEF95);
	PHY_WRITE(sc, 28, 0xFDFC);
	PHY_WRITE(sc, 28, 0x04EE);
	PHY_WRITE(sc, 28, 0xCF04);
	PHY_WRITE(sc, 28, 0x11CC);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 28, 0xCC7A);
	PHY_WRITE(sc, 28, 0x00D0);
	PHY_WRITE(sc, 28, 0x4AF0);
	PHY_WRITE(sc, 28, 0xCC40);
	PHY_WRITE(sc, 28, 0xF8CC);
	PHY_WRITE(sc, 28, 0x42F0);
	PHY_WRITE(sc, 28, 0xCC44);
	PHY_WRITE(sc, 28, 0x20CC);
	PHY_WRITE(sc, 28, 0x7011);
	PHY_WRITE(sc, 28, 0xCE00);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 28, 0x3C00);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 28, 0x3C00);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0x83FE);
	PHY_WRITE(sc, 28, 0xF8F9);
	PHY_WRITE(sc, 28, 0xFAEF);
	PHY_WRITE(sc, 28, 0x69E0);
	PHY_WRITE(sc, 28, 0xA61E);
	PHY_WRITE(sc, 28, 0xE1A6);
	PHY_WRITE(sc, 28, 0x1F59);
	PHY_WRITE(sc, 28, 0x1FEF);
	PHY_WRITE(sc, 28, 0x3139);
	PHY_WRITE(sc, 28, 0x0FAA);
	PHY_WRITE(sc, 28, 0xF2EF);
	PHY_WRITE(sc, 28, 0x1339);
	PHY_WRITE(sc, 28, 0x19AB);
	PHY_WRITE(sc, 28, 0xECEE);
	PHY_WRITE(sc, 28, 0xA5CE);
	PHY_WRITE(sc, 28, 0x00EE);
	PHY_WRITE(sc, 28, 0xA5CF);
	PHY_WRITE(sc, 28, 0x01E0);
	PHY_WRITE(sc, 28, 0xA61E);
	PHY_WRITE(sc, 28, 0xE1A6);
	PHY_WRITE(sc, 28, 0x1F59);
	PHY_WRITE(sc, 28, 0x1F39);
	PHY_WRITE(sc, 28, 0x0E9F);
	PHY_WRITE(sc, 28, 0xF4EE);
	PHY_WRITE(sc, 28, 0xA5CE);
	PHY_WRITE(sc, 28, 0x00EE);
	PHY_WRITE(sc, 28, 0xA5CF);
	PHY_WRITE(sc, 28, 0x00EF);
	PHY_WRITE(sc, 28, 0x96FE);
	PHY_WRITE(sc, 28, 0xFDFC);
	PHY_WRITE(sc, 28, 0x04F8);
	PHY_WRITE(sc, 28, 0xF9FA);
	PHY_WRITE(sc, 28, 0xEF69);
	PHY_WRITE(sc, 28, 0xBF87);
	PHY_WRITE(sc, 28, 0xE202);
	PHY_WRITE(sc, 28, 0x43BB);
	PHY_WRITE(sc, 28, 0x0243);
	PHY_WRITE(sc, 28, 0xC3EE);
	PHY_WRITE(sc, 28, 0x87F4);
	PHY_WRITE(sc, 28, 0x02BF);
	PHY_WRITE(sc, 28, 0x87EE);
	PHY_WRITE(sc, 28, 0x0243);
	PHY_WRITE(sc, 28, 0xBBBF);
	PHY_WRITE(sc, 28, 0x87E5);
	PHY_WRITE(sc, 28, 0x0243);
	PHY_WRITE(sc, 28, 0xBBBF);
	PHY_WRITE(sc, 28, 0x87EB);
	PHY_WRITE(sc, 28, 0x0243);
	PHY_WRITE(sc, 28, 0xBBEE);
	PHY_WRITE(sc, 28, 0x87FD);
	PHY_WRITE(sc, 28, 0x00EF);
	PHY_WRITE(sc, 28, 0x96FE);
	PHY_WRITE(sc, 28, 0xFDFC);
	PHY_WRITE(sc, 28, 0x0400);
	PHY_WRITE(sc, 27, 0xB818);
	PHY_WRITE(sc, 28, 0x0C86);
	PHY_WRITE(sc, 27, 0xB81A);
	PHY_WRITE(sc, 28, 0x0CC6);
	PHY_WRITE(sc, 27, 0xB81C);
	PHY_WRITE(sc, 28, 0x0967);
	PHY_WRITE(sc, 27, 0xB81E);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB832);
	PHY_WRITE(sc, 28, 0x0007);

	PHY_WRITE(sc, 27, 0xb820);
	PHY_WRITE(sc, 28, 0x0290);
	PHY_WRITE(sc, 27, 0xa012);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xa014);
	PHY_WRITE(sc, 28, 0x2c06);
	PHY_WRITE(sc, 28, 0x2c09);
	PHY_WRITE(sc, 28, 0x2c39);
	PHY_WRITE(sc, 28, 0x2c51);
	PHY_WRITE(sc, 28, 0x2c5f);
	PHY_WRITE(sc, 28, 0x2c63);
	PHY_WRITE(sc, 28, 0xd700);
	PHY_WRITE(sc, 28, 0x880f);
	PHY_WRITE(sc, 28, 0x262d);
	PHY_WRITE(sc, 28, 0xd300);
	PHY_WRITE(sc, 28, 0xa904);
	PHY_WRITE(sc, 28, 0xa908);
	PHY_WRITE(sc, 28, 0xd04c);
	PHY_WRITE(sc, 28, 0xd188);
	PHY_WRITE(sc, 28, 0x41ac);
	PHY_WRITE(sc, 28, 0xd079);
	PHY_WRITE(sc, 28, 0x4002);
	PHY_WRITE(sc, 28, 0xd191);
	PHY_WRITE(sc, 28, 0xd700);
	PHY_WRITE(sc, 28, 0x31df);
	PHY_WRITE(sc, 28, 0x7651);
	PHY_WRITE(sc, 28, 0xd701);
	PHY_WRITE(sc, 28, 0x6446);
	PHY_WRITE(sc, 28, 0x5f79);
	PHY_WRITE(sc, 28, 0x6158);
	PHY_WRITE(sc, 28, 0x4001);
	PHY_WRITE(sc, 28, 0x2c0f);
	PHY_WRITE(sc, 28, 0xd700);
	PHY_WRITE(sc, 28, 0x31df);
	PHY_WRITE(sc, 28, 0x7651);
	PHY_WRITE(sc, 28, 0x6098);
	PHY_WRITE(sc, 28, 0xd701);
	PHY_WRITE(sc, 28, 0x4302);
	PHY_WRITE(sc, 28, 0x2c1b);
	PHY_WRITE(sc, 28, 0xa101);
	PHY_WRITE(sc, 28, 0xd0ea);
	PHY_WRITE(sc, 28, 0xd182);
	PHY_WRITE(sc, 28, 0xc000);
	PHY_WRITE(sc, 28, 0xc4c0);
	PHY_WRITE(sc, 28, 0xac80);
	PHY_WRITE(sc, 28, 0x16ef);
	PHY_WRITE(sc, 28, 0xa02f);
	PHY_WRITE(sc, 28, 0xa301);
	PHY_WRITE(sc, 28, 0xe027);
	PHY_WRITE(sc, 28, 0x0221);
	PHY_WRITE(sc, 28, 0x164a);
	PHY_WRITE(sc, 28, 0x5ff8);
	PHY_WRITE(sc, 28, 0x8107);
	PHY_WRITE(sc, 28, 0xd07a);
	PHY_WRITE(sc, 28, 0xd185);
	PHY_WRITE(sc, 28, 0x164a);
	PHY_WRITE(sc, 28, 0x5ff8);
	PHY_WRITE(sc, 28, 0xc000);
	PHY_WRITE(sc, 28, 0x8267);
	PHY_WRITE(sc, 28, 0x8301);
	PHY_WRITE(sc, 28, 0x22ae);
	PHY_WRITE(sc, 28, 0x22ef);
	PHY_WRITE(sc, 28, 0xe038);
	PHY_WRITE(sc, 28, 0x0c08);
	PHY_WRITE(sc, 28, 0xce04);
	PHY_WRITE(sc, 28, 0xcf02);
	PHY_WRITE(sc, 28, 0xcf01);
	PHY_WRITE(sc, 28, 0xd704);
	PHY_WRITE(sc, 28, 0x420b);
	PHY_WRITE(sc, 28, 0xd70c);
	PHY_WRITE(sc, 28, 0x5fa6);
	PHY_WRITE(sc, 28, 0x1653);
	PHY_WRITE(sc, 28, 0xd0b7);
	PHY_WRITE(sc, 28, 0xd1c3);
	PHY_WRITE(sc, 28, 0xd700);
	PHY_WRITE(sc, 28, 0x33f8);
	PHY_WRITE(sc, 28, 0x1c85);
	PHY_WRITE(sc, 28, 0x63eb);
	PHY_WRITE(sc, 28, 0xd704);
	PHY_WRITE(sc, 28, 0x40ab);
	PHY_WRITE(sc, 28, 0x3149);
	PHY_WRITE(sc, 28, 0x7c4e);
	PHY_WRITE(sc, 28, 0x2c45);
	PHY_WRITE(sc, 28, 0x5ef9);
	PHY_WRITE(sc, 28, 0xa101);
	PHY_WRITE(sc, 28, 0x2c85);
	PHY_WRITE(sc, 28, 0xe038);
	PHY_WRITE(sc, 28, 0x0c30);
	PHY_WRITE(sc, 28, 0xce04);
	PHY_WRITE(sc, 28, 0xcf02);
	PHY_WRITE(sc, 28, 0xcf01);
	PHY_WRITE(sc, 28, 0xd70c);
	PHY_WRITE(sc, 28, 0xd704);
	PHY_WRITE(sc, 28, 0x5eeb);
	PHY_WRITE(sc, 28, 0xd70c);
	PHY_WRITE(sc, 28, 0x5fa6);
	PHY_WRITE(sc, 28, 0x1653);
	PHY_WRITE(sc, 28, 0xd0b7);
	PHY_WRITE(sc, 28, 0xd1c3);
	PHY_WRITE(sc, 28, 0x2c67);
	PHY_WRITE(sc, 28, 0x6054);
	PHY_WRITE(sc, 28, 0xa701);
	PHY_WRITE(sc, 28, 0xd500);
	PHY_WRITE(sc, 28, 0x2108);
	PHY_WRITE(sc, 28, 0x4054);
	PHY_WRITE(sc, 28, 0x8701);
	PHY_WRITE(sc, 28, 0xa74a);
	PHY_WRITE(sc, 28, 0x20de);
	PHY_WRITE(sc, 28, 0xd704);
	PHY_WRITE(sc, 28, 0x33f8);
	PHY_WRITE(sc, 28, 0x1c85);
	PHY_WRITE(sc, 28, 0x605c);
	PHY_WRITE(sc, 28, 0x7fab);
	PHY_WRITE(sc, 28, 0xd0bb);
	PHY_WRITE(sc, 28, 0xa101);
	PHY_WRITE(sc, 28, 0xd1b0);
	PHY_WRITE(sc, 28, 0xd002);
	PHY_WRITE(sc, 28, 0xd1c0);
	PHY_WRITE(sc, 28, 0xd704);
	PHY_WRITE(sc, 28, 0x317b);
	PHY_WRITE(sc, 28, 0x0c7d);
	PHY_WRITE(sc, 28, 0x317c);
	PHY_WRITE(sc, 28, 0x3c77);
	PHY_WRITE(sc, 28, 0x2c72);
	PHY_WRITE(sc, 28, 0xe038);
	PHY_WRITE(sc, 28, 0x0c38);
	PHY_WRITE(sc, 28, 0xd705);
	PHY_WRITE(sc, 28, 0x4002);
	PHY_WRITE(sc, 28, 0x1658);
	PHY_WRITE(sc, 28, 0x2872);
	PHY_WRITE(sc, 28, 0x8101);
	PHY_WRITE(sc, 28, 0xd07a);
	PHY_WRITE(sc, 28, 0xd1b1);
	PHY_WRITE(sc, 28, 0xd704);
	PHY_WRITE(sc, 28, 0x33fb);
	PHY_WRITE(sc, 28, 0x1c85);
	PHY_WRITE(sc, 28, 0x5e8b);
	PHY_WRITE(sc, 28, 0x2c81);
	PHY_WRITE(sc, 28, 0x8c38);
	PHY_WRITE(sc, 28, 0xd503);
	PHY_WRITE(sc, 28, 0xa304);
	PHY_WRITE(sc, 28, 0xa260);
	PHY_WRITE(sc, 28, 0xd500);
	PHY_WRITE(sc, 28, 0xd705);
	PHY_WRITE(sc, 28, 0x4002);
	PHY_WRITE(sc, 28, 0x1658);
	PHY_WRITE(sc, 28, 0x2886);
	PHY_WRITE(sc, 27, 0xa01a);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xa00a);
	PHY_WRITE(sc, 28, 0x00dd);
	PHY_WRITE(sc, 27, 0xa008);
	PHY_WRITE(sc, 28, 0x0107);
	PHY_WRITE(sc, 27, 0xa006);
	PHY_WRITE(sc, 28, 0x0849);
	PHY_WRITE(sc, 27, 0xa004);
	PHY_WRITE(sc, 28, 0x081b);
	PHY_WRITE(sc, 27, 0xa002);
	PHY_WRITE(sc, 28, 0x32ee);
	PHY_WRITE(sc, 27, 0xa000);
	PHY_WRITE(sc, 28, 0xf62c);
	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0210);

	PHY_WRITE(sc, 27, 0xA598);
	PHY_WRITE(sc, 28, 0x0002);
	PHY_WRITE(sc, 27, 0x8585);
	PHY_WRITE(sc, 28, 0x0803);

	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB800);
	timer = 2000; // set a 2ms timer
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0000);
	// End //

	return SUCCESS;
}

s16 RTL9010Ax_100M_Additional_Setting(struct mii_softc *sc)
{ // Refer to Errata_List_v1.0.pdf, Erratum#1.
	// Please set the following register bit[7:6]=2'b00 to disable the unnecessary circuit, which can solve the emission issue.
	u16 mdio_data = 0;

	PHY_WRITE(sc, 31, 0x0BCF);
	mdio_data = (u16)PHY_READ(sc, 16); // Set bit[7:6]=2'b00
	if (mdio_data == 0xFFFF)
	{
		return ERROR;
	}
	else
	{
		PHY_WRITE(sc, 16, mdio_data & 0xFF3F);
	}
	return SUCCESS;
}

s16 RTL9010Ax_Initial_Configuration_Check(struct mii_softc *sc)
{
	u16 mdio_data = 0, mdio_data_temp;
	u16 mdio_data_chk = 0;
	u32 timer = 2000; // set a 2ms timer

	u16 page;
	u16 reg, i, param_address;

	for (i = 0; i < 1 * 3; i = i + 3)
	{
		page = param_check[i];
		mdio_data_chk = param_check[i + 2];
		reg = param_check[i + 1];
		if (page == 0)
		{
			PHY_WRITE(sc, 27, reg);
			mdio_data = PHY_READ(sc, 28);
		}
		else
		{
			PHY_WRITE(sc, 31, page);
			mdio_data = PHY_READ(sc, reg);
		}
		if (mdio_data_chk != mdio_data)
		{
			DBGMSG(("%dth param error page=0x%04X reg=0x%04X data=0x%04X\r\n", i / 3, page, reg, mdio_data));
			return ERROR;
		}
	}

	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0010);
	PHY_WRITE(sc, 27, 0xB830);
	PHY_WRITE(sc, 28, 0x8000);
	PHY_WRITE(sc, 27, 0xB800);

	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0040);
	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x9100);
	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0001);

	param_address = 0;
	for (i = 0; i < 3; i++)
	{
		PHY_WRITE(sc, 31, 0xA01);
		mdio_data_temp = PHY_READ(sc, 17);
		mdio_data_temp &= ~(0x1FF);
		param_address &= 0x1FF;
		PHY_WRITE(sc, 17, (mdio_data_temp | param_address));
		PHY_WRITE(sc, 31, 0xA01);
		mdio_data = PHY_READ(sc, 18);
		mdio_data_chk = param_check2[i];
		if (mdio_data_chk != mdio_data)
		{
			DBGMSG(("%dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
			return ERROR;
		}
		param_address++;
	}
	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB800);
	timer = 2000;
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0000);

	return SUCCESS;
}

s16 RTL9010Ax_Initial_with_NWAY_Configuration_Check(struct mii_softc *sc)
{
	u16 mdio_data = 0, mdio_data_temp;
	u16 mdio_data_chk = 0;
	u32 timer = 2000; // set a 2ms timer

	u16 page;
	u16 reg, i, param_address;

	for (i = 0; i < 2 * 3; i = i + 3)
	{
		page = param_with_NWAY_check[i];
		mdio_data_chk = param_with_NWAY_check[i + 2];
		reg = param_with_NWAY_check[i + 1];
		if (page == 0)
		{
			PHY_WRITE(sc, 27, reg);
			mdio_data = PHY_READ(sc, 28);
		}
		else
		{
			PHY_WRITE(sc, 31, page);
			mdio_data = PHY_READ(sc, reg);
		}
		if (mdio_data_chk != mdio_data)
		{
			DBGMSG(("%dth param error page=0x%04X reg=0x%04X data=0x%04X\r\n", i / 3, page, reg, mdio_data));
			return ERROR;
		}
	}

	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0010);
	PHY_WRITE(sc, 27, 0xB830);
	PHY_WRITE(sc, 28, 0x8000);
	PHY_WRITE(sc, 27, 0xB800);
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0040);
	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x9100);
	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0001);

	param_address = 0;
	for (i = 0; i < 14; i++)
	{
		PHY_WRITE(sc, 31, 0xA01);
		mdio_data_temp = PHY_READ(sc, 17);
		mdio_data_temp &= ~(0x1FF);
		param_address &= 0x1FF;
		PHY_WRITE(sc, 17, (mdio_data_temp | param_address));
		PHY_WRITE(sc, 31, 0xA01);
		mdio_data = PHY_READ(sc, 18);
		mdio_data_chk = param_with_NWAY_check2[i];
		if (mdio_data_chk != mdio_data)
		{
			DBGMSG(("%dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
			return ERROR;
		}
		param_address++;
	}
	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB800);
	timer = 2000;
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0000);

	return SUCCESS;
}
s16 RTL9010Ax_Initial_with_NWAY_TC10_Configuration_Check(struct mii_softc *sc)
{
	u16 mdio_data = 0, mdio_data_temp;
	u16 mdio_data_chk = 0;
	u32 timer = 2000; // set a 2ms timer

	u16 page;
	u16 reg, i, param_address;

	for (i = 0; i < 12; i = i + 3)
	{
		page = param_with_NWAY_TC10_check1[i];
		reg = param_with_NWAY_TC10_check1[i + 1];
		mdio_data_chk = param_with_NWAY_TC10_check1[i + 2];

		if (page == 0)
		{
			PHY_WRITE(sc, 27, reg);
			mdio_data = PHY_READ(sc, 28);
		}
		else
		{
			PHY_WRITE(sc, 31, page);
			mdio_data = PHY_READ(sc, reg);
		}
		if (mdio_data_chk != mdio_data)
		{
			DBGMSG(("%dth param error page=0x%04X reg=0x%04X data=0x%04X\r\n", i / 3, page, reg, mdio_data));
			return ERROR;
		}
	}

	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0010);
	PHY_WRITE(sc, 27, 0xB830);
	PHY_WRITE(sc, 28, 0x8000);
	PHY_WRITE(sc, 27, 0xB800);
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0040);

	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x9100);
	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0001);

	for (i = 0; i < 122; i++)
	{
		PHY_WRITE(sc, 27, (0x8614 + i * 2));
		mdio_data = PHY_READ(sc, 28);
		mdio_data_chk = param_with_NWAY_TC10_check2[i];
		if (mdio_data_chk != mdio_data)
		{
			DBGMSG(("%dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
			return ERROR;
		}
	}
	i++;
	PHY_WRITE(sc, 27, 0xB818);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x0C86;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xB81A);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x0CC6;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xB81C);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x0000;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xB81E);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x0000;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xB832);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x0003;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}

	param_address = 0;
	for (i = 0; i < 142; i++)
	{
		PHY_WRITE(sc, 31, 0xA01);
		mdio_data_temp = PHY_READ(sc, 17);
		mdio_data_temp &= ~(0x1FF);
		param_address &= 0x1FF;
		PHY_WRITE(sc, 17, (mdio_data_temp | param_address));
		PHY_WRITE(sc, 31, 0xA01);
		mdio_data = PHY_READ(sc, 18);
		mdio_data_chk = param_with_NWAY_TC10_check3[i];
		if (mdio_data_chk != mdio_data)
		{
			DBGMSG(("%dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
			return ERROR;
		}
		param_address++;
	}

	i++;
	PHY_WRITE(sc, 27, 0xA00A);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x00DD;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xA008);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x0107;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xA006);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x0849;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xA004);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x081B;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xA002);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x32EE;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xA000);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0xF62C;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}

	i++;
	PHY_WRITE(sc, 27, 0xA598);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x0002;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0x8585);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x0803;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}

	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB800);
	timer = 2000;
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0000);

	return SUCCESS;
}

s16 RTL9010Ax_Initial_with_SGMII_Configuration_Check(struct mii_softc *sc)
{
	u16 mdio_data = 0;
	u16 mdio_data_chk = 0;
	u32 timer = 2000; // set a 2ms timer

	u16 i;

	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0010);
	PHY_WRITE(sc, 27, 0xB830);
	PHY_WRITE(sc, 28, 0x8000);
	PHY_WRITE(sc, 27, 0xB800);
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0040);

	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x9100);
	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0001);

	for (i = 0; i < 171; i++)
	{
		PHY_WRITE(sc, 27, (0x8614 + i * 2));
		mdio_data = PHY_READ(sc, 28);
		mdio_data_chk = param_with_SGMII_check[i];
		if (mdio_data_chk != mdio_data)
		{
			DBGMSG(("%dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
			return ERROR;
		}
	}
	for (i = 173; i < 176; i = i + 2)
	{
		PHY_WRITE(sc, 27, (0x8614 + i * 2));
		mdio_data = PHY_READ(sc, 28);
		mdio_data_chk = param_with_SGMII_check[i];
		if (mdio_data_chk != mdio_data)
		{
			DBGMSG(("%dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
			return ERROR;
		}
	}
	i++;
	PHY_WRITE(sc, 27, 0xB818);
	mdio_data_chk = 0x0967;
	mdio_data = PHY_READ(sc, 28);
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("check3 - %dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xB81A);
	mdio_data_chk = 0x0000;
	mdio_data = PHY_READ(sc, 28);
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("check3 - %dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xB81C);
	mdio_data_chk = 0x0000;
	mdio_data = PHY_READ(sc, 28);
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("check3 - %dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xB81E);
	mdio_data_chk = 0x0000;
	mdio_data = PHY_READ(sc, 28);
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("check3 - %dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xB832);
	mdio_data_chk = 0x0001;
	mdio_data = PHY_READ(sc, 28);
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("check3 - %dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB800);
	timer = 2000;
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0000);

	return SUCCESS;
}

s16 RTL9010Ax_Initial_with_NWAY_TC10_SGMII_Configuration_Check(struct mii_softc *sc)
{
	u16 mdio_data = 0;
	u16 mdio_data_temp;
	u16 mdio_data_chk = 0;
	u32 timer = 2000; // set a 2ms timer
	u16 page;
	u16 reg, i, param_address;

	for (i = 0; i < 12; i = i + 3)
	{
		page = param_with_TC10_SGMII_check1[i];
		reg = param_with_TC10_SGMII_check1[i + 1];
		mdio_data_chk = param_with_TC10_SGMII_check1[i + 2];

		if (page == 0)
		{
			PHY_WRITE(sc, 27, reg);
			mdio_data = PHY_READ(sc, 28);
		}
		else
		{
			PHY_WRITE(sc, 31, page);
			mdio_data = PHY_READ(sc, reg);
		}
		if (mdio_data_chk != mdio_data)
		{
			DBGMSG(("%dth param error page=0x%04X reg=0x%04X data=0x%04X\r\n", i / 3, page, reg, mdio_data));
			return ERROR;
		}
	}

	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0010);
	PHY_WRITE(sc, 27, 0xB830);
	PHY_WRITE(sc, 28, 0x8000);
	PHY_WRITE(sc, 27, 0xB800);
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0040);

	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x9100);
	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0001);

	for (i = 0; i < 240; i++)
	{
		PHY_WRITE(sc, 27, (0x8614 + i * 2));
		mdio_data = PHY_READ(sc, 28);
		mdio_data_chk = param_with_TC10_SGMII_check2[i];
		if (mdio_data_chk != mdio_data)
		{
			DBGMSG(("%dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
			return ERROR;
		}
	}

	for (i = 0; i < 53; i++)
	{
		PHY_WRITE(sc, 27, (0x83FE + i * 2));
		mdio_data = PHY_READ(sc, 28);
		mdio_data_chk = param_with_TC10_SGMII_check3[i];
		if (mdio_data_chk != mdio_data)
		{
			DBGMSG(("%dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
			return ERROR;
		}
	}
	i++;
	PHY_WRITE(sc, 27, 0xB818);
	mdio_data_chk = 0x0C86;
	mdio_data = PHY_READ(sc, 28);
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("check3 - %dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xB81A);
	mdio_data_chk = 0x0CC6;
	mdio_data = PHY_READ(sc, 28);
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("check3 - %dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xB81C);
	mdio_data_chk = 0x0967;
	mdio_data = PHY_READ(sc, 28);
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("check3 - %dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xB81E);
	mdio_data_chk = 0x0000;
	mdio_data = PHY_READ(sc, 28);
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("check3 - %dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xB832);
	mdio_data_chk = 0x0007;
	mdio_data = PHY_READ(sc, 28);
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("check3 - %dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}

	param_address = 0;
	for (i = 0; i < 142; i++)
	{
		PHY_WRITE(sc, 31, 0xA01);
		mdio_data_temp = PHY_READ(sc, 17);
		mdio_data_temp &= ~(0x1FF);
		param_address &= 0x1FF;
		PHY_WRITE(sc, 17, (mdio_data_temp | param_address));
		PHY_WRITE(sc, 31, 0xA01);
		mdio_data = PHY_READ(sc, 18);
		mdio_data_chk = param_with_TC10_SGMII_check4[i];
		if (mdio_data_chk != mdio_data)
		{
			DBGMSG(("%dth param error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
			return ERROR;
		}
		param_address++;
	}
	i++;
	PHY_WRITE(sc, 27, 0xA00A);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x00DD;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xA008);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x0107;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xA006);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x0849;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xA004);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x081B;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xA002);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x32EE;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0xA000);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0xF62C;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}

	i++;
	PHY_WRITE(sc, 27, 0xA598);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x0002;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}
	i++;
	PHY_WRITE(sc, 27, 0x8585);
	mdio_data = PHY_READ(sc, 28);
	mdio_data_chk = 0x0803;
	if (mdio_data_chk != mdio_data)
	{
		DBGMSG(("%dth param_2 error data=0x%04X  expected_data=0x%04X\r\n", i, mdio_data, mdio_data_chk));
		return ERROR;
	}

	PHY_WRITE(sc, 27, 0xB82E);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0x8020);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB820);
	PHY_WRITE(sc, 28, 0x0000);
	PHY_WRITE(sc, 27, 0xB800);
	timer = 2000;
	do
	{
		mdio_data = ((u16)PHY_READ(sc, 28) & 0x0040);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0000);

	return SUCCESS;
}

u8 RTL9010Ax_GetLinkStatus(struct mii_softc *sc, int SpeedType)
{
	u16 mdio_data = 0;

	u16 locok = 0;
	u16 remok = 0;
	u16 link_status = 0;
	u16 pcs_status;
	u8 pcs_status_checkOK = 0;

	mdio_data = PHY_READ(sc, 1);
	mdio_data = PHY_READ(sc, 1); // Read twice for current link status.
	link_status = (u16)(mdio_data & 0x0004);

	PHY_WRITE(sc, 31, 0x0A60);
	mdio_data = PHY_READ(sc, 16);
	pcs_status = (u16)(mdio_data & 0x00FF);

	if (SpeedType == Speed_1000BaseT1)
	{
		mdio_data = PHY_READ(sc, 10);
		locok = ((u16)(mdio_data & 0x2000) == 0x2000);
		remok = ((u16)(mdio_data & 0x1000) == 0x1000);
		if (pcs_status == 0x0037)
			pcs_status_checkOK = 1;
	}
	else
	{
		PHY_WRITE(sc, 31, 0x0A64);
		mdio_data = PHY_READ(sc, 23);
		locok = ((u16)(mdio_data & 0x0004) == 0x0004);
		remok = ((u16)(mdio_data & 0x0080) == 0x0080); // modified typo at 12/2.
		if (pcs_status == 0x0044)
			pcs_status_checkOK = 1;
	}

	DBGMSG(("link_status = 0x%04X\r\n", link_status));
	DBGMSG(("locok = 0x%04X\r\n", locok));
	DBGMSG(("remok = 0x%04X\r\n", remok));
	DBGMSG(("pcs_status = 0x%04X\r\n", pcs_status));

	if ((link_status == 0x0004) & (locok) & (remok)&pcs_status_checkOK)
		return LinkUp;
	else
		return LinkDown;
}

s16 RTL9010Ax_CableFaultLocationAndDiagnosis(struct mii_softc *sc, u16 *cable_length)
{

	u32 mdio_data = 0;
	u16 cable_st;
	PHY_WRITE(sc, 31, 0x0A42); // PAGSR:change page to 0xA42
	PHY_WRITE(sc, 17, 0x0001); // RTCTCR: bit0 = 1,rtct_en, enable RTCT and start to test

	do
	{ // RTCTCR: bit15 = 1, check RTCT is finished
		mdio_data = PHY_READ(sc, 17);
		mdio_data = mdio_data & 0x8000;
	} while (mdio_data != 0x8000);
	// read channel status and cable length
	PHY_WRITE(sc, 31, 0x0A43);	   // write reg31,page select register
	PHY_WRITE(sc, 27, 0x8022);	   // PHYSRAD
	mdio_data = PHY_READ(sc, 28); // PHYSRD: this value means cable status
	cable_st = mdio_data & 0xFF00;

	// normal mode
	if (cable_st == 0x6000)
	{
		*cable_length = 0xFFFF; // Cable is normal.
		return CABLE_NORMAL;
	}
	// open mode
	if (cable_st == 0x4800)
	{

		PHY_WRITE(sc, 27, 0x8023);
		mdio_data = PHY_READ(sc, 28);
		mdio_data = mdio_data * 2 / 15;
		*cable_length = (mdio_data & 0xFFFF);
		return CABLE_OPEN;
	}
	if (cable_st == 0x5000)
	{
		return CABLE_SHORT;
	}

	return ERROR;
}

s16 RTL9010Ax_Soft_Reset(struct mii_softc *sc)
{
	u32 mdio_data = 0;
	u32 timer = 2000; // set a 2ms timer

	PHY_WRITE(sc, 0, 0x8000); // PHY soft-reset


	do
	{ // Check soft-reset complete

		mdio_data = PHY_READ(sc, 0);
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			printf("Soft reset failed, mdio data: 0x%lx\n", mdio_data);
			return ERROR;
		}
	} while (mdio_data != 0x0140);
	return SUCCESS;
}

u8 RTL9010Ax_SQI(struct mii_softc *sc, int SpeedType)
{
	u32 mdio_data = 0;
	u8 SQI = 0;

	if (RTL9010Ax_GetLinkStatus(sc, SpeedType) == LinkDown)
	{

		DBGMSG(("Has no link, no SQI information\r\n"));
		return 0;
	}

	PHY_WRITE(sc, 0x1b, 0xd106);
	mdio_data = PHY_READ(sc, 0x1c);
	SQI = (mdio_data >> 1) & 7;

	return SQI;
}

s16 RTL9010Ax_Check_Linkup(struct mii_softc *sc)
{
	u16 mdio_data = 0;
	u32 counter = 1000; // the value of counter is dynamic

	do
	{

		counter--;
		mdio_data = PHY_READ(sc, 1);
		mdio_data = PHY_READ(sc, 1); // BMSR:bit2 = 1 linked; bit2 = 0 not linked, read this reg twice for the current link status
		if (mdio_data == 0xFFFF)
			return ERROR;
		if (0 == counter)
			return ERROR;

	} while (0x0004 != (mdio_data & 0x0004));

	return SUCCESS;
}

s16 RTL9010Ax_Sleep_initial(struct mii_softc *sc)
{

	u32 mdio_data = 0;

	/*initial setting*/

	PHY_WRITE(sc, 31, 0x0a51);		 // PAGSR:change Page to 0x0A51
	mdio_data = PHY_READ(sc, 0x13); // enable sleep mode
	PHY_WRITE(sc, 0x13, mdio_data | 0x0001);

	PHY_WRITE(sc, 31, 0x0a59);		 // PAGSR:change Page to 0x0A59
	mdio_data = PHY_READ(sc, 0x14); // enable oam
	PHY_WRITE(sc, 0x14, mdio_data | 0x0002);

	if (RTL9010Ax_Soft_Reset(sc) == SUCCESS)
	{							// soft - reset
		PHY_WRITE(sc, 31, 0x0a42); // PAGSR:change Page to 0x0A42
		mdio_data = PHY_READ(sc, 20);
		PHY_WRITE(sc, 20, (mdio_data & 0xfffb)); // diasble interrupt,GINMR,page 0xa42,reg20.bit2=0
		return SUCCESS;
	}
	else
	{
		return ERROR;
	}
}

s16 RTL9010Ax_Sleep_reject(struct mii_softc *sc)
{

	u16 mdio_data = 0;

	PHY_WRITE(sc, 31, 0x0A42); // PAGSR:change Page to 0x0A47
	mdio_data = PHY_READ(sc, 21);
	PHY_WRITE(sc, 21, mdio_data | 0x0400);

	DBGMSG(("Reject Sleep request\r\n"));
	return SUCCESS;
}

s16 RTL9010Ax_Sleep_request(struct mii_softc *sc)
{
	u32 mdio_data = 0;

	if (RTL9010Ax_Check_Linkup(sc) == SUCCESS)
	{

		DBGMSG(("PHY is in normal mode and link up; start to sleep \r\n"));
	}
	else
	{ // PHY is not link up and timeout

		DBGMSG(("PHY is not link up, can't sleep\r\n"));
		return ERROR;
	}

	PHY_WRITE(sc, 31, 0x0A42); // PAGSR:change Page to 0x0A42
	mdio_data = PHY_READ(sc, 21);
	PHY_WRITE(sc, 21, (mdio_data | 0x0200)); // SLPCR: page 0xa42,reg21,bit[9]=1//mac sends sleep request to PHY
	return SUCCESS;
}
s16 RTL9010Ax_General_purpose_sub_status(struct mii_softc *sc, u16 *general_sub_status)
{

	u32 mdio_data = 0;
	// read sub-flag reg
	PHY_WRITE(sc, 0x1f, 0xa47);	 // PAGSR:changge page to 0xa43
	mdio_data = PHY_READ(sc, 0x15); // GPSSFR

	if (mdio_data == 0xFFFF)
		return STATUS_INVALID;

	if (0x0200 == (mdio_data & 0x0200))
	{ // intr_sleep_ack

		DBGMSG(("the sub-flag: PHY has once entered SLEEP_ACK state\r\n"));
		BIT_SET((*general_sub_status), GENERAL_INTERRUPT_SUB_STATUS_SLEEP_ACK);
	}
	else if (0x0400 == (mdio_data & 0x0400))
	{ // intr_sleep_fail
		DBGMSG(("the sub-flag: PHY has once entered SLEEP_FAIL state\r\n"));
		BIT_SET((*general_sub_status), GENERAL_INTERRUPT_SUB_STATUS_SLEEP_FAIL);
	}
	else if (0x1000 == (mdio_data & 0x1000))
	{ // intr_LPS_WUR_encode
		DBGMSG(("the sub-flag: LPS and WUR encode at the same time\r\n"));
		BIT_SET((*general_sub_status), GENERAL_INTERRUPT_SUB_STATUS_LPS_WUR);
	}
	return STATUS_VALID;
}
s16 RTL9010Ax_General_Interrupt_status(struct mii_softc *sc, u16 *general_int_status)
{
	// if MAC receives a low signal via INTB pin, then read general status

	u32 mdio_data = 0;

	PHY_WRITE(sc, 0x1f, 0xa43); // PAGSR:changge page to 0xa43
	mdio_data = PHY_READ(sc, 0x1d);

	if (mdio_data == 0xFFFF)
		return STATUS_INVALID;
	DBGMSG(("mdio_data= 0x%04X\r\n", mdio_data));

	if (BIT_TST(mdio_data, 0))
	{ // PHY status changed -> op mode change

		BIT_SET((*general_int_status), GENERAL_INTERRUPT_STATUS_PHY_STATUS_CHANGED);
		DBGMSG(("PHY status changed\n"));
	}

	if (BIT_TST(mdio_data, 2))
	{ // General Purpose Interrupt

		DBGMSG(("General Purpose Interrupt\n"));
		BIT_SET((*general_int_status), GENERAL_INTERRUPT_STATUS_GENERAL_PURPOSE);
	}

	if (BIT_TST(mdio_data, 4))
	{ // link status change
		DBGMSG(("link status changed\r\n"));
		BIT_SET((*general_int_status), GENERAL_INTERRUPT_STATUS_LINK_STATUS_CHANGED);
	}

	if (BIT_TST(mdio_data, 8))
	{ // PTP interrupt

		DBGMSG(("PTP event occured\r\n"));
		BIT_SET((*general_int_status), GENERAL_INTERRUPT_STATUS_PTP_EVENT);
	}

	if (BIT_TST(mdio_data, 11))
	{ // PHT Fatal Error

		DBGMSG(("PHY Fatal Error occured\r\n"));
		BIT_SET((*general_int_status), GENERAL_INTERRUPT_STATUS_PHY_FATAL_ERROR);
	}

	return STATUS_VALID;
}

s16 RTL9010Ax_General_Interrupt_setting(struct mii_softc *sc)
{
	// enable all general interrupt: default value is enabled
	PHY_WRITE(sc, 0x1f, 0x0a42); // PAGSR:change Page to 0x0a42
	PHY_WRITE(sc, 0x12, 0xffff);

	PHY_WRITE(sc, 0x1f, 0x0a43);
	PHY_READ(sc, 0x1d); // read clear;

	// disable general interrupt mask
	// note: interrupt mask is optional, if the mask of the specified interrupt is enabled, it will not inform MAC when the corresponding event occurs.
	PHY_WRITE(sc, 0x1f, 0x0a42);
	PHY_WRITE(sc, 0x14, 0x0000); // GINMR:disable general interrupt mask,the default value = 0xffff

	return SUCCESS;
}
s16 RTL9010Ax_OP_Interrupt_setting(struct mii_softc *sc)
{

	// enable all OP interrupt: default value is enabled

	PHY_WRITE(sc, 0x1b, 0xdd0c); // OPINER1
	PHY_WRITE(sc, 0x1c, 0xffff);

	PHY_WRITE(sc, 0x1b, 0xdd14); // OPINER2
	PHY_WRITE(sc, 0x1c, 0xffff);

	PHY_WRITE(sc, 0x1b, 0xdd1c); // OPINER3
	PHY_WRITE(sc, 0x1c, 0xffff);

	// disable all op interrupt mask
	PHY_WRITE(sc, 0x1b, 0xdd0e); // OPINMR1
	PHY_WRITE(sc, 0x1c, 0x0000);
	PHY_WRITE(sc, 0x1b, 0xdd16); // OPINMR2
	PHY_WRITE(sc, 0x1c, 0x0000);
	PHY_WRITE(sc, 0x1b, 0xdd1e); // OPINMR3
	PHY_WRITE(sc, 0x1c, 0x0000);

	// read clear

	PHY_WRITE(sc, 0x1b, 0xdd08); // OPINMR1
	PHY_READ(sc, 0x1c);
	PHY_WRITE(sc, 0x1b, 0xdd10); // OPINMR2
	PHY_READ(sc, 0x1c);
	PHY_WRITE(sc, 0x1b, 0xdd18); // OPINMR3
	PHY_READ(sc, 0x1c);

	return SUCCESS;
}

s16 RTL9010Ax_OP_Interrupt_status(struct mii_softc *sc, u32 *op_status)
{
	u32 mdio_data0 = 0;
	u32 mdio_data1 = 0;
	u32 mdio_data2 = 0;

	// if MAC receives a low signal via INTB pin, then read OP status regs: OPINSR1,OPINSR2,OPINSR3

	PHY_WRITE(sc, 0x1b, 0xdd08); // read OPINSR1
	mdio_data0 = PHY_READ(sc, 0x1c);
	if (mdio_data0 == 0xFFFF)
		return STATUS_INVALID;
	PHY_WRITE(sc, 0x1b, 0xdd10); // read OPINSR2
	mdio_data1 = PHY_READ(sc, 0x1c);

	PHY_WRITE(sc, 0x1b, 0xdd18); // read OPINSR3
	mdio_data2 = PHY_READ(sc, 0x1c);

	DBGMSG(("OPINSR1 = 0x%04X\r\n", mdio_data0));
	DBGMSG(("OPINSR2 = 0x%04X\r\n", mdio_data1));
	DBGMSG(("OPINSR3 = 0x%04X\r\n", mdio_data2));

	// analyze mdio_data0->OPINSR1

	if (BIT_TST(mdio_data0, 1))
	{
		DBGMSG(("Transition to SLEEP by UV on DVDD_MII\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_TRANS_TO_SLEEP_BY_UV_DVDD_MII);
	}
	if (BIT_TST(mdio_data0, 2))
	{
		DBGMSG(("Transition to SLEEP by UV on DVDD09\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_TRANS_TO_SLEEP_BY_UV_DVDD09);
	}
	if (BIT_TST(mdio_data0, 3))
	{
		DBGMSG(("Transition to SLEEP by UV on AVDD09\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_TRANS_TO_SLEEP_BY_UV_AVDD09);
	}
	if (BIT_TST(mdio_data0, 4))
	{
		DBGMSG(("Transition to SLEEP by UV on DVDD33\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_TRANS_TO_SLEEP_BY_UV_DVDD33);
	}
	if (BIT_TST(mdio_data0, 5))
	{
		DBGMSG(("Transition to SLEEP by UV on AVDD33\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_TRANS_TO_SLEEP_BY_UV_AVDD33);
	}
	if (BIT_TST(mdio_data0, 7))
	{ // host command to sleep mode.(OP go to Sleep command)
		DBGMSG(("Transition to SLEEP by OP go to Sleep command\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_TRANS_TO_SLEEP_BY_HOST_CMD);
	}

	// analyze mdio_data1->OPINSR2

	if (BIT_TST(mdio_data1, 0))
	{
		DBGMSG(("Indicates recovery of UV on AVDD33 has occurred\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_REC_UV_AVDD33);
	}
	if (BIT_TST(mdio_data1, 1))
	{
		DBGMSG(("Indicates recovery of UV on DVDD33 has occurred\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_REC_UV_DVDD33);
	}
	if (BIT_TST(mdio_data1, 2))
	{
		DBGMSG(("Indicates recovery of UV on AVDD09 has occurred\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_REC_UV_AVDD09);
	}
	if (BIT_TST(mdio_data1, 3))
	{
		DBGMSG(("Indicates recovery of UV on DVDD09 has occurred\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_REC_UV_DVDD09);
	}
	if (BIT_TST(mdio_data1, 4))
	{
		DBGMSG(("Indicates recovery of UV on DVDD_MII has occurred\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_REC_UV_DVDD_MII);
	}
	if (BIT_TST(mdio_data1, 11))
	{
		DBGMSG(("OT event occurred\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_OT_EVENT);
	}

	// analyze mdio_data3->OPINSR3

	if (BIT_TST(mdio_data2, 0))
	{
		DBGMSG(("PHY is woken up by remote wake up\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_WOKEUP_BY_REM_WAKE);
	}
	if (BIT_TST(mdio_data2, 5))
	{
		DBGMSG(("PHY received WUR\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_RECEIVE_WUR);
	}
	if (BIT_TST(mdio_data2, 10))
	{
		DBGMSG(("PHY is woken up by local wakeup\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_WOKEUP_BY_LOC_WAKE);
	}
	if (BIT_TST(mdio_data2, 11))
	{
		DBGMSG(("PHY is powered on\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_PHY_PWR_ON);
	}

	if (BIT_TST(mdio_data2, 14))
	{
		DBGMSG(("Reset is active by PHYRSTB pin\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_RESET_PHYRSTB);
	}
	if (BIT_TST(mdio_data2, 15))
	{
		DBGMSG(("Reset is active by the MDIO command\r\n"));
		BIT_SET(*op_status, OP_INTERRUPT_STATUS_RESET_MDIO);
	}
	return STATUS_VALID;
}

s16 RTL9010Ax_Set_lwake_edge(struct mii_softc *sc, u8 edge_select)
{

	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1b, 0xdc0c); // read OPCR1
	mdio_data = PHY_READ(sc, 0x1c);
	if (mdio_data == 0xFFFF)
		return ERROR;

	if (edge_select == Falling_edge_detection)
		BIT_SET(mdio_data, 5);
	else if (edge_select == Rising_edge_detection)
		BIT_CLR(mdio_data, 5);
	else
		return ERROR;

	PHY_WRITE(sc, 0x1b, 0xdc0c);
	PHY_WRITE(sc, 0x1c, mdio_data);

	return SUCCESS;
}

s16 RTL9010Ax_Get_lwake_edge(struct mii_softc *sc)
{

	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1b, 0xdc0c); // read OPCR1
	mdio_data = PHY_READ(sc, 0x1c);
	if (mdio_data == 0xFFFF)
		return ERROR;

	if (BIT_TST(mdio_data, 5))
		return Falling_edge_detection;
	else
		return Rising_edge_detection;
}

s16 RTL9010Ax_Enable_rwake(struct mii_softc *sc)
{

	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1b, 0xdc0c); // read OPCR1
	mdio_data = PHY_READ(sc, 0x1c);
	if (mdio_data == 0xFFFF)
		return ERROR;

	BIT_CLR(mdio_data, 0);
	PHY_WRITE(sc, 0x1b, 0xdc0c);
	PHY_WRITE(sc, 0x1c, mdio_data);
	return SUCCESS;
}

s16 RTL9010Ax_Disable_rwake(struct mii_softc *sc)
{

	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1b, 0xdc0c); // read OPCR1
	mdio_data = PHY_READ(sc, 0x1c);
	if (mdio_data == 0xFFFF)
		return ERROR;

	BIT_SET(mdio_data, 0);
	PHY_WRITE(sc, 0x1b, 0xdc0c);
	PHY_WRITE(sc, 0x1c, mdio_data);
	return SUCCESS;
}

s16 RTL9010Ax_Check_rwake_en_dis(struct mii_softc *sc)
{

	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1b, 0xdc0c); // read OPCR1
	mdio_data = PHY_READ(sc, 0x1c);
	if (mdio_data == 0xFFFF)
		return ERROR;

	return (BIT_TST(mdio_data, 0));
	// 1: rwake is disabled, 0: rwake is enabled.
}

s16 RTL9010Ax_Enable_lwake_to_rwake(struct mii_softc *sc)
{
	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1b, 0xdc0e); // read RWCR
	mdio_data = PHY_READ(sc, 0x1c);
	if (mdio_data == 0xFFFF)
		return ERROR;

	BIT_SET(mdio_data, 0);

	PHY_WRITE(sc, 0x1b, 0xdc0e);
	PHY_WRITE(sc, 0x1c, mdio_data);
	return SUCCESS;
}

s16 RTL9010Ax_Disable_lwake_to_rwake(struct mii_softc *sc)
{
	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1b, 0xdc0e); // read RWCR
	mdio_data = PHY_READ(sc, 0x1c);
	if (mdio_data == 0xFFFF)
		return ERROR;

	BIT_CLR(mdio_data, 0);

	PHY_WRITE(sc, 0x1b, 0xdc0e);
	PHY_WRITE(sc, 0x1c, mdio_data);
	return SUCCESS;
}
s16 RTL9010Ax_Check_lwake_to_rwake(struct mii_softc *sc)
{
	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1b, 0xdc0e); // read RWCR
	mdio_data = PHY_READ(sc, 0x1c);
	if (mdio_data == 0xFFFF)
		return ERROR;

	if (BIT_TST(mdio_data, 0))
		return Lwake_to_rwake_is_enabled;
	else
		return Lwake_to_rwake_is_disabled;
}
s16 RTL9010Ax_Get_OP_state(struct mii_softc *sc)
{

	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1b, 0xdf10); // read OPMR
	mdio_data = PHY_READ(sc, 0x1c);
	if (mdio_data == 0xFFFF)
		return ERROR;

	if ((mdio_data & 0xff) == 0x20)
		return OP_STATE_STANDBY;
	else if ((mdio_data & 0xff) == 0x30)
		return OP_STATE_NORMAL;
	else if ((mdio_data & 0xff) == 0x31)
		return OP_STATE_SAFETY;
	else
		return ERROR;
}

s16 RTL9010Ax_Set_OP_state(struct mii_softc *sc, u8 op_cmd)
{

	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1b, 0xdd00); // read OPCR2
	mdio_data = PHY_READ(sc, 0x1c);
	if (mdio_data == 0xFFFF)
		return ERROR;
	if (op_cmd == OP_CMD_GOTO_STANDBY)
	{
		PHY_WRITE(sc, 0x1b, 0xdd00); // read OPCR2
		mdio_data &= ~(0x001f);
		PHY_WRITE(sc, 0x1c, (mdio_data | 0x12));
	}
	else if (op_cmd == OP_CMD_GOTO_SLEEP)
	{
		PHY_WRITE(sc, 0x1b, 0xdd00); // read OPCR2
		mdio_data &= ~(0x001f);
		PHY_WRITE(sc, 0x1c, (mdio_data | 0x14));
	}
	else if (op_cmd == OP_CMD_GOTO_NORMAL)
	{
		PHY_WRITE(sc, 0x1b, 0xdd00); // read OPCR2
		mdio_data &= ~(0x001f);
		PHY_WRITE(sc, 0x1c, (mdio_data | 0x13));
		PHY_WRITE(sc, 0x1b, 0xdd20); // read OPCR4
		mdio_data = PHY_READ(sc, 0x1c);
		mdio_data &= ~(0x000f);
		PHY_WRITE(sc, 0x1c, (mdio_data | 0x0B));
	}
	else
		return ERROR;

	return SUCCESS;
}
s16 RTL9010Ax_HOSTCMD_send_rwake(struct mii_softc *sc)
{
	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1b, 0xdd20); // read OPCR4
	mdio_data = PHY_READ(sc, 0x1c);
	if (mdio_data == 0xFFFF)
		return ERROR;

	BIT_SET(mdio_data, 4);

	PHY_WRITE(sc, 0x1b, 0xdd20); // read OPCR4
	PHY_WRITE(sc, 0x1c, mdio_data);

	return SUCCESS;
}

s16 RTL9010Ax_Wake_level_select(struct mii_softc *sc, u8 level_select)
{

	u16 mdio_data = 0;

	if (level_select != 1 && level_select != 0)
		return ERROR;

	PHY_WRITE(sc, 0x1b, 0xd010);
	PHY_WRITE(sc, 0x1c, 0xe2c9);

	// opcr7_en = 1
	PHY_WRITE(sc, 0x1b, 0xe03e);
	mdio_data = PHY_READ(sc, 0x1c);
	BIT_SET(mdio_data, 15);
	PHY_WRITE(sc, 0x1b, 0xe03e);
	PHY_WRITE(sc, 0x1c, mdio_data);

	PHY_WRITE(sc, 0x1b, 0xe016);
	mdio_data = PHY_READ(sc, 0x1c);
	if (level_select == 0)
		BIT_CLR(mdio_data, 2);
	else
		BIT_SET(mdio_data, 2);

	PHY_WRITE(sc, 0x1b, 0xe016);
	PHY_WRITE(sc, 0x1c, mdio_data);

	// opcr7_en = 0
	PHY_WRITE(sc, 0x1b, 0xe03e);
	mdio_data = PHY_READ(sc, 0x1c);
	BIT_CLR(mdio_data, 15);
	PHY_WRITE(sc, 0x1b, 0xe03e);
	PHY_WRITE(sc, 0x1c, mdio_data);

	PHY_WRITE(sc, 0x1b, 0xd010);
	PHY_WRITE(sc, 0x1c, 0x82c9);

	return SUCCESS;
}
s16 RTL9010Ax_Get_wake_level(struct mii_softc *sc)
{
	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1b, 0xd010);
	PHY_WRITE(sc, 0x1c, 0xe2c9);

	PHY_WRITE(sc, 0x1b, 0xe016);
	mdio_data = PHY_READ(sc, 0x1c);

	PHY_WRITE(sc, 0x1b, 0xd010);
	PHY_WRITE(sc, 0x1c, 0x82c9);

	if (mdio_data == 0xFFFF)
		return ERROR;
	if (BIT_TST(mdio_data, 2) == 0)
		return Wake_level_1;
	else
		return Wake_level_2;
}

s16 RTL9010Ax_Sleep_cap_check(struct mii_softc *sc)
{
	u32 mdio_data = 0;

	PHY_WRITE(sc, 31, 0x0a51);		 // PAGSR:change Page to 0x0A51
	mdio_data = PHY_READ(sc, 0x13); // enable sleep mode, SLPCAP: reg20.bit0=1; bit[15:1]reserved RO
	if (mdio_data != 0xFFFF)
		return (mdio_data & 1);
	else
		return ERROR;
}

s16 RTL9010Ax_RGMII_driving_strength(struct mii_softc *sc, u16 RGMII_Voltage)
{
	switch (RGMII_Voltage)
	{
	case Weak_RGMII_3V3:
		PHY_WRITE(sc, 0x1B, 0xD414);
		PHY_WRITE(sc, 0x1C, 0x0605);
		PHY_WRITE(sc, 0x1B, 0xD416);
		PHY_WRITE(sc, 0x1C, 0x0505);
		PHY_WRITE(sc, 0x1B, 0xD418);
		PHY_WRITE(sc, 0x1C, 0x0600);
		PHY_WRITE(sc, 0x1B, 0xD41A);
		PHY_WRITE(sc, 0x1C, 0x0500);
		PHY_WRITE(sc, 0x1B, 0xD42E);
		PHY_WRITE(sc, 0x1C, 0xA3A3);
		break;

	case Typical_RGMII_3V3:
		PHY_WRITE(sc, 0x1B, 0xD414);
		PHY_WRITE(sc, 0x1C, 0x1615);
		PHY_WRITE(sc, 0x1B, 0xD416);
		PHY_WRITE(sc, 0x1C, 0x1515);
		PHY_WRITE(sc, 0x1B, 0xD418);
		PHY_WRITE(sc, 0x1C, 0x1600);
		PHY_WRITE(sc, 0x1B, 0xD41A);
		PHY_WRITE(sc, 0x1C, 0x1500);
		PHY_WRITE(sc, 0x1B, 0xD42E);
		PHY_WRITE(sc, 0x1C, 0x80A4);
		break;

	case Weak_RGMII_2V5:
		PHY_WRITE(sc, 0x1B, 0xD414);
		PHY_WRITE(sc, 0x1C, 0x0201);
		PHY_WRITE(sc, 0x1B, 0xD416);
		PHY_WRITE(sc, 0x1C, 0x0101);
		PHY_WRITE(sc, 0x1B, 0xD418);
		PHY_WRITE(sc, 0x1C, 0x0200);
		PHY_WRITE(sc, 0x1B, 0xD41A);
		PHY_WRITE(sc, 0x1C, 0x0100);
		PHY_WRITE(sc, 0x1B, 0xD42E);
		PHY_WRITE(sc, 0x1C, 0x2525);
		break;

	case Typical_RGMII_2V5:
		PHY_WRITE(sc, 0x1B, 0xD414);
		PHY_WRITE(sc, 0x1C, 0x0201);
		PHY_WRITE(sc, 0x1B, 0xD416);
		PHY_WRITE(sc, 0x1C, 0x0101);
		PHY_WRITE(sc, 0x1B, 0xD418);
		PHY_WRITE(sc, 0x1C, 0x0200);
		PHY_WRITE(sc, 0x1B, 0xD41A);
		PHY_WRITE(sc, 0x1C, 0x0100);
		PHY_WRITE(sc, 0x1B, 0xD42E);
		PHY_WRITE(sc, 0x1C, 0xFFFF);
		break;

	case Weak_RGMII_1V8:
		PHY_WRITE(sc, 0x1B, 0xD414);
		PHY_WRITE(sc, 0x1C, 0x0201);
		PHY_WRITE(sc, 0x1B, 0xD416);
		PHY_WRITE(sc, 0x1C, 0x0101);
		PHY_WRITE(sc, 0x1B, 0xD418);
		PHY_WRITE(sc, 0x1C, 0x0200);
		PHY_WRITE(sc, 0x1B, 0xD41A);
		PHY_WRITE(sc, 0x1C, 0x0100);
		PHY_WRITE(sc, 0x1B, 0xD42E);
		PHY_WRITE(sc, 0x1C, 0xC8C8);
		break;

	case Typical_RGMII_1V8:
		PHY_WRITE(sc, 0x1B, 0xD414);
		PHY_WRITE(sc, 0x1C, 0x1211);
		PHY_WRITE(sc, 0x1B, 0xD416);
		PHY_WRITE(sc, 0x1C, 0x1111);
		PHY_WRITE(sc, 0x1B, 0xD418);
		PHY_WRITE(sc, 0x1C, 0x1200);
		PHY_WRITE(sc, 0x1B, 0xD41A);
		PHY_WRITE(sc, 0x1C, 0x1100);
		PHY_WRITE(sc, 0x1B, 0xD42E);
		PHY_WRITE(sc, 0x1C, 0x7E7E);
		break;

	default:
		break;
	}
	return SUCCESS;
}

s16 RTL9010Ax_PHY_ready(struct mii_softc *sc)
{
	u32 mdio_data = 0;
	u32 timer = 4000; // It need to set '4ms timer' when first polling after power-on/hardware reset.
	do
	{
		PHY_WRITE(sc, 0x1f, 0x0a42);
		mdio_data = PHY_READ(sc, 0x10);
		mdio_data = mdio_data & 0x0007;
		timer--;
		DELAY(1);
		if (timer == 0)
		{
			return ERROR;
		}
	} while (mdio_data != 0x0003);
	return SUCCESS;
}
s16 RTL9010Ax_Get_PCS_status(struct mii_softc *sc, int SpeedType)
{
	// check PCS status
	u32 mdio_data = 0;
	s16 pcs_state = 0;

	PHY_WRITE(sc, 0x1f, 0xa60);			  // change page to 0xa60
	mdio_data = PHY_READ(sc, 0x10) & 0x00ff; // PCS State:page0xa60,reg0x10, bit7:0->PCS state
	if (mdio_data == 0xFF)
		return ERROR;
	if (SpeedType == Speed_100BaseT1)
	{
		switch (mdio_data)
		{
		case 0x40: // Disable Transmitter State
			DBGMSG(("disable transmitter state\r\n"));
			pcs_state = PCS_STATE_DISABLE_TRANSMITTER;
			break;
		case 0x41: // slave silent state
			DBGMSG(("slave silent state\r\n"));
			pcs_state = PCS_STATE_SLAVE_SILENT;
			break;
		case 0x42: // training state
			DBGMSG(("training state\r\n"));
			pcs_state = PCS_STATE_TRAINING_STATE;
			break;
		case 0x43: // SEND IDLE
			DBGMSG(("SEND IDLE state\r\n"));
			pcs_state = PCS_STATE_SEND_IDLE;
			break;
		case 0x44: // SEND IDLE or DATA
			DBGMSG(("SEND IDLE OR DATA state\r\n"));
			pcs_state = PCS_STATE_SEND_IDLE_OR_DATA;
			break;
		default:
			DBGMSG(("error\n"));
			pcs_state = ERROR;
			break;
		}
	}
	else if (SpeedType == Speed_1000BaseT1)
	{
		if ((mdio_data & 0x80) == 0x80)
		{
			DBGMSG(("LINK SYNCHRONIZATION state\r\n"));
			pcs_state = PCS_STATE_LINK_SYNCHRONIZATION;
		}
		else
		{
			switch (mdio_data)
			{
			case 0x31:
				DBGMSG(("SILENT WAIT state\r\n"));
				pcs_state = PCS_STATE_SILENT_WAIT;
				break;
			case 0x32:
				DBGMSG(("TRAINING state\r\n"));
				pcs_state = PCS_STATE_TRAINING_STATE;
				break;
			case 0x37:
				DBGMSG(("LINK UP state\r\n"));
				pcs_state = PCS_STATE_LINK_UP;
				break;
			default:
				DBGMSG(("error\n"));
				pcs_state = ERROR;
				break;
			}
		}
	}
	else
		pcs_state = ERROR;
	return pcs_state;
}
s16 RTL9010Ax_PCS_loopback(struct mii_softc *sc)
{
	u32 mdio_data = 0;
	mdio_data = PHY_READ(sc, 0x0);
	if (mdio_data == 0xFFFF)
		return ERROR;

	PHY_WRITE(sc, 0, BIT_SET(mdio_data, 14)); // set BMCR bit14=1-> enable PCS loopback

	return SUCCESS;
}
s16 RTL9010Ax_MDI_loopback(struct mii_softc *sc)
{
	u32 mdio_data = 0;

	mdio_data = PHY_READ(sc, 0x18);
	if (mdio_data == 0xFFFF)
		return ERROR;

	PHY_WRITE(sc, 0x18, BIT_SET(mdio_data, 10)); // set PHYCR bit10=1-> enable MDI loopback

	return SUCCESS;
}
s16 RTL9010Ax_Remote_loopback(struct mii_softc *sc)
{
	u32 mdio_data = 0;

	PHY_WRITE(sc, 0x1b, 0xc800);
	mdio_data = PHY_READ(sc, 0x1c); // IPGR1 address 0xc800
	if (mdio_data == 0xFFFF)
		return ERROR;

	BIT_CLR(mdio_data, 5);
	BIT_SET(mdio_data, 4); // set IPGR1 bit5:4=b'01

	PHY_WRITE(sc, 0x1b, 0xc800);
	PHY_WRITE(sc, 0x1c, mdio_data);

	return SUCCESS;
}
s16 RTL9010Ax_IOL_test(struct mii_softc *sc, u8 TestMode_selection, int SpeedType, int TestEnable) // Modified 2024/11, for FAE's request.
{
	u32 mdio_data = 0;

	if (TestEnable == 1)
	{ // Enable Test mode
		mdio_data = PHY_READ(sc, 0x09);
		if (mdio_data == 0xFFFF)
			return ERROR;

		if (SpeedType == Speed_1000BaseT1)
		{
			DBGMSG(("Speed_1000BaseT1\r\n"));
			switch (TestMode_selection)
			{

			case 1: // Test Mode1
				DBGMSG(("Test Mode 1\r\n"));
				PHY_WRITE(sc, 0x09, (mdio_data & 0x1FFF) | 0x0000); // set reg PHYCR bit15:13 = 000 (Normal operation)

				/* Output TX_TCLK to TEST_P/TEST_N setting: */
				PHY_WRITE(sc, 27, 0xbc52);
				PHY_WRITE(sc, 28, 0x40d3); // for MASTER, and would be 0x40D7 for SLAVE.

				if (RTL9010Ax_Disable_SSC(sc) == ERROR)
				{ // Remember to disable SSC function.
					return ERROR;
				}
				/* END */

				break;

			case 2: // Test Mode2
				DBGMSG(("Test Mode 2\r\n"));
				PHY_WRITE(sc, 0x09, (mdio_data & 0x1FFF) | 0x4000); // set reg PHYCR bit15:13 = 010
				break;

			case 4: // Test Mode4
				DBGMSG(("Test Mode 4\r\n"));
				/* Output TX_TCLK to TEST_P/TEST_N setting: */
				PHY_WRITE(sc, 27, 0xbc52);
				PHY_WRITE(sc, 28, 0x40d3); // for MASTER.

				if (RTL9010Ax_Disable_SSC(sc) == ERROR)
				{ // Remember to disable SSC function.
					return ERROR;
				}
				PHY_WRITE(sc, 0x09, (mdio_data & 0x1FFF) | 0x8000); // set reg PHYCR bit15:13 = 100
				break;

			case 5: // Test Mode5
				DBGMSG(("Test Mode 5\r\n"));
				PHY_WRITE(sc, 0x09, (mdio_data & 0x1FFF) | 0xa000); // set reg PHYCR bit15:13 = 101
				break;

			case 6: // Test Mode6
				DBGMSG(("Test Mode 6\r\n"));
				PHY_WRITE(sc, 0x09, (mdio_data & 0x1FFF) | 0xC000); // set reg PHYCR bit15:13 = 110
				break;

			default:
				PHY_WRITE(sc, 0x09, (mdio_data & 0x1FFF) | 0x0000); // set reg PHYCR bit15:13 = 000 (Normal operation)
				PHY_WRITE(sc, 27, 0xd012);
				PHY_WRITE(sc, 28, 0x0005); // turn on SSC as default setting.
				PHY_WRITE(sc, 27, 0xbc52);
				PHY_WRITE(sc, 28, 0x00c3); // set to default value.

				break;
			}
		}
		else if (SpeedType == Speed_100BaseT1)
		{
			DBGMSG(("Speed_100BaseT1\r\n"));
			PHY_WRITE(sc, 0x1f, 0xA59);
			mdio_data = PHY_READ(sc, 17);
			if (mdio_data == 0xFFFF)
				return ERROR;

			switch (TestMode_selection)
			{

			case 0: // Test Mode0 (Normal mode & Slave transmit timing jitter)
				DBGMSG(("Test Mode 0\r\n"));
				PHY_WRITE(sc, 17, (mdio_data & 0x1FFF) | 0x0000); // set reg PHYCR bit15:13 = 000
				PHY_WRITE(sc, 9, 0x0);							   // set role as slave.

				/* Output TX_TCLK to PTP_GPIO setting: */
				PHY_WRITE(sc, 27, 0xd42a);
				mdio_data = PHY_READ(sc, 28);
				BIT_CLR(mdio_data, 0);
				PHY_WRITE(sc, 28, mdio_data);

				PHY_WRITE(sc, 27, 0xbc5c);
				PHY_WRITE(sc, 28, 0x420F);

				PHY_WRITE(sc, 27, 0xbc52);
				PHY_WRITE(sc, 28, 0x11C3);

				PHY_WRITE(sc, 27, 0xd41e);
				PHY_WRITE(sc, 28, 0x802C);

				if (RTL9010Ax_Disable_SSC(sc) == ERROR)
				{ // Remember to disable SSC function.
					return ERROR;
				}
				/* END */

				break;

			case 1: // Test Mode1
				DBGMSG(("Test Mode 1\r\n"));
				PHY_WRITE(sc, 17, (mdio_data & 0x1FFF) | 0x2000); // set reg PHYCR bit15:13 = 001
				break;

			case 2: // Test Mode2
				DBGMSG(("Test Mode 2\r\n"));
				PHY_WRITE(sc, 17, (mdio_data & 0x1FFF) | 0x4000); // set reg PHYCR bit15:13 = 010
				break;

			case 4: // Test Mode4
				DBGMSG(("Test Mode 4\r\n"));
				PHY_WRITE(sc, 9, 0x800); // set as MASTER

				/* Output TX_TCLK to PTP_GPIO setting: */
				PHY_WRITE(sc, 27, 0xd42a);
				mdio_data = PHY_READ(sc, 28);
				BIT_CLR(mdio_data, 0);
				PHY_WRITE(sc, 28, mdio_data);

				PHY_WRITE(sc, 27, 0xbc5c);
				PHY_WRITE(sc, 28, 0x420F);

				PHY_WRITE(sc, 27, 0xbc52);
				PHY_WRITE(sc, 28, 0x11C3);

				PHY_WRITE(sc, 27, 0xd41e);
				PHY_WRITE(sc, 28, 0x802C);

				if (RTL9010Ax_Disable_SSC(sc) == ERROR)
				{ // Remember to disable SSC function.
					return ERROR;
				}
				/* END */

				PHY_WRITE(sc, 17, (mdio_data & 0x1FFF) | 0x8000); // set reg PHYCR bit15:13 = 100
				break;

			case 5: // Test Mode5
				DBGMSG(("Test Mode 5\r\n"));
				PHY_WRITE(sc, 17, (mdio_data & 0x1FFF) | 0xa000); // set reg PHYCR bit15:13 = 101
				break;

			default:										   // set to default value.
				PHY_WRITE(sc, 17, (mdio_data & 0x1FFF) | 0x0000); // set reg PHYCR bit15:13 = 000

				PHY_WRITE(sc, 27, 0xd012);
				PHY_WRITE(sc, 28, 0x0005); // turn on SSC as default setting.

				PHY_WRITE(sc, 27, 0xd42a);
				mdio_data = PHY_READ(sc, 28);
				BIT_SET(mdio_data, 0);
				PHY_WRITE(sc, 28, mdio_data);

				PHY_WRITE(sc, 27, 0xbc5c);
				PHY_WRITE(sc, 28, 0x400F);

				PHY_WRITE(sc, 27, 0xbc52);
				PHY_WRITE(sc, 28, 0x00c3);

				PHY_WRITE(sc, 27, 0xd41e);
				PHY_WRITE(sc, 28, 0x0004);

				break;
			}
		}

		else
			return ERROR;
	}

	else if (TestEnable == 0)
	{ // Disable Test mode
		DBGMSG(("Speed_1000BaseT1\r\n"));
		mdio_data = PHY_READ(sc, 0x09);
		if (mdio_data == 0xFFFF)
			return ERROR;
		if (SpeedType == Speed_1000BaseT1)
		{
			PHY_WRITE(sc, 0x09, (mdio_data & 0x1FFF) | 0x0000); // set reg PHYCR bit15:13 = 000 (Normal operation)
			PHY_WRITE(sc, 27, 0xd012);
			PHY_WRITE(sc, 28, 0x0005); // turn on SSC as default setting.
			PHY_WRITE(sc, 27, 0xbc52);
			PHY_WRITE(sc, 28, 0x00c3); // set to default value.
		}

		else if (SpeedType == Speed_100BaseT1)
		{
			DBGMSG(("Speed_100BaseT1\r\n"));
			PHY_WRITE(sc, 0x1f, 0xA59);
			mdio_data = PHY_READ(sc, 17);
			if (mdio_data == 0xFFFF)
				return ERROR;
			PHY_WRITE(sc, 17, (mdio_data & 0x1FFF) | 0x0000); // set reg PHYCR bit15:13 = 000
			PHY_WRITE(sc, 27, 0xd012);
			PHY_WRITE(sc, 28, 0x0005); // turn on SSC as default setting.

			PHY_WRITE(sc, 27, 0xd42a);
			mdio_data = PHY_READ(sc, 28);
			BIT_SET(mdio_data, 0);
			PHY_WRITE(sc, 28, mdio_data);

			PHY_WRITE(sc, 27, 0xbc5c);
			PHY_WRITE(sc, 28, 0x400F);

			PHY_WRITE(sc, 27, 0xbc52);
			PHY_WRITE(sc, 28, 0x00c3);

			PHY_WRITE(sc, 27, 0xd41e);
			PHY_WRITE(sc, 28, 0x0004);
		}
	}
	return SUCCESS;
}

s16 RTL9010Ax_Disable_SSC(struct mii_softc *sc)
{ // 2024/11 added for FAE's request.

	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1B, 0xD012);			  // SSCCR
	mdio_data = PHY_READ(sc, 0x1C) & 0xFFFA; // set bit[2] & bit[0] = 0
	PHY_WRITE(sc, 0x1C, mdio_data);

	return SUCCESS;
}

s16 RTL9010Ax_ISR_SEL(struct mii_softc *sc, u16 DVDDIO_Sel) // 2024/11 added for FAE's request.
{
	u16 mdio_data = 0;

	switch (DVDDIO_Sel)
	{
	case EXTPWR_1V8:
		PHY_WRITE(sc, 31, 0xA4C);
		mdio_data = PHY_READ(sc, 18) & 0xC7FF;
		PHY_WRITE(sc, 18, mdio_data | 0x2000);
		break;

	case EXTPWR_2V5:
		PHY_WRITE(sc, 31, 0xA4C);
		mdio_data = PHY_READ(sc, 18) & 0xC7FF;
		PHY_WRITE(sc, 18, mdio_data | 0x0800);
		break;

	case EXTPWR_3V3:
		PHY_WRITE(sc, 31, 0xA4C);
		mdio_data = PHY_READ(sc, 18) & 0xC7FF;
		PHY_WRITE(sc, 18, mdio_data | 0x1000);
		break;

	default:
		break;
	}

	return SUCCESS;
}

s16 RTL9010Ax_RGMII_delay(struct mii_softc *sc, u16 Direc_delay_Speed) // 2024/11 added for FAE's request.
{
	u16 mdio_data = 0;

	switch (Direc_delay_Speed)
	{
	case RXC_delay_100T1: // Same as RXC_delay_1000T1
		PHY_WRITE(sc, 0x1B, 0xD04A);
		mdio_data = PHY_READ(sc, 0x1C) & 0xFFFB;
		PHY_WRITE(sc, 0x1C, (mdio_data | 0x0004));
		// bit[2] can be set to '1'for 2ns delay.

		break;

	case TXC_delay_100T1:
		PHY_WRITE(sc, 0x1B, 0xD082);
		mdio_data = PHY_READ(sc, 0x1C);
		if (mdio_data == 0xFFFF)
			return ERROR;
		BIT_CLR(mdio_data, 7);
		PHY_WRITE(sc, 0x1C, mdio_data);
		// Step 1: bit[7] set to '0' for 100M_RGMII_TXC_timing_delay_en.

		PHY_WRITE(sc, 0x1B, 0xD082);
		mdio_data = PHY_READ(sc, 0x1C) & 0x3FFF;
		PHY_WRITE(sc, 0x1C, (mdio_data | 0x4000));
		// Step 2: bit[15:14] can be set to 2'b00(1ns), 2'b01(2ns) and 2'b10(3ns) delay; this example is 2ns delay.
		// Note that set to 2'b11 means no delay.

		PHY_WRITE(sc, 0x1B, 0xD082);
		BIT_SET(mdio_data, 7);
		PHY_WRITE(sc, 0x1C, mdio_data);
		// Step 3: bit[7] set to '1' for 100M_RGMII_TXC_timing_delay_en.

		break;

	case RXC_delay_1000T1: // Same as RXC_delay_100T1
		PHY_WRITE(sc, 0x1B, 0xD04A);
		mdio_data = PHY_READ(sc, 0x1C) & 0xFFFB;
		PHY_WRITE(sc, 0x1C, (mdio_data | 0x0004));
		// bit[2] can be set to '1' for 2ns delay.

		break;

	case TXC_delay_1000T1:
		PHY_WRITE(sc, 0x1B, 0xD084);
		mdio_data = PHY_READ(sc, 0x1C);
		if (mdio_data == 0xFFFF)
			return ERROR;
		BIT_CLR(mdio_data, 7);
		PHY_WRITE(sc, 0x1C, mdio_data);
		// Step 1: bit[7] set to '0' for 1000M_RGMII_TXC_nodelay_en.

		PHY_WRITE(sc, 0x1B, 0xD082);
		mdio_data = PHY_READ(sc, 0x1C) & 0xFFFC;
		PHY_WRITE(sc, 0x1C, (mdio_data | 0x0003));
		// Step 2: bit[1:0] of 0xD082 is to adjust TXC speed, it is recommended to set as 2'b11 for more stability.

		PHY_WRITE(sc, 0x1B, 0xD084);
		mdio_data = PHY_READ(sc, 0x1C) & 0x3FFF;
		PHY_WRITE(sc, 0x1C, (mdio_data | 0x4000));
		// Step 3: bit[15:14] of 0xD084 can be set to 2'b00(1ns), 2'b01(2ns) and 2'b10(3ns) delay; this example is 2ns delay.
		// Note that set to 2'b11 means no delay.

		PHY_WRITE(sc, 0x1B, 0xD084);
		PHY_WRITE(sc, 0x1C, (mdio_data | 0x0007));
		// Step 4: bit[2:0] should be set to 3'b111 for delay enabled.

		break;

	default:
		break;
	}

	return SUCCESS;
}

/*PTP functions:*/
s16 RTL9010Ax_PTP_EN_Setting(struct mii_softc *sc, u8 RS_TS_insertion_en, u8 PTP_VLAN_EN, u8 UDP_CHKSUMupdate, u8 P_DRFU_2STEP_INS_EN, u8 P_DR_2STEP_INS_EN, u8 DR_2STEP_INS_EN, u8 FU_2STEP_INS_EN, u8 P_DR_1STEP_EN, u8 SYNC_1STEP_EN)
{
	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1B, 0xE400);
	mdio_data = PHY_READ(sc, 0x1C); // Read PTP_CTL address
	if (mdio_data == 0xFFFF || mdio_data == 0x0)
		return ERROR;

	mdio_data = 0x403F; // Set PTP enable and related protocols supporting
	// bit[0]:PTP_Enable must be set before excuting any PTP related function.

	if (RS_TS_insertion_en == 1)
		BIT_SET(mdio_data, 15);
	if (PTP_VLAN_EN == 1)
		BIT_SET(mdio_data, 13);
	if (UDP_CHKSUMupdate == 1)
		BIT_SET(mdio_data, 12);
	if (P_DRFU_2STEP_INS_EN == 1)
		BIT_SET(mdio_data, 11);
	if (P_DR_2STEP_INS_EN)
		BIT_SET(mdio_data, 10);
	if (DR_2STEP_INS_EN == 1)
		BIT_SET(mdio_data, 9);
	if (FU_2STEP_INS_EN == 1)
		BIT_SET(mdio_data, 8);
	if (P_DR_1STEP_EN == 1)
		BIT_SET(mdio_data, 7);
	if (SYNC_1STEP_EN == 1)
		BIT_SET(mdio_data, 6);

	PHY_WRITE(sc, 0x1B, 0xE400);
	PHY_WRITE(sc, 0x1C, mdio_data); // PHY PTP function setting

	// software reset is necessary to make PTP function work
	if (RTL9010Ax_Soft_Reset(sc) == ERROR)
	{
		return ERROR;
	}
	return SUCCESS;
}

s16 RTL9010Ax_PTP_Disable(struct mii_softc *sc)
{
	PHY_WRITE(sc, 0x1B, 0xE400);
	PHY_WRITE(sc, 0x1C, 0x6000); // PHY PTP disable and set default value

	if (RTL9010Ax_Soft_Reset(sc) == ERROR)
	{
		return ERROR;
	}
	return SUCCESS;
}

s16 RTL9010Ax_PTP_TS_Read(struct mii_softc *sc, u8 trxts_instance_sel, u8 trxts_msgtype_sel, u8 trxts_sel, u64 *ptp_trx_ts_s, u32 *ptp_trx_ts_ns, u64 *local_trx_ts_s, u32 *local_trx_ts_ns)
{
	u16 mdio_data1 = 0;
	u16 mdio_data2 = 0;
	u16 ptp_trx_ts_ns_lo = 0, ptp_trx_ts_ns_hi = 0, ptp_trx_ts_s_lo = 0, ptp_trx_ts_s_mi = 0, ptp_trx_ts_s_hi = 0;
	u16 local_trx_ts_ns_lo = 0, local_trx_ts_ns_hi = 0, local_trx_ts_s_lo = 0, local_trx_ts_s_mi = 0, local_trx_ts_s_hi = 0;

	PHY_WRITE(sc, 0x1B, 0xE430);
	mdio_data2 = PHY_READ(sc, 0x1C); // Read PTP_TRX_TS_CTL address
	if (mdio_data2 == 0xFFFF)
		return ERROR;

	PHY_WRITE(sc, 0x1B, 0xE432);
	mdio_data1 = PHY_READ(sc, 0x1C); // Read PTP_TRX_TS_STA address

	if (trxts_instance_sel == 1)
	{ // instance1
		if (trxts_sel == 0)
		{ // Tx
			if (trxts_msgtype_sel == 0)
			{ // sync
				if (BIT_TST(mdio_data1, 15))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
			else if (trxts_msgtype_sel == 1)
			{ // delay_request
				if (BIT_TST(mdio_data1, 14))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
			else if (trxts_msgtype_sel == 2)
			{ // pdelay_request
				if (BIT_TST(mdio_data1, 13))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
			else
			{ // pdelay_response
				if (BIT_TST(mdio_data1, 12))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
		}
		else
		{ // Rx
			if (trxts_msgtype_sel == 0)
			{ // sync
				if (BIT_TST(mdio_data1, 11))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
			else if (trxts_msgtype_sel == 1)
			{ // delay_request
				if (BIT_TST(mdio_data1, 10))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
			else if (trxts_msgtype_sel == 2)
			{ // pdelay_request
				if (BIT_TST(mdio_data1, 9))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
			else
			{ // pdelay_response
				if (BIT_TST(mdio_data1, 8))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
		}
	}
	else
	{ // instance0
		if (trxts_sel == 0)
		{ // Tx
			if (trxts_msgtype_sel == 0)
			{ // sync
				if (BIT_TST(mdio_data1, 7))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
			else if (trxts_msgtype_sel == 1)
			{ // delay_request
				if (BIT_TST(mdio_data1, 6))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
			else if (trxts_msgtype_sel == 2)
			{ // pdelay_request
				if (BIT_TST(mdio_data1, 5))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
			else
			{ // pdelay_response
				if (BIT_TST(mdio_data1, 4))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
		}
		else
		{ // Rx
			if (trxts_msgtype_sel == 0)
			{ // sync
				if (BIT_TST(mdio_data1, 3))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
			else if (trxts_msgtype_sel == 1)
			{ // delay_request
				if (BIT_TST(mdio_data1, 2))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
			else if (trxts_msgtype_sel == 2)
			{ // pdelay_request
				if (BIT_TST(mdio_data1, 1))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
			else
			{ // pdelay_response
				if (BIT_TST(mdio_data1, 0))
				{
					DBGMSG(("The read timestamp value is valid\r\n"));
				}
				else
				{
					DBGMSG(("The read timestamp value is invalid\r\n"));
				}
			}
		}
	}

	PHY_WRITE(sc, 0x1B, 0xE430);
	mdio_data2 &= 0x0050; // clear previous settings
	mdio_data2 = ((mdio_data2) | (trxts_instance_sel) << 5 | (trxts_msgtype_sel) << 2 | (trxts_sel) << 1 | 1);
	// Set bit[0] to issue a read
	PHY_WRITE(sc, 0x1C, mdio_data2);

	PHY_WRITE(sc, 0x1B, 0xE446);
	ptp_trx_ts_ns_lo = PHY_READ(sc, 0x1C);
	PHY_WRITE(sc, 0x1B, 0xE448);
	ptp_trx_ts_ns_hi = PHY_READ(sc, 0x1C);
	PHY_WRITE(sc, 0x1B, 0xE44A);
	ptp_trx_ts_s_lo = PHY_READ(sc, 0x1C);
	PHY_WRITE(sc, 0x1B, 0xE44C);
	ptp_trx_ts_s_mi = PHY_READ(sc, 0x1C);
	PHY_WRITE(sc, 0x1B, 0xE44E);
	ptp_trx_ts_s_hi = PHY_READ(sc, 0x1C);

	*ptp_trx_ts_s = (uint64_t)ptp_trx_ts_s_lo | ((uint64_t)ptp_trx_ts_s_mi) << 16 | ((uint64_t)ptp_trx_ts_s_hi) << 32;
	*ptp_trx_ts_ns = (uint32_t)ptp_trx_ts_ns_lo | ((uint32_t)ptp_trx_ts_ns_hi) << 16;

	PHY_WRITE(sc, 0x1B, 0xE450);
	local_trx_ts_ns_lo = PHY_READ(sc, 0x1C);
	PHY_WRITE(sc, 0x1B, 0xE452);
	local_trx_ts_ns_hi = PHY_READ(sc, 0x1C);
	PHY_WRITE(sc, 0x1B, 0xE454);
	local_trx_ts_s_lo = PHY_READ(sc, 0x1C);
	PHY_WRITE(sc, 0x1B, 0xE456);
	local_trx_ts_s_mi = PHY_READ(sc, 0x1C);
	PHY_WRITE(sc, 0x1B, 0xE458);
	local_trx_ts_s_hi = PHY_READ(sc, 0x1C);

	*local_trx_ts_s = (uint64_t)local_trx_ts_s_lo | ((uint64_t)local_trx_ts_s_mi) << 16 | ((uint64_t)local_trx_ts_s_hi) << 32;
	*local_trx_ts_ns = (uint32_t)local_trx_ts_ns_lo | ((uint32_t)local_trx_ts_ns_hi) << 16;

	return SUCCESS;
}

s16 RTL9010Ax_PTP_Clock_Direct_Read(struct mii_softc *sc, u8 ptp_target_timer_sel, u64 *ptp_cfg_s, u32 *ptp_cfg_ns)
{
	u16 mdio_data = 0;
	u16 ptp_cfg_ns_lo = 0, ptp_cfg_ns_hi = 0;
	u16 ptp_cfg_s_lo = 0, ptp_cfg_s_mi = 0, ptp_cfg_s_hi = 0;

	PHY_WRITE(sc, 0x1B, 0xE410);
	mdio_data = PHY_READ(sc, 0x1C); // Read PTP_CLK_CFG address
	if (mdio_data == 0xFFFF)
		return ERROR;

	mdio_data &= 0x0070; // clear previous settings
	mdio_data |= 0x0004; // set direct read
	mdio_data = ((mdio_data) | (ptp_target_timer_sel) << 7 | 1);
	// Set bit[0] to activate the parameters

	PHY_WRITE(sc, 0x1B, 0xE410);
	PHY_WRITE(sc, 0x1C, mdio_data); // Write PTP_CLK_CFG for direct read

	PHY_WRITE(sc, 0x1B, 0xE412);
	ptp_cfg_ns_lo = PHY_READ(sc, 0x1C);
	PHY_WRITE(sc, 0x1B, 0xE414);
	ptp_cfg_ns_hi = PHY_READ(sc, 0x1C);
	PHY_WRITE(sc, 0x1B, 0xE416);
	ptp_cfg_s_lo = PHY_READ(sc, 0x1C);
	PHY_WRITE(sc, 0x1B, 0xE418);
	ptp_cfg_s_mi = PHY_READ(sc, 0x1C);
	PHY_WRITE(sc, 0x1B, 0xE41A);
	ptp_cfg_s_hi = PHY_READ(sc, 0x1C);

	*ptp_cfg_s = (uint64_t)ptp_cfg_s_lo | ((uint64_t)ptp_cfg_s_mi) << 16 | ((uint64_t)ptp_cfg_s_hi) << 32;
	*ptp_cfg_ns = (uint32_t)ptp_cfg_ns_lo | ((uint32_t)ptp_cfg_ns_hi) << 16;

	return SUCCESS;
}

s16 RTL9010Ax_PTP_Clock_Direct_Write(struct mii_softc *sc, u8 ptp_target_timer_sel, u16 ptp_cfg_s_hi, u16 ptp_cfg_s_mi, u16 ptp_cfg_s_lo, u16 ptp_cfg_ns_hi, u16 ptp_cfg_ns_lo)
{
	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1B, 0xE410);
	mdio_data = PHY_READ(sc, 0x1C); // Read PTP_CLK_CFG address
	if (mdio_data == 0xFFFF)
		return ERROR;

	mdio_data &= 0x0070; // clear previous settings
	mdio_data |= 0x0006; // set direct write
	mdio_data = ((mdio_data) | (ptp_target_timer_sel) << 7 | 1);
	// Set bit[0] to activate the parameters

	PHY_WRITE(sc, 0x1B, 0xE412);
	PHY_WRITE(sc, 0x1C, ptp_cfg_ns_lo);
	PHY_WRITE(sc, 0x1B, 0xE414);
	PHY_WRITE(sc, 0x1C, ptp_cfg_ns_hi);
	PHY_WRITE(sc, 0x1B, 0xE416);
	PHY_WRITE(sc, 0x1C, ptp_cfg_s_lo);
	PHY_WRITE(sc, 0x1B, 0xE418);
	PHY_WRITE(sc, 0x1C, ptp_cfg_s_mi);
	PHY_WRITE(sc, 0x1B, 0xE41A);
	PHY_WRITE(sc, 0x1C, ptp_cfg_s_hi);

	PHY_WRITE(sc, 0x1B, 0xE410);
	PHY_WRITE(sc, 0x1C, mdio_data); // Write PTP_CLK_CFG for direct write

	return SUCCESS;
}

s16 RTL9010Ax_PTP_Clock_Increment_Step(struct mii_softc *sc, u8 ptp_target_timer_sel, u16 ptp_cfg_s_hi, u16 ptp_cfg_s_mi, u16 ptp_cfg_s_lo, u16 ptp_cfg_ns_hi, u16 ptp_cfg_ns_lo)
{
	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1B, 0xE410);
	mdio_data = PHY_READ(sc, 0x1C); // Read PTP_CLK_CFG address
	if (mdio_data == 0xFFFF)
		return ERROR;

	mdio_data &= 0x0070; // clear previous settings
	mdio_data |= 0x0008; // set increment step
	mdio_data = ((mdio_data) | (ptp_target_timer_sel) << 7 | 1);
	// Set bit[0] to activate the parameters

	PHY_WRITE(sc, 0x1B, 0xE412);
	PHY_WRITE(sc, 0x1C, ptp_cfg_ns_lo);
	PHY_WRITE(sc, 0x1B, 0xE414);
	PHY_WRITE(sc, 0x1C, ptp_cfg_ns_hi);
	PHY_WRITE(sc, 0x1B, 0xE416);
	PHY_WRITE(sc, 0x1C, ptp_cfg_s_lo);
	PHY_WRITE(sc, 0x1B, 0xE418);
	PHY_WRITE(sc, 0x1C, ptp_cfg_s_mi);
	PHY_WRITE(sc, 0x1B, 0xE41A);
	PHY_WRITE(sc, 0x1C, ptp_cfg_s_hi);

	PHY_WRITE(sc, 0x1B, 0xE410);
	PHY_WRITE(sc, 0x1C, mdio_data); // Write PTP_CLK_CFG for increment step

	return SUCCESS;
}

s16 RTL9010Ax_PTP_Clock_Decrement_Step(struct mii_softc *sc, u8 ptp_target_timer_sel, u16 ptp_cfg_s_hi, u16 ptp_cfg_s_mi, u16 ptp_cfg_s_lo, u16 ptp_cfg_ns_hi, u16 ptp_cfg_ns_lo)
{
	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1B, 0xE410);
	mdio_data = PHY_READ(sc, 0x1C); // Read PTP_CLK_CFG address
	if (mdio_data == 0xFFFF)
		return ERROR;

	mdio_data &= 0x0070; // clear previous settings
	mdio_data |= 0x000A; // set decrement step
	mdio_data = ((mdio_data) | (ptp_target_timer_sel) << 7 | 1);
	// Set bit[0] to activate the parameters

	PHY_WRITE(sc, 0x1B, 0xE412);
	PHY_WRITE(sc, 0x1C, ptp_cfg_ns_lo);
	PHY_WRITE(sc, 0x1B, 0xE414);
	PHY_WRITE(sc, 0x1C, ptp_cfg_ns_hi);
	PHY_WRITE(sc, 0x1B, 0xE416);
	PHY_WRITE(sc, 0x1C, ptp_cfg_s_lo);
	PHY_WRITE(sc, 0x1B, 0xE418);
	PHY_WRITE(sc, 0x1C, ptp_cfg_s_mi);
	PHY_WRITE(sc, 0x1B, 0xE41A);
	PHY_WRITE(sc, 0x1C, ptp_cfg_s_hi);

	PHY_WRITE(sc, 0x1B, 0xE410);
	PHY_WRITE(sc, 0x1C, mdio_data); // Write PTP_CLK_CFG for decrement step

	return SUCCESS;
}

s16 RTL9010Ax_PTP_Clock_Rate_Read(struct mii_softc *sc, u8 ptp_target_timer_sel, u16 *ptp_cfg_ns_hi, u16 *ptp_cfg_ns_lo)
{
	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1B, 0xE410);
	mdio_data = PHY_READ(sc, 0x1C); // Read PTP_CLK_CFG address
	if (mdio_data == 0xFFFF)
		return ERROR;

	mdio_data &= 0x0070; // clear previous settings
	mdio_data |= 0x000C; // set rate read
	mdio_data = ((mdio_data) | (ptp_target_timer_sel) << 7 | 1);
	// Set bit[0] to activate the parameters

	PHY_WRITE(sc, 0x1B, 0xE410);
	PHY_WRITE(sc, 0x1C, mdio_data); // Write PTP_CLK_CFG for rate read

	// rate is only use bit[24:0], bit[24] is signed bit and extended to bit[29] when read.
	PHY_WRITE(sc, 0x1B, 0xE412);
	*ptp_cfg_ns_lo = PHY_READ(sc, 0x1C); // Read rate adjustment multiplier field[15:0]
	PHY_WRITE(sc, 0x1B, 0xE414);
	*ptp_cfg_ns_hi = PHY_READ(sc, 0x1C); // Read rate adjustment multiplier field[24:16]

	return SUCCESS;
}

s16 RTL9010Ax_PTP_Clock_Rate_Write(struct mii_softc *sc, u8 ptp_target_timer_sel, u16 ptp_cfg_ns_hi, u16 ptp_cfg_ns_lo)
{
	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1B, 0xE410);
	mdio_data = PHY_READ(sc, 0x1C); // Read PTP_CLK_CFG address
	if (mdio_data == 0xFFFF)
		return ERROR;

	mdio_data &= 0x0070; // clear previous settings
	mdio_data |= 0x000E; // set rate write
	mdio_data = ((mdio_data) | (ptp_target_timer_sel) << 7 | 1);
	// Set bit[0] to activate the parameters

	PHY_WRITE(sc, 0x1B, 0xE412);
	PHY_WRITE(sc, 0x1C, ptp_cfg_ns_lo); // Write rate adjustment multiplier field[15:0]
	PHY_WRITE(sc, 0x1B, 0xE414);
	PHY_WRITE(sc, 0x1C, ptp_cfg_ns_hi); // Write rate adjustment multiplier field[24:16]

	PHY_WRITE(sc, 0x1B, 0xE410);
	PHY_WRITE(sc, 0x1C, mdio_data); // Write PTP_CLK_CFG for rate write

	return SUCCESS;
}

s16 RTL9010Ax_PTP_TAI_Presentation_Time_Set(struct mii_softc *sc, u64 ptp_tai_pt_s, u32 ptp_tai_pt_ns)
{
	u16 ptp_tai_pt_s_hi, ptp_tai_pt_s_lo = 0;
	u16 ptp_tai_pt_ns_hi, ptp_tai_pt_ns_lo = 0;

	ptp_tai_pt_s_hi = (ptp_tai_pt_s >> 16) & 0xFFFF;
	ptp_tai_pt_s_lo = ptp_tai_pt_s & 0xFFFF;
	ptp_tai_pt_ns_hi = (ptp_tai_pt_ns >> 16) & 0xFFFF;
	ptp_tai_pt_ns_lo = ptp_tai_pt_ns & 0xFFFF;

	PHY_WRITE(sc, 0x1B, 0xE426);
	PHY_WRITE(sc, 0x1C, ptp_tai_pt_ns_lo); // Write TAI ns Low for Trigger Generate target time

	PHY_WRITE(sc, 0x1B, 0xE428);
	PHY_WRITE(sc, 0x1C, ptp_tai_pt_ns_hi); // Write TAI ns High for Trigger Generate target time

	PHY_WRITE(sc, 0x1B, 0xE42A);
	PHY_WRITE(sc, 0x1C, ptp_tai_pt_s_lo); // Write TAI s Low for Trigger Generate target time

	PHY_WRITE(sc, 0x1B, 0xE42C);
	PHY_WRITE(sc, 0x1C, ptp_tai_pt_s_hi); // Write TAI s High for Trigger Generate target time

	return SUCCESS;
}

s16 RTL9010Ax_PTP_TAI_TriggerGen(struct mii_softc *sc, u8 ref_timer_sel, u8 trig_mod_sel, u8 trig_iflate, u8 pulse_dc, u8 pulse_amt_unit, u16 pulse_amt)
{
	// presetting TAI presentation time by RTL9010Ax_PTP_TAI_Presentation_Time_Set() before using this function
	u16 mdio_data1 = 0;
	u16 mdio_data2 = 0;

	PHY_WRITE(sc, 0x1B, 0xE420);
	mdio_data1 = PHY_READ(sc, 0x1C); // Read PTP_TAI_CFG address
	if (mdio_data1 == 0xFFFF)
		return ERROR;

	mdio_data1 &= 0x0078; // clear previous settings
	mdio_data1 |= 0x0003; // set tai_func_sel to 2'b01 : Trigger Generate

	mdio_data1 = mdio_data1 | (ref_timer_sel) << 10 | (trig_mod_sel) << 8 | (trig_iflate) << 7;
	mdio_data2 = mdio_data2 | (pulse_dc) << 12 | (pulse_amt_unit) << 10 | pulse_amt;

	PHY_WRITE(sc, 0x1B, 0xE422);
	PHY_WRITE(sc, 0x1C, mdio_data2); // Write trigger generate config

	PHY_WRITE(sc, 0x1B, 0xE420);
	PHY_WRITE(sc, 0x1C, mdio_data1); // Write trigger generate setting

	return SUCCESS;
}

s16 RTL9010Ax_PTP_TAI_EventCap(struct mii_softc *sc, u8 ref_timer_sel, u8 evnt_rf_det, u8 evnt_overwr_en)
{
	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1B, 0xE420);
	mdio_data = PHY_READ(sc, 0x1C); // Read PTP_TAI_CFG address
	if (mdio_data == 0xFFFF)
		return ERROR;

	mdio_data &= 0x0398; // clear previous settings
	mdio_data |= 0x0005; // set tai_func_sel to 2'b10 : Event Capture

	mdio_data = mdio_data | (ref_timer_sel) << 10 | (evnt_rf_det) << 6 | (evnt_overwr_en) << 5;

	PHY_WRITE(sc, 0x1B, 0xE420);
	PHY_WRITE(sc, 0x1C, mdio_data); // Write event capture setting

	return SUCCESS;
}

s16 RTL9010Ax_PTP_TAI_TS_Read(struct mii_softc *sc, u32 *ptp_tai_ts_s, u32 *ptp_tai_ts_ns)
{
	u16 mdio_data1 = 0;
	u16 mdio_data2 = 0;
	u16 ptp_tai_ts_ns_lo = 0, ptp_tai_ts_ns_hi = 0;
	u16 ptp_tai_ts_s_lo = 0, ptp_tai_ts_s_hi = 0;

	PHY_WRITE(sc, 0x1B, 0xE424);
	mdio_data1 = PHY_READ(sc, 0x1C); // Read PTP_TAI_STA address
	if (mdio_data1 == 0xFFFF)
		return ERROR;

	if (BIT_TST(mdio_data1, 13))
	{
		DBGMSG(("The read TAI timestamp value is valid\r\n"));
	}
	else
	{
		DBGMSG(("The read TAI timestamp value is invalid\r\n"));
	}

	PHY_WRITE(sc, 0x1B, 0xE420);
	mdio_data2 = PHY_READ(sc, 0x1C); // Read PTP_TAI_CFG address

	mdio_data2 &= 0x0FF8; // clear previous settings
	mdio_data2 |= 0x0007; // set tai_func_sel to 2'b11 : Trigger start time/Event timestamp read

	PHY_WRITE(sc, 0x1B, 0xE420);
	PHY_WRITE(sc, 0x1C, mdio_data2); // Write TAI timestamp read setting

	PHY_WRITE(sc, 0x1B, 0xE426);
	ptp_tai_ts_ns_lo = PHY_READ(sc, 0x1C); // Read TAI ns Low for Trigger start time/Event capture time
	PHY_WRITE(sc, 0x1B, 0xE428);
	ptp_tai_ts_ns_hi = PHY_READ(sc, 0x1C); // Read TAI ns High for Trigger start time/Event capture time
	PHY_WRITE(sc, 0x1B, 0xE42A);
	ptp_tai_ts_s_lo = PHY_READ(sc, 0x1C); // Read TAI s Low for Trigger start time/Event capture time
	PHY_WRITE(sc, 0x1B, 0xE42C);
	ptp_tai_ts_s_hi = PHY_READ(sc, 0x1C); // Read TAI s High for Trigger start time/Event capture time

	*ptp_tai_ts_s = (uint32_t)ptp_tai_ts_s_lo | ((uint32_t)ptp_tai_ts_s_hi) << 16;
	*ptp_tai_ts_ns = (uint32_t)ptp_tai_ts_ns_lo | ((uint32_t)ptp_tai_ts_ns_hi) << 16;

	return SUCCESS;
}

s16 RTL9010Ax_PTP_TAI_Disable(struct mii_softc *sc)
{
	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1B, 0xE420);
	mdio_data = PHY_READ(sc, 0x1C); // Read PTP_TAI_CFG address
	if (mdio_data == 0xFFFF)
		return ERROR;

	PHY_WRITE(sc, 0x1B, 0xE420);
	PHY_WRITE(sc, 0x1C, 0x0001); // set tai_func_sel to 2'b00 : Disable function

	return SUCCESS;
}

s16 RTL9010Ax_PTP_Configure_TAI_pin(struct mii_softc *sc)
{
	u16 mdio_data = 0;

	PHY_WRITE(sc, 0x1B, 0xD42A);
	mdio_data = PHY_READ(sc, 0x1C); // Read GPIO setting
	if (mdio_data == 0xFFFF)
		return ERROR;

	mdio_data &= 0x0; // Set GPIO act as PTP_GPIO pin

	PHY_WRITE(sc, 0x1B, 0xD42A);
	PHY_WRITE(sc, 0x1C, mdio_data); // Write GPIO setting

	return SUCCESS;
}

void RTL9010Ax_InitSgmii(struct mii_softc *sc)
{
	s16 ret;
	if(RTL9010Ax_PHY_ready(sc) == SUCCESS)
	{
		printf("RTL9010Ax_PHY_ready success\n");
		ret = RTL9010Ax_Initial_with_NWAY_TC10_SGMII_Configuration(sc);
		if(ret == SUCCESS)
		{
			printf("RTL9010Ax_Initial_with_NWAY_TC10_SGMII_Configuration success\n");
			PHY_WRITE(sc, 27, 0xcc04);
			PHY_WRITE(sc, 28, 0x7180);
			RTL9010Ax_Sleep_initial(sc);
			RTL9010Ax_Enable_rwake(sc);
			RTL9010Ax_Enable_lwake_to_rwake(sc);
		}
		else
		{
			printf("RTL9010Ax_Initial_with_NWAY_TC10_SGMII_Configuration fail\n");
		}
	}
	else
	{
		printf("RTL9010Ax_PHY_ready fail\n");
	}

}

void RTL9010Ax_InitRgmii(struct mii_softc *sc)
{
	printf("RTL9010Ax_InitRgmii\n");
	s16 ret;
	u16 mdio_data=0;

	if(RTL9010Ax_PHY_ready(sc) == SUCCESS)
	{
		ret = RTL9010Ax_Initial_Configuration(sc);
		if(ret == SUCCESS)
		{
			printf("RTL9010Ax_PHY_ready success\n");
			ret = RTL9010Ax_Initial_Configuration_Check(sc);
			if(ret != SUCCESS)
			{
				printf("RTL9010Ax_Initial_Configuration_Check failed\n");
			}
			else
			{
				printf("RTL9010Ax_Initial_Configuration_Check success\n");
				PHY_WRITE(sc, 0x1f, 0x0a4c); // select page to 0xA4C
				mdio_data = PHY_READ(sc, 0x12);
				mdio_data |= 0x2000; // IO_Power DVDD 1.8V
				PHY_WRITE(sc, 0x12, mdio_data);
				RTL9010Ax_RGMII_delay(sc, RXC_delay_1000T1);
				RTL9010Ax_RGMII_delay(sc, TXC_delay_1000T1);
				if(RTL9010Ax_Soft_Reset(sc) != SUCCESS)
				{
					printf("RTL9010Ax_Soft_Reset failed\n");
				}
				else
				{
					printf("RTL9010Ax_Soft_Reset success\n");
				}

			}
		}
		else
		{
			printf("RTL9010Ax_Initial_Configuration failed\n");
		}
	}
	else
	{
		printf("RTL9010Ax_PHY_ready failed\n");
	}
}





void RTL9010Ax_MmdTest(struct mii_softc *sc)
{
	int val;
	val = PHY_READEXT(sc, 1, 0);
	printf("RTL9010Ax_MmdTest, devad 1, reg0 value: 0x%x\n", val);
	val = PHY_READEXT(sc, 1, 1);
	printf("RTL9010Ax_MmdTest, devad 1, reg1 value: 0x%x\n", val);
	val = PHY_READEXT(sc, 1, 2);
	printf("RTL9010Ax_MmdTest, devad 1, reg2 value: 0x%x\n", val);
	val = PHY_READEXT(sc, 1, 3);
	printf("RTL9010Ax_MmdTest, devad 1, reg3 value: 0x%x\n", val);
	PHY_WRITEEXT(sc, 1, 0, 1);
	val = PHY_READEXT(sc, 1, 0);
	printf("RTL9010Ax_MmdTest, devad 1, reg0 value after write: 0x%x\n", val);
}

/*END*/
