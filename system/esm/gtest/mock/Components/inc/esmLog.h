#ifndef ESM_LOG_H
#define ESM_LOG_H

//#include <stdio.h>
#include "ara/log/logger.h"
#include "esmType.h"

extern char_t logBuf[1000];
extern char_t *logBufPt;

extern void EsmLogInit(void);

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

extern ara::log::Logger *esmLogger;

#define ESM_LOG_V(...) (esmLogger->LogVerbose()<<__FILE__<<"<"<<__LINE__<<">:")
#define ESM_LOG_D(...) (esmLogger->LogDebug()<<__FILE__<<"<"<<__LINE__<<">:")
#define ESM_LOG_I(...) (esmLogger->LogInfo()<<__FILE__<<"<"<<__LINE__<<">:")
#define ESM_LOG_W(...) (esmLogger->LogWarn()<<__FILE__<<"<"<<__LINE__<<">:")
#define ESM_LOG_E(...) (esmLogger->LogError()<<__FILE__<<"<"<<__LINE__<<">:")


#ifdef  __cplusplus
}
#endif /* __cplusplus */
#endif