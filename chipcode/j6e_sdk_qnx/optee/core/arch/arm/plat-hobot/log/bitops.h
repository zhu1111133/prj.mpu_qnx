#ifndef __BITOPS_H
#define __BITOPS_H

void clear_bit(int nr, volatile unsigned long *p);
int test_and_set_bit(int nr, volatile unsigned long *p);

#endif //__BITOPS_H