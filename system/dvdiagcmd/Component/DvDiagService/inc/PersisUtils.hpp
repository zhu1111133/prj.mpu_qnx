#ifndef PERSIS_UTILS
#define PERSIS_UTILS

#include "com/bosch/wave3/dvdiag/dvdiagcmd_proxy.h"

/* Include ara-libs */
#include <ara/core/future.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/log/logger.h>
#include <ara/per/key_value_storage.h>


class PersisUtils
{
private:
    ara::per::SharedHandle<ara::per::KeyValueStorage> m_kvsHandle;
    ara::log::Logger& myLogger;


public:
    PersisUtils();
    ~PersisUtils() = default;
    void initialize();
    bool writeToDB(const string& f_key, const string& f_value);
    bool readFromDB(const string& f_key, string& f_value);
    bool flush();
};
#endif//PERSIS_UTILS