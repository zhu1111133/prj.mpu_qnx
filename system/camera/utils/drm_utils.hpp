#ifndef MVC_DRM_UTILS
#define MVC_DRM_UTILS
#include <libdrm/drm.h>
#include <xf86drm.h>
#include <xf86drmMode.h>
#include <stdint.h>

uint32_t get_drm_property_id(int drm_fd, drmModeObjectProperties *props, const char *name);
#endif