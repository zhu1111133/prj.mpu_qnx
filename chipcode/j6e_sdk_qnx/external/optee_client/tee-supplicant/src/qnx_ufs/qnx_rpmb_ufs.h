#ifndef QNX_RPMB_UFS_H
#define RPMB_UFS_H

#include <stdint.h>
#include <stddef.h>

uint32_t qnx_ufs_rpmb_process_request_unlocked(void *req, size_t req_size, void *rsp, size_t rsp_size);

#endif /* QNX_RPMB_UFS_H */
