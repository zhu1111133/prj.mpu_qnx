/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2021 ARM or its affiliates
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; version 2.
* This program is distributed in the hope that it will be useful, but
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
* or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
* for more details.
* You should have received a copy of the GNU General Public License along
* with this program; if not, write to the Free Software Foundation, Inc.,
* 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*
*/


#include "osal_io.h"
#include "system_stdlib.h"

int32_t system_memcpy(void *dst, const void *src, uint32_t size)
{
	int32_t result = 0;
	memcpy(dst, src, size);
	return result;
}

int32_t system_memset(void *ptr, uint8_t value, uint32_t size)
{
	int32_t result = 0;
	memset(ptr, value, size);
	return result;
}

int32_t system_memcpy_phy2phy(uint32_t dst_addr, uint32_t src_addr, uint32_t size)
{
	int32_t result = 0;

	void *dst = osal_iomap(dst_addr, size);
	void *src = osal_iomap(src_addr, size);

	memcpy(dst, src, size);

	osal_iounmap(src);
	osal_iounmap(dst);

	return result;
}

int32_t system_memcpy_vir2phy(uint32_t dst_addr, void *src, uint32_t size)
{
	int32_t result = 0;

	void *dst = osal_iomap(dst_addr, size);

	memcpy(dst, src, size);

	osal_iounmap(dst);

	return result;
}

int32_t system_memcpy_phy2vir(void *dst, uint32_t src_addr, uint32_t size)
{
	int32_t result = 0;

	void *src = osal_iomap(src_addr, size);
	memcpy(dst, src, size);
	osal_iounmap(src);

	return result;
}
