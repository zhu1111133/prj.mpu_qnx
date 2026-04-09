#ifndef PKGFM_STUB_UNISTD_H
#define PKGFM_STUB_UNISTD_H

#include_next <unistd.h>

#ifdef __cplusplus
namespace pkgfm_stub_detail {
inline unsigned int stub_sleep(unsigned int) { return 0; }
}
#define sleep(x) pkgfm_stub_detail::stub_sleep(x)
#endif

#endif
