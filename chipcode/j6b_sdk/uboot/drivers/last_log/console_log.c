#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <last_log.h>
#include <dm.h>
#include <cpu_func.h>

DECLARE_GLOBAL_DATA_PTR;

/*
 * Console buffer memory layout. Total size is CONFIG_CONSOLE_RECORD_OUT_SIZE. The buffer is split equally:
 *   - Left half  : used by SPL for log recording.
 *   - Right half : used by U-Boot for log recording.
 *
 *    WP                start                                                         end
 *    |-----------------|---------------------------------------------------------------|
 *    | 32 byte for wp  | SPL logs  and  U-Boot logs                                    |
 *    |-----------------|---------------------------------------------------------------|
 */
int plat_console_record_init(void)
{
#ifdef CONFIG_SPL_BUILD
#if CONFIG_CONSOLE_RECORD_OUT_ADDR > 0
	struct console_record_header *header = (struct console_record_header *)CONFIG_CONSOLE_RECORD_OUT_WP;
	header->magic = CONSOLE_RECORD_MAGIC;
	memset((void *)CONFIG_CONSOLE_RECORD_OUT_ADDR, 0, CONFIG_CONSOLE_RECORD_OUT_SIZE);
	membuff_init((struct membuff *)&gd->console_out, (char *)CONFIG_CONSOLE_RECORD_OUT_ADDR,
		     CONFIG_CONSOLE_RECORD_OUT_SIZE);
	gd->console_in.start = NULL;
	gd->flags |= GD_FLG_RECORD;
	gd->flags &= ~GD_FLG_RECORD_OVF;
#endif /* CONFIG_CONSOLE_RECORD_OUT_ADDR > 0 */
	return 0;
#else /* CONFIG_SPL_BUILD */

#if CONFIG_CONSOLE_RECORD_OUT_ADDR > 0
	/* run in uboot */
	int ret = 0;
	/* Before relocation, initialize head; after relocation, reuse previous head */
	struct console_record_header *header = (struct console_record_header *)CONFIG_CONSOLE_RECORD_OUT_WP;
	char *head = header->head;
	if ((gd->flags & GD_FLG_RELOC) && gd->console_out.start) {
		head = gd->console_out.head;
	}

	membuff_init((struct membuff *)&gd->console_out, (char *)CONFIG_CONSOLE_RECORD_OUT_ADDR,
		     CONFIG_CONSOLE_RECORD_OUT_SIZE);

	if (head >= (char *)CONFIG_CONSOLE_RECORD_OUT_ADDR &&
	    head < (char *)CONFIG_CONSOLE_RECORD_OUT_ADDR + CONFIG_CONSOLE_RECORD_OUT_SIZE) {
		gd->console_out.head = head;
	} else {
		head = (char *)CONFIG_CONSOLE_RECORD_OUT_ADDR + (CONFIG_CONSOLE_RECORD_OUT_SIZE >> 1);
	}

	gd->flags |= GD_FLG_RECORD;
	gd->flags &= ~GD_FLG_RECORD_OVF;
	pr_debug("console: record buffer start: %p, end: %p, head: %p, tail: %p\n", gd->console_out.start,
		 gd->console_out.end, gd->console_out.head, gd->console_out.tail);

	if (membuff_new((struct membuff *)&gd->console_in, CONFIG_CONSOLE_RECORD_IN_SIZE)) {
		printf("console: membuff_new failed: %d\n", ret);
	}

	return 0;
#endif /* CONFIG_CONSOLE_RECORD_OUT_ADDR > 0 */
#endif /* CONFIG_SPL_BUILD */

	return -1;
}

void plat_console_record_flush(void)
{
#ifndef CONFIG_SPL_BUILD
#if CONFIG_CONSOLE_RECORD_OUT_ADDR > 0
	if (dcache_status())
		flush_dcache_range((uint64_t)CONFIG_CONSOLE_RECORD_OUT_ADDR,
				(uint64_t)CONFIG_CONSOLE_RECORD_OUT_ADDR + CONFIG_CONSOLE_RECORD_OUT_SIZE);
#endif /* CONFIG_CONSOLE_RECORD_OUT_ADDR > 0 */
#endif /* CONFIG_SPL_BUILD */
}