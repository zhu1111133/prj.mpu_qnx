/* Microchip xc16-gcc built-in functions */

/* Based on DS52071B (1.10) and DS52071H (1.36) */

/* 8.10 COMPILER-SPECIFIC TYPE QUALIFIERS */
#define __psv__
#define __prog__
#define __eds__
#define __pack_upper_byte
#define __pmp__
#define __external__

/* G BUILT-IN FUNCTIONS */
#if __XC16_VERSION__ > 1010
int __builtin_ACCL__(int value);
int __builtin_ACCH__(int value);
int __builtin_ACCU__(int value);
#endif
int __builtin_add(int Accum,int value, const int shift);
int __builtin_addab(int Accum_a, int Accum_b);
#if __XC16_VERSION__ > 1010
unsigned int __builtin_addr_low__(void *symbol);
unsigned int __builtin_addr_high__(void *symbol);
unsigned int __builtin_addr_addr__(void *symbol);
#endif
void __builtin_btg(unsigned int *, unsigned int xn);
int __builtin_clr(void);
int __builtin_clr_prefetch(int **xptr, int *xval, int xincr,
  int **yptr, int *yval, int yincr, int *AWB, int AWB_accum);
int __builtin_clrwdt(void);
int __builtin_dataflashoffset(unsigned int *var);
#if __XC16_VERSION__ > 1010
void __builtin_disable_interrupts(void);
#endif
int __builtin_disi(int disi_count);
#if __XC16_VERSION__ > 1010
signed int __builtin_divf(signed int num, signed int den);
#else
unsigned int __builtin_divf(unsigned int num, unsigned int den);
#endif
signed int __builtin_divmodsd(
 signed long dividend, signed int divisor, signed int *remainder);
unsigned int __builtin_divmodud(unsigned long dividend, unsigned int divisor,
  unsigned int *remainder);
int __builtin_divsd(const long num, const int den);
unsigned int __builtin_divud(const unsigned long num, const unsigned int den);
unsigned int __builtin_dmaoffset(const void *p);
unsigned int __builtin_dmapage(const void *p);
int __builtin_ed(int sqr, int **xptr, int xincr,
  int **yptr, int yincr, int *distance);
int __builtin_edac(int Accum, int sqr,
  int **xptr, int xincr, int **yptr, int yincr, int *distance);
unsigned int __builtin_edsoffset(const void *p);
unsigned int __builtin_edspage(const void *p);
#if __XC16_VERSION__ > 1010
void __builtin_enable_interrupts(void);
#endif
int __builtin_fbcl(int value);
#if __XC16_VERSION__ > 1010
unsigned int __builtin_get_isr_state(void);
#endif
int __builtin_lac(int value, int shift);
int __builtin_lacd(long value, unsigned int shift);
int __builtin_mac(int Accum, int a, int b,
 int **xptr, int *xval, int xincr,
 int **yptr, int *yval, int yincr, int *AWB, int AWB_accum);
signed int __builtin_modsd(signed long dividend, signed int divisor);
unsigned int __builtin_modud(unsigned long dividend, unsigned int divisor);
int __builtin_movsac(int **xptr, int *xval, int xincr,
  int **yptr, int *yval, int yincr, int *AWB, int AWB_accum);
int __builtin_mpy(int a, int b, int **xptr, int *xval, int xincr,
  int **yptr, int *yval, int yincr);
int __builtin_mpyn(int a, int b, int **xptr, int *xval, int xincr,
  int **yptr, int *yval, int yincr);
int __builtin_msc(int Accum, int a, int b, int **xptr, int *xval, int xincr,
  int **yptr, int *yval, int yincr, int *AWB, int AWB_accum);
signed long __builtin_mulss(const signed int p0, const signed int p1);
signed long __builtin_mulsu(const signed int p0, const unsigned int p1);
signed long __builtin_mulus(const unsigned int p0, const signed int p1);
unsigned long __builtin_muluu(const unsigned int p0, const unsigned int p1);
void __builtin_nop(void);
unsigned int __builtin_psvpage(const void *p);
unsigned int __builtin_psvoffset(const void *p);
#if __XC16_VERSION__ > 1010
void __builtin_pwrsav(unsigned int p);
#endif
unsigned int __builtin_readsfr(const void *p);
int __builtin_return_address (const int level);
#if __XC16_VERSION__ > 1010
long __builtin_sac(int value, int shift);
int __builtin_sacd(int value, int shift);
#else
int __builtin_sac(int value, int shift);
#endif
int __builtin_sacr(int value, int shift);
#if __XC16_VERSION__ > 1010
unsigned long __builtin_section_begin(const char *name);
unsigned long __builtin_section_end(const char *name);
unsigned long __builtin_section_size(const char *name);
void __builtin_set_isr_state(unsigned int state);
#endif
int __builtin_sftac(int Accum, int shift);
#if __XC16_VERSION__ > 1010
void __builtin_software_breakpoint(void);
#endif
int __builtin_subab(int Accum_a, int Accum_b);
unsigned long __builtin_tbladdress(const void *p);
unsigned int __builtin_tbloffset(const void *p);
unsigned int __builtin_tblpage(const void *p);
unsigned int __builtin_tblrdh(unsigned int offset);
unsigned int __builtin_tblrdl(unsigned int offset);
void __builtin_tblwth(unsigned int offset, unsigned int data);
void __builtin_tblwtl(unsigned int offset, unsigned int data);
void __builtin_write_CRYOTP(void);
#if __XC16_VERSION__ > 1010
void __builtin_write_DISICNT(int DISI_save);
#endif
void __builtin_write_NVM(void);
void __builtin_write_NVM_secure(unsigned int key1, unsigned int key2);
void __builtin_write_OSCCONH(unsigned char value);
void __builtin_write_OSCCONL(unsigned char value);
void __builtin_write_PWMSFR(volatile unsigned int *PWM_sfr,
unsigned int value, volatile unsigned int *PWM_KEY);
void __builtin_write_RTCWEN(void);
#if __XC16_VERSION__ > 1010
void __builtin_write_RTCC_WRLOCK(void);

/* These are more recent ones that probably need a higher XC16_VERSION check but there's no way to find
   out what the exact check would be. Having extra ones should not have any major downside to older compilers. */

int __builtin_flim(int value, int high, int low);
int __builtin_flim_excess(int value, int high, int low, int *excess);
int __builtin_flimv_excess(int value, int high, int low, int *excess);
int __builtin_popcount(unsigned int num);
int __builtin_popcountl(unsigned long num);
unsigned short __builtin_swap(unsigned short word);
unsigned char __builtin_swap_byte(unsigned char byte);
void __builtin_write_RPCON(unsigned int value);

#endif
