#ifdef __cplusplus
extern "C" {
#endif

#include <xf86drmMode.h>
#include <time.h>
#include <pattern.h>

struct buffer_object {
	uint32_t width;
	uint32_t height;
	uint32_t pitch;
	uint32_t handle;
	uint32_t size;
	void *vaddr;
	uint32_t fb_id;
};

struct crtc {
	drmModeCrtc *crtc;
	drmModeObjectProperties *props;
	drmModePropertyRes **props_info;
	drmModeModeInfo *mode;
};

struct encoder {
	drmModeEncoder *encoder;
};

struct connector {
	drmModeConnector *connector;
	drmModeObjectProperties *props;
	drmModePropertyRes **props_info;
	char *name;
};

struct fb {
	drmModeFB *fb;
};

struct plane {
	drmModePlane *plane;
	drmModeObjectProperties *props;
	drmModePropertyRes **props_info;
};

struct resources {
	struct crtc *crtcs;
	int count_crtcs;
	struct encoder *encoders;
	int count_encoders;
	struct connector *connectors;
	int count_connectors;
	struct fb *fbs;
	int count_fbs;
	struct plane *planes;
	uint32_t count_planes;
};

struct device {
	int fd;

	struct resources *resources;

	struct {
		unsigned int width;
		unsigned int height;

		unsigned int fb_id;
		struct bo *bo;
		struct bo *cursor_bo;
	} mode;

	int use_atomic;
	drmModeAtomicReq *req;
};

struct pipe_arg {
	char **cons;
	uint32_t *con_ids;
	unsigned int num_cons;
	uint32_t crtc_id;
	char mode_str[64];
	char format_str[5];
	float vrefresh;
	unsigned int fourcc;
	drmModeModeInfo *mode;
	struct crtc *crtc;
	unsigned int fb_id[2], current_fb_id;
	struct timeval start;

	int swap_count;
};

struct plane_arg {
	uint32_t plane_id;  /* the id of plane to use */
	uint32_t crtc_id;  /* the id of CRTC to bind to */
	bool has_position;
	int32_t x, y;
	uint32_t w, h;
	uint32_t roi_x, roi_y;
	uint32_t roi_w, roi_h;
	double scale;
	unsigned int fb_id;
	unsigned int old_fb_id;
	struct bo *bo;
	struct bo *old_bo;
	struct graphic_bo *gbo;
	struct graphic_bo *old_gbo;
	char format_str[5]; /* need to leave room for terminating \0 */
	unsigned int fourcc;
};

struct property_arg {
	uint32_t obj_id;
	uint32_t obj_type;
	char name[DRM_PROP_NAME_LEN+1];
	uint32_t prop_id;
	uint64_t value;
	bool optional;
};

#define MAX_IDU_NUM (2)
#define MAX_IDU_PLANE_NUM (12)
struct type_name {
	unsigned int type;
	const char *name;
};

struct vbl_info {
	unsigned int vbl_count;
	struct timeval start;
};

extern struct resources *get_resources(int32_t fd);
extern int32_t free_resources(struct resources *res);
extern void vblank_handler(int fd, unsigned int frame, unsigned int sec,
			   unsigned int usec, void *data);
extern int32_t bo_fb_create(int fd, unsigned int fourcc, const uint32_t w, const uint32_t h,
		enum util_fill_pattern pat, struct bo **out_bo, unsigned int *out_fb_id);
extern void bo_fb_destroy(int fd, struct plane_arg *p, unsigned int count);
void dump_encoders(struct device *dev);
void dump_connectors(struct device *dev);
void dump_crtcs(struct device *dev);
void dump_framebuffers(struct device *dev);
void dump_planes(struct device *dev);
			void set_mode(struct device *dev, struct pipe_arg *pipes, unsigned int count);
void dump_prop(struct device *dev, drmModePropertyPtr prop,
		      uint32_t prop_id, uint64_t value);
void atomic_set_planes(struct device *dev, struct plane_arg *p,
			      unsigned int count, bool update);
int atomic_set_plane(struct device *dev, struct plane_arg *p,
				int pattern, bool update);
void atomic_clear_mode(struct device *dev, struct pipe_arg *pipes, unsigned int count);
void clear_planes(struct device *dev, struct plane_arg *p, unsigned int count);
void atomic_clear_FB(struct device *dev, struct plane_arg *p, unsigned int count);
void atomic_clear_planes(struct device *dev, struct plane_arg *p, unsigned int count);

#ifdef __cplusplus
}
#endif
