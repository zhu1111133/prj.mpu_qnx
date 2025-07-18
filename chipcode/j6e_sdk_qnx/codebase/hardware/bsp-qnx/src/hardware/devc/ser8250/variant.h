/*
 * Copyright (c) 2008, 2022, BlackBerry Limited.
 *
 * Licensed under the Apache License, Version 2.0 (the "License"). You
 * may not reproduce, modify or distribute this software except in
 * compliance with the License. You may obtain a copy of the License
 * at: http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" basis,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 */

#ifndef VARIANT_H_
#define VARIANT_H_

#ifndef write_8250
#if defined(__X86_64__)
#define	write_8250(__port, __val)	(out8((uint16_t)(__port), (__val)))
#else
#define	write_8250(__port, __val)	(out8((__port), (__val)))
#endif
#endif

#ifndef read_8250
#if defined(__X86_64__)
#define	read_8250(__port)	(in8((uint16_t)(__port)))
#else
#define	read_8250(__port)	(in8((__port)))
#endif
#endif

#endif /* VARIANT_H_ */
