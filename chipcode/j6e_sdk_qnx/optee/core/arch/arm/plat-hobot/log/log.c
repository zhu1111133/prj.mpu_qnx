#include "bitops.h"
#include "stdint.h"
#include "stddef.h"
#include "hsm_log.h"

struct hobot_log_handle {
	volatile uint32_t rp;
	volatile uint32_t wp;
	volatile uint32_t used_rp;
	uint32_t reserved;
	char log_buf[0];
} __attribute__((aligned(4)));

#define LOG_MODIFY_TIMEOUT 100

#define LOG_HANDLE_SIZE sizeof(struct hobot_log_handle)

#define LOG_BUF_ACCESS 0

static struct hobot_log_handle *g_log_handle = NULL;
static unsigned long *g_log_handle_status = (unsigned long *)OPTEE_LOG_LOCK;
static uint32_t log_buf_len = (OPTEE_LOG_START_PTR - LOG_HANDLE_SIZE); 

static int hobot_log_handle_check(void)
{
	if (NULL == g_log_handle ||
	    g_log_handle->wp >= log_buf_len ||
	    g_log_handle->rp >= log_buf_len) {
		g_log_handle = NULL;
		// ERROR("hobot log handle is invalid !\n");
		return -1;
	}

	return 0;
}

static void hobot_writeb(unsigned long addr, char c)
{
	int off = (addr % 4);
	uint32_t val = 0;
	unsigned long addr_align = (addr & (~0x3));

	val = *(volatile uint32_t *)addr_align;

	val = ((val & ~(0xff << (off * 8))) | (c << (off * 8)));

	*(volatile uint32_t *)addr_align = val;
}

static void hobot_putc(unsigned char c)
{
	int is_full = 0;
	uint32_t wp = 0, rp = 0;

	if (hobot_log_handle_check()) {
		return;
	}

	wp = g_log_handle->wp;
	rp = g_log_handle->rp;
	if (wp == rp) { ///< wp == rp full
		is_full = 1;
	}

	if(wp == g_log_handle->used_rp) {
		g_log_handle->used_rp = wp + 1;
		if (g_log_handle->used_rp >= log_buf_len) {
			g_log_handle->used_rp = 0;
		}
	}

	//g_log_handle->log_buf[wp] = c;
	hobot_writeb((unsigned long)&g_log_handle->log_buf[wp], c);
	wp++;
	if (wp >= log_buf_len) {
		wp = 0;
	}
	g_log_handle->wp = wp;

	if (is_full) {
		g_log_handle->rp = wp;
	}

	return;
}

static int32_t hobot_log_write(int c)
{
	int is_set_access_bit = 0;
	uint32_t wp = 0, rp = 0;
	uint32_t cnt = 1;

	if (hobot_log_handle_check()) {
		g_log_handle = NULL;
		// Log(ERROR, "bl31 log handle has been covered: buf_len: %x, status: %lx\n",
		//       log_buf_len, (unsigned long)g_log_handle_status);
		return -1;
	}

	wp = g_log_handle->wp;
	rp = g_log_handle->rp;

        if (wp == rp) { ///< log buf is full
		is_set_access_bit = 1;
		if (test_and_set_bit(
			    LOG_BUF_ACCESS,
			    g_log_handle_status)) { ///< full, data is reading
			while (cnt < LOG_MODIFY_TIMEOUT) {
				if (!test_and_set_bit(LOG_BUF_ACCESS,
						      g_log_handle_status)) {
					break;
				}
				if (cnt > LOG_MODIFY_TIMEOUT) {
					return -1;
				}
				for (int32_t i = 0; i < cnt; ++i);
				cnt = cnt * 2;
			}
		}
	}

	hobot_putc((unsigned char)c);

        if (is_set_access_bit) {
		clear_bit(LOG_BUF_ACCESS, g_log_handle_status);
	}

	return 0;
}

void plat_trace_ext_puts(const char *str)
{
	const char *p;

	for (p = str; *p; p++)
		hobot_log_write(*p);
}
