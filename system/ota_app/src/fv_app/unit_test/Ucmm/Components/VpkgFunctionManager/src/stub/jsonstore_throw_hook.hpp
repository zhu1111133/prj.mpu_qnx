#ifndef UCMM_JSONSTORE_THROW_HOOK_HPP
#define UCMM_JSONSTORE_THROW_HOOK_HPP

inline bool& g_jsonStoreTryThrow() { static bool v = false; return v; }
#define JSON_TRY_GUARD do { if (g_jsonStoreTryThrow()) { throw 42; } } while(false)

#endif
