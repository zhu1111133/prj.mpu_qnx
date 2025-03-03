#ifndef __VPM_STITCH_CASE__
#define __VPM_STITCH_CASE__

#include "vpm_test.h"
#include "stitch_process.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

//Only For Haps test (some pipe has no data(using real pipe data instead))

typedef struct stitch_multi_context_s {
	int real_pipe; //mark the pipe provides data
	FAKE_STITCH_MODE fake_mode; //data from one pipe for Four or two process then stitch
	vpm_test_context *multi_context; //all pipe context
} stitch_multi_context_t;

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
