#include "dynamic_debug.h"

static dyndbg_range_t dyndbg_range_entry;

__attribute__((constructor))
static void dyndbg_autoreg_ctor(void)
{
	dyndbg_range_entry.start = __start_dyndbg;
	dyndbg_range_entry.stop = __stop_dyndbg;
	dyndbg_range_entry.next = NULL;
    dynamic_debug_register_range(&dyndbg_range_entry);
}

__attribute__((destructor))
static void dyndbg_autounreg_dtor(void)
{
    dynamic_debug_unregister_range(&dyndbg_range_entry);
}