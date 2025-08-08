#ifndef J6_SLOGF_H
#define J6_SLOGF_H
__attribute__(( visibility ("hidden") )) int dwc_dma_slog2_init(void);
__attribute__(( visibility ("hidden") )) int dwc_dma_slogf(const unsigned char severity, const char * const fmt, ...) __attribute__ ((format(printf, 2, 3)));
#endif 

