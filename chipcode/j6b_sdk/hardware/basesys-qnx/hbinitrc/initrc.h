
#ifndef _INITRC_H
#define _INITRC_H

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#define INITRC_MAGIC_NUM 'S'

#define GET_PIDLIST				_IOR(INITRC_MAGIC_NUM, 1, unsigned long)
#define PRE_REBOOT				_IOR(INITRC_MAGIC_NUM, 2, unsigned long)

#endif // _INITRC_H