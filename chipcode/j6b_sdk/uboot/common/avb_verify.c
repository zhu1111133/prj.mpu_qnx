/*
 * (C) Copyright 2018, Linaro Limited
 *
 * SPDX-License-Identifier:	GPL-2.0+
 */

#include <avb_verify.h>
#include <blk.h>
#include <cpu_func.h>
#include <image.h>
#include <malloc.h>
#include <part.h>
#include <tee.h>
#include <tee/optee_ta_avb.h>
#include <dm/ofnode.h>
#include <regmap.h>
#include <mach/hb_regmap.h>
#include <hb_info.h>

#ifdef PART_BUILD_WITH_KMS_KEYS
/* KMS ON: public key for verifying KMS-signed OHP images */
static unsigned char avb_root_pub[1032] = {
		0x00, 0x00, 0x10, 0x00, 0xb0, 0xad, 0x11, 0x73,
		0xdc, 0xa3, 0x9d, 0x2b, 0xbf, 0x76, 0x49, 0x95,
		0x70, 0x21, 0xa6, 0x37, 0xfe, 0x2a, 0xc1, 0x0e,
		0x5b, 0x7a, 0x0a, 0x58, 0x6d, 0xcf, 0x7b, 0x64,
		0x52, 0x52, 0x13, 0x30, 0x5f, 0xaf, 0xed, 0x62,
		0xe9, 0x92, 0xe3, 0x13, 0x0d, 0x71, 0x71, 0xa8,
		0x36, 0x12, 0xff, 0x3c, 0xef, 0x70, 0x33, 0x7c,
		0x27, 0x22, 0xb3, 0x51, 0x68, 0xfe, 0x33, 0x91, 
		0x97, 0x50, 0x74, 0xc0, 0x57, 0xd8, 0x59, 0x91, 
		0x2a, 0x58, 0x19, 0xda, 0xfc, 0x14, 0x16, 0xa1, 
		0x80, 0xdc, 0x19, 0x09, 0xa5, 0xc8, 0x3f, 0xf5, 
		0x02, 0xd5, 0x72, 0x00, 0x76, 0xc3, 0x89, 0x9e, 
		0x09, 0x6c, 0x3f, 0x5c, 0x23, 0x1e, 0xab, 0xdc, 
		0xa7, 0xb4, 0xe1, 0xf0, 0xc5, 0xdb, 0x04, 0xc8, 
		0x78, 0x1e, 0x98, 0xf6, 0x22, 0xbf, 0x7b, 0x9d, 
		0xbb, 0x8d, 0xfc, 0x64, 0x91, 0x0c, 0x68, 0x76, 
		0x4c, 0xba, 0xd6, 0xde, 0x3d, 0x57, 0xda, 0xcd, 
		0x70, 0xe7, 0x92, 0x04, 0x33, 0xe4, 0x5d, 0x23, 
		0xcf, 0x01, 0x85, 0x9b, 0xf6, 0xa5, 0xe4, 0x55, 
		0x1f, 0x94, 0x57, 0x89, 0x08, 0xac, 0xd4, 0xa1, 
		0x6a, 0xba, 0x5b, 0x18, 0x36, 0x4d, 0x06, 0x7a, 
		0xe9, 0x3a, 0x38, 0x9d, 0x19, 0xf7, 0xb7, 0xef,
		0x2b, 0x35, 0xa0, 0x35, 0x13, 0x8c, 0x4f, 0xc1, 
		0xd1, 0x37, 0x5c, 0xe7, 0xc4, 0x16, 0x62, 0xfc, 
		0x1b, 0xd2, 0x92, 0x15, 0xf1, 0x9f, 0x36, 0xa1, 
		0xc5, 0x3d, 0xd7, 0x05, 0x53, 0xa5, 0xbe, 0x5a, 
		0x09, 0x15, 0x6e, 0x5d, 0x8c, 0xd6, 0xbf, 0x27, 
		0x3c, 0xc8, 0xf2, 0xf7, 0x62, 0xce, 0xc5, 0x1a, 
		0xf9, 0xab, 0x06, 0xee, 0x58, 0x46, 0xdd, 0xb7, 
		0xee, 0xf2, 0xfa, 0x97, 0x9d, 0xab, 0x31, 0x72, 
		0x04, 0x27, 0x85, 0x19, 0x7d, 0xdb, 0xf8, 0xe2, 
		0xc5, 0xd2, 0x77, 0x10, 0x12, 0x8c, 0x58, 0x86, 
		0x13, 0xaa, 0x49, 0x81, 0xfd, 0x44, 0x9d, 0x60, 
		0x03, 0x84, 0x11, 0x8a, 0x7b, 0x42, 0x3c, 0xf1, 
		0x6d, 0x60, 0xbf, 0xce, 0x66, 0x7d, 0x3b, 0xdc, 
		0x15, 0xd5, 0x70, 0x87, 0xee, 0xa2, 0x9c, 0xe0, 
		0xfa, 0x73, 0x78, 0x26, 0x80, 0xd7, 0x36, 0xc9, 
		0x77, 0x2f, 0xab, 0x8a, 0xb3, 0x42, 0x79, 0x85, 
		0x56, 0x4e, 0x71, 0x23, 0x59, 0xfe, 0x4e, 0xf5, 
		0x98, 0x37, 0x8d, 0x71, 0xf1, 0xeb, 0xee, 0xf3, 
		0x10, 0x2a, 0x96, 0x71, 0x90, 0x61, 0x7d, 0xd3, 
		0x2b, 0xff, 0xa0, 0x51, 0xdc, 0x87, 0x92, 0xdf, 
		0x1f, 0x4e, 0xeb, 0x07, 0x04, 0x79, 0x01, 0x45, 
		0x8d, 0x35, 0x5b, 0xf4, 0x14, 0x41, 0xaa, 0x1c, 
		0x1f, 0x7f, 0xd7, 0x32, 0x4d, 0xc0, 0x74, 0x04, 
		0xe0, 0x79, 0xb1, 0xe2, 0xe1, 0x13, 0x82, 0xfa, 
		0x87, 0x11, 0x01, 0x0d, 0xe5, 0xa1, 0x73, 0x0e, 
		0x93, 0x7b, 0x3f, 0xcd, 0xc5, 0x08, 0x44, 0xba, 
		0xe5, 0xa0, 0xd7, 0xd2, 0x93, 0x87, 0x42, 0xf2, 
		0x1c, 0x5b, 0xde, 0x33, 0x00, 0xff, 0x9b, 0xe9, 
		0x39, 0xe7, 0x41, 0xbf, 0xbc, 0x4a, 0xf8, 0x19, 
		0x0c, 0x83, 0x2d, 0xb8, 0x20, 0x0b, 0xf0, 0xa7, 
		0xec, 0x86, 0xc9, 0x71, 0xfd, 0x31, 0x4c, 0x9c, 
		0xd5, 0xac, 0xf0, 0x8e, 0x41, 0x29, 0x19, 0xa6, 
		0x00, 0x20, 0xf6, 0x17, 0xb9, 0x33, 0xdd, 0x87, 
		0xfd, 0x33, 0x31, 0xc5, 0x23, 0x35, 0xa3, 0xfa, 
		0x66, 0x0b, 0x60, 0x00, 0xb9, 0xe0, 0x5b, 0x20, 
		0xc7, 0x4c, 0x16, 0xb0, 0x24, 0x15, 0xfc, 0x65, 
		0xc5, 0x49, 0x28, 0x7f, 0xef, 0x42, 0xf3, 0x50, 
		0xd9, 0x49, 0x5b, 0x3f, 0xe9, 0x66, 0x07, 0x6e, 
		0x81, 0x30, 0xa7, 0x95, 0x45, 0xbe, 0xff, 0xe9, 
		0xc9, 0x30, 0x14, 0x3e, 0x56, 0x14, 0x8d, 0x1e, 
		0xca, 0xfa, 0xbb, 0x7b, 0x39, 0xc4, 0x43, 0xf8, 
		0x50, 0x42, 0x8e, 0x38, 0xb0, 0x81, 0x07, 0xbe, 
		0xeb, 0x06, 0x4c, 0x01,
};
#else
/* KMS OFF: public key for verifying locally-signed images */
static unsigned char avb_root_pub[1032] = {
	0x00, 0x00, 0x10, 0x00, 0xac, 0x16, 0x48, 0x17,
	0xbe, 0x74, 0xd9, 0xa6, 0xb5, 0x4b, 0x03, 0xa1,
	0x60, 0xfc, 0x2b, 0x36, 0x2c, 0x51, 0xad, 0x1c,
	0xfa, 0xa7, 0xec, 0xa4, 0x63, 0xa2, 0xbc, 0x97,
	0x8e, 0x15, 0xe5, 0x51, 0xfd, 0x1e, 0x0c, 0xd8,
	0xda, 0x58, 0x7a, 0x4c, 0xfd, 0xf2, 0x16, 0x08,
	0x6e, 0xed, 0x49, 0x0c, 0xab, 0xb0, 0x0e, 0x2b,
	0x05, 0xcd, 0x62, 0x03, 0xc8, 0xe8, 0x32, 0x44,
	0x2f, 0xab, 0xa8, 0xad, 0xbb, 0x3d, 0xb8, 0x6d,
	0x5e, 0xa4, 0x07, 0x90, 0x3f, 0xde, 0xee, 0xa1,
	0x84, 0x5b, 0xc5, 0x45, 0x36, 0xff, 0x43, 0x10,
	0x83, 0x6c, 0x90, 0xb0, 0xa0, 0x74, 0x07, 0x16,
	0xcf, 0x43, 0x4d, 0xc6, 0x02, 0x06, 0x41, 0xaf,
	0x85, 0x3a, 0x63, 0xc3, 0x01, 0x84, 0xce, 0x6a,
	0x7c, 0x4a, 0x0a, 0xcb, 0x7d, 0xed, 0x4b, 0xb0,
	0xbb, 0x59, 0xf6, 0x5d, 0x1f, 0x55, 0x97, 0x13,
	0x12, 0xe8, 0x37, 0x76, 0x24, 0x0a, 0x6b, 0x90,
	0x29, 0x0f, 0x60, 0xdd, 0x02, 0xe7, 0xd8, 0x7f,
	0xd0, 0x14, 0x93, 0x21, 0xac, 0x8c, 0x4d, 0x92,
	0xa0, 0xd1, 0x90, 0xe1, 0x20, 0xeb, 0x28, 0xb0,
	0x54, 0x28, 0x58, 0xdd, 0xaa, 0xda, 0x9f, 0x5a,
	0x1f, 0x50, 0x8f, 0x6d, 0x16, 0xf7, 0xef, 0xfe,
	0xe9, 0x10, 0x9b, 0xd2, 0x9e, 0x91, 0x06, 0x4d,
	0xb4, 0xaf, 0x32, 0x8c, 0xa3, 0x47, 0x77, 0x10,
	0x8d, 0x12, 0x33, 0xa2, 0x03, 0x9a, 0x83, 0xfb,
	0x8f, 0x30, 0xcf, 0x94, 0xf1, 0x3c, 0x06, 0x46,
	0xd8, 0x62, 0x93, 0x11, 0x81, 0x7d, 0x3a, 0x81,
	0x35, 0x84, 0x1c, 0x31, 0x88, 0xdd, 0xb6, 0x5b,
	0xcb, 0xdb, 0x6f, 0x15, 0x3e, 0x10, 0x1f, 0xc8,
	0x06, 0x95, 0xe6, 0x8f, 0x0a, 0xe7, 0x73, 0x3d,
	0x28, 0x03, 0x84, 0xbb, 0x35, 0xe0, 0xf3, 0x8f,
	0xd2, 0xee, 0x0a, 0x00, 0x0f, 0x9b, 0xea, 0xa6,
	0x86, 0x82, 0x67, 0x9d, 0xec, 0x53, 0xbb, 0x48,
	0xa1, 0xf5, 0xb4, 0xd2, 0x9e, 0x1d, 0x73, 0xc9,
	0xa2, 0x3c, 0x88, 0xf5, 0xd3, 0xf9, 0xd3, 0x73,
	0xae, 0x84, 0x69, 0xe4, 0x78, 0x90, 0xe7, 0x22,
	0x32, 0x0c, 0xf3, 0xe5, 0x2c, 0x0a, 0x38, 0x5f,
	0x2a, 0xef, 0xbd, 0x2f, 0x1b, 0x0e, 0x33, 0x9c,
	0xcd, 0xdc, 0x5f, 0x3f, 0x25, 0xf1, 0xe6, 0x61,
	0xa6, 0xcb, 0xa3, 0x57, 0x50, 0x96, 0x06, 0x93,
	0x36, 0x03, 0x6b, 0xd2, 0xb7, 0x81, 0x90, 0x13,
	0x32, 0x3f, 0xe9, 0x08, 0x4b, 0x55, 0x20, 0xae,
	0xb8, 0xd6, 0x60, 0xca, 0x4c, 0x9d, 0x29, 0xc6,
	0xc0, 0x4d, 0x17, 0xad, 0x47, 0x53, 0x96, 0xd1,
	0x87, 0x69, 0xe1, 0x14, 0xcb, 0x63, 0x06, 0x08,
	0x26, 0x9c, 0x8d, 0xfa, 0xc7, 0xda, 0xed, 0x1b,
	0x4f, 0x7b, 0x36, 0x5a, 0x2a, 0xf3, 0x02, 0x96,
	0x9b, 0xb4, 0xe0, 0x1a, 0xf2, 0x99, 0x38, 0x06,
	0x36, 0x53, 0x3a, 0x31, 0x79, 0x22, 0x4f, 0x61,
	0xfd, 0xa7, 0x43, 0x64, 0xac, 0x7d, 0x10, 0x4c,
	0xae, 0xe8, 0xca, 0xa1, 0x07, 0xda, 0x55, 0xda,
	0x8d, 0x14, 0x2c, 0xa8, 0xc9, 0xa2, 0x78, 0xb0,
	0x7b, 0x9f, 0x78, 0x3e, 0x20, 0x10, 0x2f, 0xf9,
	0xab, 0x2b, 0x1b, 0x11, 0x1a, 0x7c, 0xa6, 0xef,
	0x16, 0x93, 0x11, 0xce, 0x32, 0x14, 0x57, 0x06,
	0xce, 0x17, 0x1a, 0xb4, 0xb1, 0x4a, 0xd1, 0x1c,
	0xf2, 0x2b, 0x51, 0x9f, 0x7e, 0xe0, 0x97, 0x67,
	0xee, 0x75, 0x8c, 0xf8, 0xde, 0x1b, 0x94, 0xad,
	0x48, 0x80, 0x73, 0xc9, 0x9d, 0x89, 0x13, 0xb4,
	0x2a, 0x07, 0x88, 0x89, 0x28, 0x39, 0x11, 0x70,
	0x4c, 0x33, 0x56, 0x44, 0xd9, 0x3c, 0xeb, 0x4e,
	0x52, 0x2c, 0x24, 0xb7, 0x07, 0xd1, 0x4f, 0x7a,
	0x34, 0x17, 0x96, 0x87, 0xf6, 0x8f, 0x67, 0x94,
	0x0b, 0xb1, 0xc1, 0x00, 0x7f, 0x8b, 0xac, 0x5a,
	0x7c, 0x30, 0x84, 0xd7, 0xd6, 0x6c, 0x90, 0x59,
	0x07, 0x09, 0x5d, 0x8e, 0xd2, 0x52, 0x0a, 0x48,
	0x2f, 0xd0, 0x5a, 0xdd, 0xbe, 0x4a, 0x8d, 0x9e,
	0x22, 0x64, 0xb1, 0xcd, 0x6e, 0xe7, 0x87, 0xdd,
	0x2d, 0x36, 0xc3, 0x02, 0xfb, 0x8a, 0x84, 0x3c,
	0xc5, 0x0d, 0x0a, 0xfa, 0x8b, 0x99, 0xe4, 0xb9,
	0xc4, 0xf8, 0x01, 0xa0, 0x6a, 0x3d, 0xc4, 0x9e,
	0x58, 0x72, 0xf6, 0x04, 0x08, 0x14, 0xb7, 0xcd,
	0xc5, 0x28, 0xa6, 0xec, 0x2c, 0x85, 0x56, 0xee,
	0x94, 0xae, 0x45, 0x80, 0x4a, 0x69, 0xe8, 0xd8,
	0xa3, 0xba, 0x04, 0x89, 0x7c, 0xaf, 0xb4, 0x79,
	0x7c, 0xb2, 0x54, 0xda, 0x97, 0x92, 0x09, 0xe8,
	0x41, 0xca, 0xc2, 0xcf, 0x3b, 0x01, 0x99, 0xe1,
	0xc4, 0xd4, 0x9f, 0x92, 0xbf, 0x6c, 0xeb, 0x16,
	0xf6, 0x8a, 0x91, 0x5a, 0x6f, 0x01, 0x28, 0x04,
	0x47, 0x41, 0x23, 0x1f, 0xaa, 0xbb, 0x3e, 0x6e,
	0x98, 0xe2, 0x6f, 0xc5, 0xb9, 0x30, 0x3a, 0x11,
	0x92, 0x76, 0xe6, 0xac, 0x14, 0x70, 0xed, 0x33,
	0xf7, 0x92, 0x31, 0x1e, 0x3a, 0x0c, 0x2b, 0xe7,
	0x5e, 0x48, 0xf7, 0xfe, 0x8a, 0xfc, 0xad, 0x20,
	0x62, 0x45, 0xc5, 0x7f, 0x9a, 0xe8, 0xf7, 0x73,
	0x26, 0xe6, 0xfc, 0x1c, 0xd3, 0x21, 0x43, 0x15,
	0x1f, 0xa0, 0x10, 0x6f, 0x02, 0x9a, 0x8b, 0x92,
	0x86, 0x8a, 0x8c, 0xd3, 0x49, 0x61, 0xc3, 0x00,
	0x5b, 0x74, 0x6f, 0xc6, 0xb0, 0x00, 0xeb, 0x64,
	0xa6, 0x86, 0x31, 0x0e, 0x0e, 0xa4, 0x62, 0x25,
	0x67, 0xbb, 0x21, 0xe5, 0xe0, 0x42, 0x8f, 0x61,
	0xa1, 0xb2, 0xd9, 0xd8, 0x8d, 0x36, 0x46, 0xd7,
	0x88, 0xdf, 0x29, 0x8b, 0x09, 0x85, 0x2b, 0x04,
	0xd4, 0x11, 0x25, 0x71, 0xc1, 0xe1, 0xa2, 0x67,
	0x39, 0x23, 0x87, 0x52, 0x0e, 0x47, 0x1f, 0x16,
	0xeb, 0xca, 0x54, 0xc7, 0x65, 0x65, 0xc6, 0x2e,
	0x0e, 0xa6, 0x8e, 0x84, 0x95, 0xd6, 0x1f, 0xc5,
	0x42, 0x94, 0xaa, 0xc4, 0x12, 0xc7, 0x3c, 0xa1,
	0xbd, 0x8b, 0x1a, 0x45, 0x0c, 0x45, 0xac, 0xc6,
	0x5a, 0xab, 0xfa, 0x07, 0x5b, 0xab, 0xdb, 0x71,
	0x93, 0xe6, 0x64, 0x0a, 0x9b, 0x22, 0x17, 0x30,
	0xc7, 0x5c, 0x97, 0x0a, 0x50, 0x92, 0x38, 0x02,
	0x8a, 0x46, 0x36, 0xaf, 0xca, 0x25, 0xf8, 0x6e,
	0x4b, 0xf7, 0x98, 0xde, 0xed, 0x07, 0x0b, 0xf4,
	0x51, 0x73, 0xb6, 0xc0, 0xc9, 0x08, 0x86, 0xc8,
	0x94, 0xe1, 0xbf, 0x4b, 0xdf, 0x92, 0x97, 0x66,
	0xe7, 0x63, 0x71, 0x8b, 0x26, 0x1a, 0x7d, 0xa9,
	0x1a, 0x24, 0xe4, 0x1c, 0x76, 0xd6, 0x29, 0xd7,
	0x6d, 0xe1, 0x1a, 0x91, 0xe3, 0x14, 0x97, 0x35,
	0x0c, 0xa7, 0xd9, 0x92, 0x9d, 0x15, 0x3c, 0xe5,
	0x73, 0xc2, 0x2b, 0x32, 0x6b, 0x73, 0xe8, 0xe3,
	0x96, 0xf8, 0xa9, 0xb6, 0xd4, 0x8f, 0xad, 0x2b,
	0x50, 0x69, 0xc5, 0xd3, 0x0d, 0x66, 0x71, 0xb4,
	0xda, 0x60, 0x82, 0x05, 0x19, 0x06, 0xef, 0x54,
	0xbb, 0xd8, 0xcd, 0x87, 0xa2, 0xb3, 0xa4, 0xe1,
	0x2a, 0x64, 0x09, 0xc6, 0xc5, 0x68, 0x1f, 0xe6,
	0x1f, 0x7f, 0x40, 0x41, 0x1b, 0x7c, 0x40, 0x92,
	0x5e, 0x03, 0x79, 0xd3, 0x75, 0xcf, 0x9d, 0x78,
	0x4d, 0x6b, 0x3c, 0x0e, 0xed, 0x0e, 0xee, 0x4b,
	0xd4, 0x50, 0x91, 0x55, 0xca, 0x53, 0x9c, 0x0d,
	0x54, 0x2b, 0xf0, 0x36, 0x0d, 0xb9, 0x11, 0x6e,
	0xb5, 0x4d, 0x37, 0x6c, 0xb8, 0x74, 0x56, 0xc4,
	0x5c, 0x70, 0xcb, 0xf5, 0x8e, 0x5f, 0xfd, 0x07,
	0x85, 0xb6, 0x33, 0x6d, 0xd4, 0xd4, 0x8e, 0xb1,
	0x25, 0xde, 0x46, 0xf4, 0xbb, 0x63, 0xfc, 0x58,
	0xfc, 0x89, 0x40, 0x8d, 0x27, 0xae, 0x0b, 0x1e,
	0x29, 0x47, 0x6a, 0x6e, 0x36, 0xd1, 0x02, 0x54,
	0x31, 0x75, 0x2e, 0xf5, 0x32, 0x40, 0xa4, 0x1a,
	0xac, 0x98, 0xc0, 0x46, 0x25, 0x83, 0xf9, 0xe6,

};
#endif /* PART_BUILD_WITH_KMS_KEYS */


/**
 * ============================================================================
 * Boot states support (GREEN, YELLOW, ORANGE, RED) and dm_verity
 * ============================================================================
 */
char *avb_set_state(AvbOps *ops, enum avb_boot_state boot_state)
{
	struct AvbOpsData *data;
	char *cmdline = NULL;

	if (!ops)
		return NULL;

	data = (struct AvbOpsData *)ops->user_data;
	if (!data)
		return NULL;

	data->boot_state = boot_state;
	switch (boot_state) {
	case AVB_GREEN:
		cmdline = "androidboot.verifiedbootstate=green";
		break;
	case AVB_YELLOW:
		cmdline = "androidboot.verifiedbootstate=yellow";
		break;
	case AVB_ORANGE:
		cmdline = "androidboot.verifiedbootstate=orange";
	case AVB_RED:
		break;
	}

	return cmdline;
}

char *append_cmd_line(char *cmdline_orig, char *cmdline_new)
{
	char *cmd_line;

	if (!cmdline_new)
		return cmdline_orig;

	if (cmdline_orig)
		cmd_line = cmdline_orig;
	else
		cmd_line = " ";

	cmd_line = avb_strdupv(cmd_line, " ", cmdline_new, NULL);

	return cmd_line;
}

static int avb_find_dm_args(char **args, char *str)
{
	int i;

	if (!str)
		return -1;

	for (i = 0; i < AVB_MAX_ARGS && args[i]; ++i) {
		if (strstr(args[i], str))
			return i;
	}

	return -1;
}

static char *avb_set_enforce_option(const char *cmdline, const char *option)
{
	char *cmdarg[AVB_MAX_ARGS];
	char *newargs = NULL;
	int i = 0;
	int total_args;

	memset(cmdarg, 0, sizeof(cmdarg));
	cmdarg[i++] = strtok((char *)cmdline, " ");

	do {
		cmdarg[i] = strtok(NULL, " ");
		if (!cmdarg[i])
			break;

		if (++i >= AVB_MAX_ARGS) {
			printf("%s: Can't handle more then %d args\n",
			       __func__, i);
			return NULL;
		}
	} while (true);

	total_args = i;
	i = avb_find_dm_args(&cmdarg[0], VERITY_TABLE_OPT_LOGGING);
	if (i >= 0) {
		cmdarg[i] = (char *)option;
	} else {
		i = avb_find_dm_args(&cmdarg[0], VERITY_TABLE_OPT_RESTART);
		if (i < 0) {
			printf("%s: No verity options found\n", __func__);
			return NULL;
		}

		cmdarg[i] = (char *)option;
	}

	for (i = 0; i <= total_args; i++)
		newargs = append_cmd_line(newargs, cmdarg[i]);

	return newargs;
}

char *avb_set_ignore_corruption(const char *cmdline)
{
	char *newargs = NULL;

	newargs = avb_set_enforce_option(cmdline, VERITY_TABLE_OPT_LOGGING);
	if (newargs)
		newargs = append_cmd_line(newargs,
					  "androidboot.veritymode=eio");

	return newargs;
}

char *avb_set_enforce_verity(const char *cmdline)
{
	char *newargs;

	newargs = avb_set_enforce_option(cmdline, VERITY_TABLE_OPT_RESTART);
	if (newargs)
		newargs = append_cmd_line(newargs,
					  "androidboot.veritymode=enforcing");
	return newargs;
}

/**
 * ============================================================================
 * IO(mmc) auxiliary functions
 * ============================================================================
 */
static unsigned long mmc_read_and_flush(struct mmc_part *part,
					lbaint_t start,
					lbaint_t sectors,
					void *buffer)
{
	unsigned long blks;
	void *tmp_buf;
	size_t buf_size;
	bool unaligned = is_buf_unaligned(buffer);

	if (start < part->info.start) {
		printf("%s: partition start out of bounds\n", __func__);
		return 0;
	}
	if ((start + sectors) > (part->info.start + part->info.size)) {
		sectors = part->info.start + part->info.size - start;
		printf("%s: read sector aligned to partition bounds (%ld)\n",
		       __func__, sectors);
	}

	/*
	 * Reading fails on unaligned buffers, so we have to
	 * use aligned temporary buffer and then copy to destination
	 */

	if (unaligned) {
		printf("Handling unaligned read buffer..\n");
		tmp_buf = get_sector_buf();
		buf_size = get_sector_buf_size();
		if (sectors > buf_size / part->info.blksz)
			sectors = buf_size / part->info.blksz;
	} else {
		tmp_buf = buffer;
	}

	blks = blk_dread(part->mmc_blk,
			 start, sectors, tmp_buf);
	/* flush cache after read */
	flush_cache((ulong)tmp_buf, sectors * part->info.blksz);

	if (unaligned)
		memcpy(buffer, tmp_buf, sectors * part->info.blksz);

	return blks;
}

static unsigned long mmc_write(struct mmc_part *part, lbaint_t start,
			       lbaint_t sectors, void *buffer)
{
	void *tmp_buf;
	size_t buf_size;
	bool unaligned = is_buf_unaligned(buffer);

	if (start < part->info.start) {
		printf("%s: partition start out of bounds\n", __func__);
		return 0;
	}
	if ((start + sectors) > (part->info.start + part->info.size)) {
		sectors = part->info.start + part->info.size - start;
		printf("%s: sector aligned to partition bounds (%ld)\n",
		       __func__, sectors);
	}
	if (unaligned) {
		tmp_buf = get_sector_buf();
		buf_size = get_sector_buf_size();
		printf("Handling unaligned wrire buffer..\n");
		if (sectors > buf_size / part->info.blksz)
			sectors = buf_size / part->info.blksz;

		memcpy(tmp_buf, buffer, sectors * part->info.blksz);
	} else {
		tmp_buf = buffer;
	}

	return blk_dwrite(part->mmc_blk,
			  start, sectors, tmp_buf);
}

static struct mmc_part *get_partition(AvbOps *ops, const char *partition)
{
	int ret;
	u8 dev_num;
	int part_num = 0;
	struct mmc_part *part;
	struct blk_desc *mmc_blk;
#ifdef CONFIG_HOBOT_J6
	int hb_slot;
#endif

	part = malloc(sizeof(struct mmc_part));
	if (!part)
		return NULL;

	dev_num = get_boot_device(ops);
	part->mmc = find_mmc_device(dev_num);
	if (!part->mmc) {
		printf("No MMC device at slot %x\n", dev_num);
		goto err;
	}

	if (mmc_init(part->mmc)) {
		printf("MMC initialization failed\n");
		goto err;
	}

#ifdef CONFIG_HOBOT_J6
	hb_slot = hb_get_boot_slot();
	if (hb_slot == 2u)
		part_num = 1; /* recovery mode ,we change to boot0 */
#endif
	ret = mmc_switch_part(part->mmc, part_num);
	if (ret)
		goto err;

	mmc_blk = mmc_get_blk_desc(part->mmc);
	if (!mmc_blk) {
		printf("Error - failed to obtain block descriptor\n");
		goto err;
	}

	ret = part_get_info_by_name(mmc_blk, partition, &part->info);
	if (ret < 0) {
		printf("Can't find partition '%s'\n", partition);
		goto err;
	}

	part->dev_num = dev_num;
	part->mmc_blk = mmc_blk;

	return part;
err:
	free(part);
	return NULL;
}

static AvbIOResult mmc_byte_io(AvbOps *ops,
			       const char *partition,
			       s64 offset,
			       size_t num_bytes,
			       void *buffer,
			       size_t *out_num_read,
			       enum mmc_io_type io_type)
{
	ulong ret;
	struct mmc_part *part;
	u64 start_offset, start_sector, sectors, residue;
	u8 *tmp_buf;
	size_t io_cnt = 0;

	if (!partition || !buffer || io_type > IO_WRITE)
		return AVB_IO_RESULT_ERROR_IO;

	part = get_partition(ops, partition);
	if (!part)
		return AVB_IO_RESULT_ERROR_NO_SUCH_PARTITION;

	if (!part->info.blksz)
		return AVB_IO_RESULT_ERROR_IO;

	start_offset = calc_offset(part, offset);
	while (num_bytes) {
		start_sector = start_offset / part->info.blksz;
		sectors = num_bytes / part->info.blksz;
		/* handle non block-aligned reads */
		if (start_offset % part->info.blksz ||
		    num_bytes < part->info.blksz) {
			tmp_buf = get_sector_buf();
			if (start_offset % part->info.blksz) {
				residue = part->info.blksz -
					(start_offset % part->info.blksz);
				if (residue > num_bytes)
					residue = num_bytes;
			} else {
				residue = num_bytes;
			}

			if (io_type == IO_READ) {
				ret = mmc_read_and_flush(part,
							 part->info.start +
							 start_sector,
							 1, tmp_buf);

				if (ret != 1) {
					printf("%s: read error (%ld, %lld)\n",
					       __func__, ret, start_sector);
					return AVB_IO_RESULT_ERROR_IO;
				}
				/*
				 * if this is not aligned at sector start,
				 * we have to adjust the tmp buffer
				 */
				tmp_buf += (start_offset % part->info.blksz);
				memcpy(buffer, (void *)tmp_buf, residue);
			} else {
				ret = mmc_read_and_flush(part,
							 part->info.start +
							 start_sector,
							 1, tmp_buf);

				if (ret != 1) {
					printf("%s: read error (%ld, %lld)\n",
					       __func__, ret, start_sector);
					return AVB_IO_RESULT_ERROR_IO;
				}
				memcpy((void *)tmp_buf +
					start_offset % part->info.blksz,
					buffer, residue);

				ret = mmc_write(part, part->info.start +
						start_sector, 1, tmp_buf);
				if (ret != 1) {
					printf("%s: write error (%ld, %lld)\n",
					       __func__, ret, start_sector);
					return AVB_IO_RESULT_ERROR_IO;
				}
			}

			io_cnt += residue;
			buffer += residue;
			start_offset += residue;
			num_bytes -= residue;
			continue;
		}

		if (sectors) {
			if (io_type == IO_READ) {
				ret = mmc_read_and_flush(part,
							 part->info.start +
							 start_sector,
							 sectors, buffer);
			} else {
				ret = mmc_write(part,
						part->info.start +
						start_sector,
						sectors, buffer);
			}

			if (!ret) {
				printf("%s: sector read error\n", __func__);
				return AVB_IO_RESULT_ERROR_IO;
			}

			io_cnt += ret * part->info.blksz;
			buffer += ret * part->info.blksz;
			start_offset += ret * part->info.blksz;
			num_bytes -= ret * part->info.blksz;
		}
	}

	/* Set counter for read operation */
	if (io_type == IO_READ && out_num_read)
		*out_num_read = io_cnt;

	return AVB_IO_RESULT_OK;
}

/**
 * ============================================================================
 * AVB 2.0 operations
 * ============================================================================
 */

/**
 * read_from_partition() - reads @num_bytes from  @offset from partition
 * identified by a string name
 *
 * @ops: contains AVB ops handlers
 * @partition_name: partition name, NUL-terminated UTF-8 string
 * @offset: offset from the beginning of partition
 * @num_bytes: amount of bytes to read
 * @buffer: destination buffer to store data
 * @out_num_read:
 *
 * @return:
 *      AVB_IO_RESULT_OK, if partition was found and read operation succeed
 *      AVB_IO_RESULT_ERROR_IO, if i/o error occurred from the underlying i/o
 *            subsystem
 *      AVB_IO_RESULT_ERROR_NO_SUCH_PARTITION, if there is no partition with
 *      the given name
 */
static AvbIOResult read_from_partition(AvbOps *ops,
				       const char *partition_name,
				       s64 offset_from_partition,
				       size_t num_bytes,
				       void *buffer,
				       size_t *out_num_read)
{
	return mmc_byte_io(ops, partition_name, offset_from_partition,
			   num_bytes, buffer, out_num_read, IO_READ);
}

/**
 * write_to_partition() - writes N bytes to a partition identified by a string
 * name
 *
 * @ops: AvbOps, contains AVB ops handlers
 * @partition_name: partition name
 * @offset_from_partition: offset from the beginning of partition
 * @num_bytes: amount of bytes to write
 * @buf: data to write
 * @out_num_read:
 *
 * @return:
 *      AVB_IO_RESULT_OK, if partition was found and read operation succeed
 *      AVB_IO_RESULT_ERROR_IO, if input/output error occurred
 *      AVB_IO_RESULT_ERROR_NO_SUCH_PARTITION, if partition, specified in
 *            @partition_name was not found
 */
static AvbIOResult write_to_partition(AvbOps *ops,
				      const char *partition_name,
				      s64 offset_from_partition,
				      size_t num_bytes,
				      const void *buffer)
{
	return mmc_byte_io(ops, partition_name, offset_from_partition,
			   num_bytes, (void *)buffer, NULL, IO_WRITE);
}

/**
 * validate_vmbeta_public_key() - checks if the given public key used to sign
 * the vbmeta partition is trusted
 *
 * @ops: AvbOps, contains AVB ops handlers
 * @public_key_data: public key for verifying vbmeta partition signature
 * @public_key_length: length of public key
 * @public_key_metadata:
 * @public_key_metadata_length:
 * @out_key_is_trusted:
 *
 * @return:
 *      AVB_IO_RESULT_OK, if partition was found and read operation succeed
 */
static AvbIOResult validate_vbmeta_public_key(AvbOps *ops,
					      const u8 *public_key_data,
					      size_t public_key_length,
					      const u8
					      *public_key_metadata,
					      size_t
					      public_key_metadata_length,
					      bool *out_key_is_trusted)
{
	if (!public_key_length || !public_key_data || !out_key_is_trusted)
		return AVB_IO_RESULT_ERROR_IO;

	*out_key_is_trusted = false;
	if (public_key_length != sizeof(avb_root_pub))
		return AVB_IO_RESULT_ERROR_IO;

	if (memcmp(avb_root_pub, public_key_data, public_key_length) == 0)
		*out_key_is_trusted = true;

	return AVB_IO_RESULT_OK;
}

#ifdef CONFIG_OPTEE_TA_AVB
static int get_open_session(struct AvbOpsData *ops_data)
{
	struct udevice *tee = NULL;

	while (!ops_data->tee) {
		const struct tee_optee_ta_uuid uuid = TA_AVB_UUID;
		struct tee_open_session_arg arg;
		int rc;

		tee = tee_find_device(tee, NULL, NULL, NULL);
		if (!tee)
			return -ENODEV;

		memset(&arg, 0, sizeof(arg));
		tee_optee_ta_uuid_to_octets(arg.uuid, &uuid);
		rc = tee_open_session(tee, &arg, 0, NULL);
		if (!rc) {
			ops_data->tee = tee;
			ops_data->session = arg.session;
		}
	}

	return 0;
}

static AvbIOResult invoke_func(struct AvbOpsData *ops_data, u32 func,
			       ulong num_param, struct tee_param *param)
{
	struct tee_invoke_arg arg;

	if (get_open_session(ops_data))
		return AVB_IO_RESULT_ERROR_IO;

	memset(&arg, 0, sizeof(arg));
	arg.func = func;
	arg.session = ops_data->session;

	if (tee_invoke_func(ops_data->tee, &arg, num_param, param))
		return AVB_IO_RESULT_ERROR_IO;
	switch (arg.ret) {
	case TEE_SUCCESS:
		return AVB_IO_RESULT_OK;
	case TEE_ERROR_OUT_OF_MEMORY:
		return AVB_IO_RESULT_ERROR_OOM;
	case TEE_ERROR_STORAGE_NO_SPACE:
		return AVB_IO_RESULT_ERROR_INSUFFICIENT_SPACE;
	case TEE_ERROR_ITEM_NOT_FOUND:
		return AVB_IO_RESULT_ERROR_NO_SUCH_VALUE;
	case TEE_ERROR_TARGET_DEAD:
		/*
		 * The TA has paniced, close the session to reload the TA
		 * for the next request.
		 */
		tee_close_session(ops_data->tee, ops_data->session);
		ops_data->tee = NULL;
		return AVB_IO_RESULT_ERROR_IO;
	default:
		return AVB_IO_RESULT_ERROR_IO;
	}
}
#endif

/**
 * read_rollback_index() - gets the rollback index corresponding to the
 * location of given by @out_rollback_index.
 *
 * @ops: contains AvbOps handlers
 * @rollback_index_slot:
 * @out_rollback_index: used to write a retrieved rollback index.
 *
 * @return
 *       AVB_IO_RESULT_OK, if the roolback index was retrieved
 */
static AvbIOResult read_rollback_index(AvbOps *ops,
				       size_t rollback_index_slot,
				       u64 *out_rollback_index)
{
#if !defined(CONFIG_OPTEE_TA_AVB) && !defined(RELEASE_CODE_AFTER_BL31_REGMAP)
	/* For now we always return 0 as the stored rollback index. */
	printf("%s not supported yet\n", __func__);

	if (out_rollback_index)
		*out_rollback_index = 0;

	return AVB_IO_RESULT_OK;
#elif defined(RELEASE_CODE_AFTER_BL31_REGMAP)
	int ret;
	switch(rollback_index_slot){
		case 0:
			*out_rollback_index = hb_regmap_read_u64(HOBOT_SCI_ANTIROLLBACK_A);
			ret = AVB_IO_RESULT_OK;
			break;
		case 1:
			*out_rollback_index = hb_regmap_read_u64(HOBOT_SCI_ANTIROLLBACK_B);
			ret = AVB_IO_RESULT_OK;
			break;
		default:
			ret = AVB_IO_RESULT_ERROR_IO;
			break;
	}
	return ret;
#else
	AvbIOResult rc;
	struct tee_param param[2];

	if (rollback_index_slot >= TA_AVB_MAX_ROLLBACK_LOCATIONS)
		return AVB_IO_RESULT_ERROR_NO_SUCH_VALUE;

	memset(param, 0, sizeof(param));
	param[0].attr = TEE_PARAM_ATTR_TYPE_VALUE_INPUT;
	param[0].u.value.a = rollback_index_slot;
	param[1].attr = TEE_PARAM_ATTR_TYPE_VALUE_OUTPUT;

	rc = invoke_func(ops->user_data, TA_AVB_CMD_READ_ROLLBACK_INDEX,
			 ARRAY_SIZE(param), param);
	if (rc)
		return rc;

	*out_rollback_index = (u64)param[1].u.value.a << 32 |
			      (u32)param[1].u.value.b;
	return AVB_IO_RESULT_OK;
#endif
}

/**
 * write_rollback_index() - sets the rollback index corresponding to the
 * location of given by @out_rollback_index.
 *
 * @ops: contains AvbOps handlers
 * @rollback_index_slot:
 * @rollback_index: rollback index to write.
 *
 * @return
 *       AVB_IO_RESULT_OK, if the roolback index was retrieved
 */
static AvbIOResult write_rollback_index(AvbOps *ops,
					size_t rollback_index_slot,
					u64 rollback_index)
{
#ifndef CONFIG_OPTEE_TA_AVB
	/* For now this is a no-op. */
	printf("%s not supported yet\n", __func__);

	return AVB_IO_RESULT_OK;
#else
	struct tee_param param[2];

	if (rollback_index_slot >= TA_AVB_MAX_ROLLBACK_LOCATIONS)
		return AVB_IO_RESULT_ERROR_NO_SUCH_VALUE;

	memset(param, 0, sizeof(param));
	param[0].attr = TEE_PARAM_ATTR_TYPE_VALUE_INPUT;
	param[0].u.value.a = rollback_index_slot;
	param[1].attr = TEE_PARAM_ATTR_TYPE_VALUE_INPUT;
	param[1].u.value.a = (u32)(rollback_index >> 32);
	param[1].u.value.b = (u32)rollback_index;

	return invoke_func(ops->user_data, TA_AVB_CMD_WRITE_ROLLBACK_INDEX,
			   ARRAY_SIZE(param), param);
#endif
}

/**
 * read_is_device_unlocked() - gets whether the device is unlocked
 *
 * @ops: contains AVB ops handlers
 * @out_is_unlocked: device unlock state is stored here, true if unlocked,
 *       false otherwise
 *
 * @return:
 *       AVB_IO_RESULT_OK: state is retrieved successfully
 *       AVB_IO_RESULT_ERROR_IO: an error occurred
 */

static AvbIOResult read_is_device_unlocked(AvbOps *ops, bool *out_is_unlocked)
{
#if !defined(CONFIG_OPTEE_TA_AVB) && !defined(RELEASE_CODE_AFTER_BL31_REGMAP)
	/* For now we always return that the device is unlocked. */

	printf("%s not supported yet\n", __func__);

	*out_is_unlocked = true;

	return AVB_IO_RESULT_OK;

#elif defined(RELEASE_CODE_AFTER_BL31_REGMAP)
	u32 debug_mask;
	debug("read_is_device_unlocked use regmap\n");
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),
				HOBOT_SCI_DEBUG_MASK, &debug_mask);

	*out_is_unlocked = PLAT_DEBUG_IS_UNLOCK(debug_mask);
	return AVB_IO_RESULT_OK;
#elif defined(CONFIG_OPTEE_TA_AVB)
	AvbIOResult rc;
	struct tee_param param = { .attr = TEE_PARAM_ATTR_TYPE_VALUE_OUTPUT };
	debug("read_is_device_unlocked tee\n");
	rc = invoke_func(ops->user_data, TA_AVB_CMD_READ_LOCK_STATE, 1, &param);
	if (rc)
		return rc;

	*out_is_unlocked = !param.u.value.a;
	return AVB_IO_RESULT_OK;
#endif
}

/**
 * get_unique_guid_for_partition() - gets the GUID for a partition identified
 * by a string name
 *
 * @ops: contains AVB ops handlers
 * @partition: partition name (NUL-terminated UTF-8 string)
 * @guid_buf: buf, used to copy in GUID string. Example of value:
 *      527c1c6d-6361-4593-8842-3c78fcd39219
 * @guid_buf_size: @guid_buf buffer size
 *
 * @return:
 *      AVB_IO_RESULT_OK, on success (GUID found)
 *      AVB_IO_RESULT_ERROR_IO, if incorrect buffer size (@guid_buf_size) was
 *             provided
 *      AVB_IO_RESULT_ERROR_NO_SUCH_PARTITION, if partition was not found
 */
static AvbIOResult get_unique_guid_for_partition(AvbOps *ops,
						 const char *partition,
						 char *guid_buf,
						 size_t guid_buf_size)
{
	struct mmc_part *part;
	size_t uuid_size;

	part = get_partition(ops, partition);
	if (!part)
		return AVB_IO_RESULT_ERROR_NO_SUCH_PARTITION;

	uuid_size = sizeof(part->info.uuid);
	if (uuid_size > guid_buf_size)
		return AVB_IO_RESULT_ERROR_IO;

	memcpy(guid_buf, part->info.uuid, uuid_size);
	guid_buf[uuid_size - 1] = 0;

	return AVB_IO_RESULT_OK;
}

/**
 * get_size_of_partition() - gets the size of a partition identified
 * by a string name
 *
 * @ops: contains AVB ops handlers
 * @partition: partition name (NUL-terminated UTF-8 string)
 * @out_size_num_bytes: returns the value of a partition size
 *
 * @return:
 *      AVB_IO_RESULT_OK, on success (GUID found)
 *      AVB_IO_RESULT_ERROR_INSUFFICIENT_SPACE, out_size_num_bytes is NULL
 *      AVB_IO_RESULT_ERROR_NO_SUCH_PARTITION, if partition was not found
 */
static AvbIOResult get_size_of_partition(AvbOps *ops,
					 const char *partition,
					 u64 *out_size_num_bytes)
{
	struct mmc_part *part;

	if (!out_size_num_bytes)
		return AVB_IO_RESULT_ERROR_INSUFFICIENT_SPACE;

	part = get_partition(ops, partition);
	if (!part)
		return AVB_IO_RESULT_ERROR_NO_SUCH_PARTITION;

	*out_size_num_bytes = part->info.blksz * part->info.size;

	return AVB_IO_RESULT_OK;
}

#ifdef CONFIG_OPTEE_TA_AVB
static AvbIOResult read_persistent_value(AvbOps *ops,
					 const char *name,
					 size_t buffer_size,
					 u8 *out_buffer,
					 size_t *out_num_bytes_read)
{
	AvbIOResult rc;
	struct tee_shm *shm_name;
	struct tee_shm *shm_buf;
	struct tee_param param[2];
	struct udevice *tee;
	size_t name_size = strlen(name) + 1;

	if (get_open_session(ops->user_data))
		return AVB_IO_RESULT_ERROR_IO;

	tee = ((struct AvbOpsData *)ops->user_data)->tee;

	rc = tee_shm_alloc(tee, name_size,
			   TEE_SHM_ALLOC, &shm_name);
	if (rc)
		return AVB_IO_RESULT_ERROR_OOM;

	rc = tee_shm_alloc(tee, buffer_size,
			   TEE_SHM_ALLOC, &shm_buf);
	if (rc) {
		rc = AVB_IO_RESULT_ERROR_OOM;
		goto free_name;
	}

	memcpy(shm_name->addr, name, name_size);

	memset(param, 0, sizeof(param));
	param[0].attr = TEE_PARAM_ATTR_TYPE_MEMREF_INPUT;
	param[0].u.memref.shm = shm_name;
	param[0].u.memref.size = name_size;
	param[1].attr = TEE_PARAM_ATTR_TYPE_MEMREF_INOUT;
	param[1].u.memref.shm = shm_buf;
	param[1].u.memref.size = buffer_size;

	rc = invoke_func(ops->user_data, TA_AVB_CMD_READ_PERSIST_VALUE,
			 2, param);
	if (rc)
		goto out;

	if (param[1].u.memref.size > buffer_size) {
		rc = AVB_IO_RESULT_ERROR_NO_SUCH_VALUE;
		goto out;
	}

	*out_num_bytes_read = param[1].u.memref.size;

	memcpy(out_buffer, shm_buf->addr, *out_num_bytes_read);

out:
	tee_shm_free(shm_buf);
free_name:
	tee_shm_free(shm_name);

	return rc;
}

static AvbIOResult write_persistent_value(AvbOps *ops,
					  const char *name,
					  size_t value_size,
					  const u8 *value)
{
	AvbIOResult rc;
	struct tee_shm *shm_name;
	struct tee_shm *shm_buf;
	struct tee_param param[2];
	struct udevice *tee;
	size_t name_size = strlen(name) + 1;

	if (get_open_session(ops->user_data))
		return AVB_IO_RESULT_ERROR_IO;

	tee = ((struct AvbOpsData *)ops->user_data)->tee;

	if (!value_size)
		return AVB_IO_RESULT_ERROR_NO_SUCH_VALUE;

	rc = tee_shm_alloc(tee, name_size,
			   TEE_SHM_ALLOC, &shm_name);
	if (rc)
		return AVB_IO_RESULT_ERROR_OOM;

	rc = tee_shm_alloc(tee, value_size,
			   TEE_SHM_ALLOC, &shm_buf);
	if (rc) {
		rc = AVB_IO_RESULT_ERROR_OOM;
		goto free_name;
	}

	memcpy(shm_name->addr, name, name_size);
	memcpy(shm_buf->addr, value, value_size);

	memset(param, 0, sizeof(param));
	param[0].attr = TEE_PARAM_ATTR_TYPE_MEMREF_INPUT;
	param[0].u.memref.shm = shm_name;
	param[0].u.memref.size = name_size;
	param[1].attr = TEE_PARAM_ATTR_TYPE_MEMREF_INPUT;
	param[1].u.memref.shm = shm_buf;
	param[1].u.memref.size = value_size;

	rc = invoke_func(ops->user_data, TA_AVB_CMD_WRITE_PERSIST_VALUE,
			 2, param);
	if (rc)
		goto out;

out:
	tee_shm_free(shm_buf);
free_name:
	tee_shm_free(shm_name);

	return rc;
}
#endif

/**
 * ============================================================================
 * AVB2.0 AvbOps alloc/initialisation/free
 * ============================================================================
 */
AvbOps *avb_ops_alloc(const char *if_typename, int boot_device)
{
	enum if_type if_type = IF_TYPE_UNKNOWN;
	struct AvbOpsData *ops_data;
	int ret;

	struct hb_avb_if_info *info =
		ll_entry_start(struct hb_avb_if_info, hb_avb_if_info);
	const int n_ents =
		ll_entry_count(struct hb_avb_if_info, hb_avb_if_info);
	struct hb_avb_if_info *entry;
	/*
	* config ops with different boot interface
	*/

	for (entry = info; entry != info + n_ents; entry++) {
		ret = entry->alloc(&ops_data, if_typename, boot_device);
		if (ret == -EINVAL)
			continue;
		if (ret)
			return NULL;
		goto setup_public_ops;
	}

	for (int i = 0; i < IF_TYPE_COUNT; i++) {
		const char *if_typename_str = blk_get_if_type_name(i);
		if (if_typename_str && !strncmp(if_typename, if_typename_str, strlen(if_typename) + 1)) {
			if_type = i;
			break;
		}
	}

	if (if_type == IF_TYPE_UNKNOWN) {
		printf("%s: Unknow interface type '%s'\n", __func__, if_typename);
		return NULL;
	}

	ops_data = avb_calloc(sizeof(struct AvbOpsData));
	if (!ops_data)
		return NULL;


	ops_data->if_type = if_type;
	ops_data->ops.get_size_of_partition = get_size_of_partition;
	ops_data->ops.read_from_partition = read_from_partition;
	ops_data->ops.write_to_partition = write_to_partition;
	ops_data->ops.get_unique_guid_for_partition =
		get_unique_guid_for_partition;

setup_public_ops:
	ops_data->ops.user_data = ops_data;
	ops_data->ops.validate_vbmeta_public_key = validate_vbmeta_public_key;
	ops_data->ops.read_rollback_index = read_rollback_index;
	ops_data->ops.write_rollback_index = write_rollback_index;
	ops_data->ops.read_is_device_unlocked = read_is_device_unlocked;

#ifdef CONFIG_OPTEE_TA_AVB
	ops_data->ops.write_persistent_value = write_persistent_value;
	ops_data->ops.read_persistent_value = read_persistent_value;
#endif

	ops_data->mmc_dev = boot_device;

	return &ops_data->ops;
}

void avb_ops_free(AvbOps *ops)
{
	struct AvbOpsData *ops_data;

	if (!ops)
		return;

	ops_data = ops->user_data;

	if (ops_data) {
#ifdef CONFIG_OPTEE_TA_AVB
		if (ops_data->tee)
			tee_close_session(ops_data->tee, ops_data->session);
#endif
		avb_free(ops_data);
	}
}
