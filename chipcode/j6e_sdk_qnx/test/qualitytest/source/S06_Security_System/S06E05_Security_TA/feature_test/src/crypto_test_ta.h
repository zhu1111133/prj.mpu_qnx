/*
 * Copyright (c) 2016-2017, Linaro Limited
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 * this list of conditions and the following disclaimer in the documentation
 * and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */
#ifndef TA_CRYPTO_TEST_TA_H
#define TA_CRYPTO_TEST_TA_H

/* TEE/TEEC succeed is 0, error starts from 0xF0000000.
   So our error code can start from 1 */
#define CRYPTO_TA_PARAM_ERROR		0x01
#define CRYPTO_TA_DATA_ERROR		0x02

/*
 * This UUID is generated with uuidgen
 * the ITU-T UUID generator at http://www.itu.int/ITU-T/asn1/uuid.html
 */
#define TA_CRYPTO_TEST_TA_UUID \
	{ 0x175b4757, 0x9713, 0x4c5a, \
		{ 0xa7, 0xec, 0x50, 0x48, 0x58, 0xf9, 0x15, 0x3f} }

/* these commands are pre-mapped with CA's case ID */
#define	TA_CRYPTO_TEST_TA_CMD_TEST_AK			0x00
#define	TA_CRYPTO_TEST_TA_CMD_TEST_AEAD			0x01
#define	TA_CRYPTO_TEST_TA_CMD_TEST_SK			0x02
#define	TA_CRYPTO_TEST_TA_CMD_TEST_HASH			0x03
#define	TA_CRYPTO_TEST_TA_CMD_TEST_KPP			0x04
#define	TA_CRYPTO_TEST_TA_CMD_TEST_SM9			0x05

#endif /*TA_CRYPTO_TEST_TA_H*/
