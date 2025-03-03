#ifdef __QNXNTO__
#ifdef __aarch64__
#include <aarch64/ncurses_cfg.h>
#endif
#ifdef __arm__
#include <armv7-le/ncurses_cfg.h>
#endif
#ifdef __x86_64__
#include <x86_64/ncurses_cfg.h>
#endif
#ifdef __x86__
#include <x86/ncurses_cfg.h>
#endif
#ifdef __PPC__
#include <ppc/ncurses_cfg.h>
#endif
#endif

#if defined(__QNXNTO__) && defined(__USESRCVERSION)
#include <sys/srcversion.h>
__SRCVERSION("$URL: http://f27svn.qnx.com/svn/repos/osr/trunk/ncurses/build/ncurses_cfg.h $ $Rev: 3753 $")
#endif
