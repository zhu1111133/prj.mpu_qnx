#ifndef __TEST_VPS_API_LOOPS_H__
#define __TEST_VPS_API_LOOPS_H__

#ifdef __cplusplus
extern "C" {
#endif

#define VIO_INIT 1
#define CAM_INIT 2
#define VIO_START 4
#define CAM_START 8
#define VIO_DEINIT 1
#define CAM_DEINIT 2
#define VIO_STOP 4
#define CAM_STOP 8

#define BIT(n) (1UL << (n))
#define TEST_SUCCESS 0
#define DEFAULT_CAM_INDEX 0
#define MAX_PIPE 24

extern char* vpm_cfg_file;
extern char* cam_cfg_file;
extern int pipe_mask;
extern int test_loops;

#ifdef __cplusplus
}
#endif
#endif