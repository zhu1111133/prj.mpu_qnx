#ifndef __MMAN_H_INCLUDED
#define __MMAN_H_INCLUDED

extern int mock_timekday;
int settimeofday(const struct timeval *tv, const struct timezone *tz);
#endif