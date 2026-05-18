#ifndef UCMM_VPKGFUNCTIONMANAGER_POSIX_STUBS_HPP
#define UCMM_VPKGFUNCTIONMANAGER_POSIX_STUBS_HPP

#include <cstdint>

inline int& g_stubOpenResult() { static int v = 3; return v; }
inline int& g_stubFtruncateResult() { static int v = 0; return v; }
inline int& g_stubCloseResult() { static int v = 0; return v; }
inline int& g_stubUnlinkResult() { static int v = 0; return v; }

inline int stub_open(const char*, int, ...) { return g_stubOpenResult(); }
inline int stub_ftruncate(int, off_t) { return g_stubFtruncateResult(); }
inline int stub_close(int) { return g_stubCloseResult(); }
inline int stub_unlink(const char*) { return g_stubUnlinkResult(); }

#define unlink(path) stub_unlink(path)

#endif
