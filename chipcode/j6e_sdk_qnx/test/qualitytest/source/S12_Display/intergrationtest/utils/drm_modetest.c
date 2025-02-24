#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <inttypes.h>
#include <sys/time.h>
#include <assert.h>
#include <math.h>

#include <common.h>
#include <pattern.h>
#include <drm_modetest.h>
#include <drm_buffers.h>
#include "drm_mode.h"
#include "test_log_utils.h"

#include <xf86drm.h>
#include <xf86drmMode.h>
#include <drm_fourcc.h>

static enum util_fill_pattern primary_fill = UTIL_PATTERN_SMPTE;

#define bit_name_fn(res)					\
const char * res##_str(int type) {				\
	unsigned int i;						\
	const char *sep = "";					\
	for (i = 0; i < ARRAY_SIZE(res##_names); i++) {		\
		if (type & (1 << i)) {				\
			printf("%s%s", sep, res##_names[i]);	\
			sep = ", ";				\
		}						\
	}							\
	return NULL;						\
}

static const char *mode_type_names[] = {
	"builtin",
	"clock_c",
	"crtc_c",
	"preferred",
	"default",
	"userdef",
	"driver",
};

static bit_name_fn(mode_type)

static const char *mode_flag_names[] = {
	"phsync",
	"nhsync",
	"pvsync",
	"nvsync",
	"interlace",
	"dblscan",
	"csync",
	"pcsync",
	"ncsync",
	"hskew",
	"bcast",
	"pixmux",
	"dblclk",
	"clkdiv2"
};

static bit_name_fn(mode_flag)

static inline int64_t U642I64(uint64_t val)
{
	return (int64_t)*((int64_t *)&val);
}

static const char *util_lookup_type_name(unsigned int type,
					 const struct type_name *table,
					 unsigned int count)
{
	uint32_t i;

	for (i = 0; i < count; i++)
		if (table[i].type == type)
			return table[i].name;

	return NULL;
}

static float mode_vrefresh(drmModeModeInfo *mode)
{
	return  mode->clock * 1000.00
			/ (mode->htotal * mode->vtotal);
}

static const struct type_name connector_type_names[] = {
	{ DRM_MODE_CONNECTOR_Unknown, "unknown" },
	{ DRM_MODE_CONNECTOR_VGA, "VGA" },
	{ DRM_MODE_CONNECTOR_DVII, "DVI-I" },
	{ DRM_MODE_CONNECTOR_DVID, "DVI-D" },
	{ DRM_MODE_CONNECTOR_DVIA, "DVI-A" },
	{ DRM_MODE_CONNECTOR_Composite, "composite" },
	{ DRM_MODE_CONNECTOR_SVIDEO, "s-video" },
	{ DRM_MODE_CONNECTOR_LVDS, "LVDS" },
	{ DRM_MODE_CONNECTOR_Component, "component" },
	{ DRM_MODE_CONNECTOR_9PinDIN, "9-pin DIN" },
	{ DRM_MODE_CONNECTOR_DisplayPort, "DP" },
	{ DRM_MODE_CONNECTOR_HDMIA, "HDMI-A" },
	{ DRM_MODE_CONNECTOR_HDMIB, "HDMI-B" },
	{ DRM_MODE_CONNECTOR_TV, "TV" },
	{ DRM_MODE_CONNECTOR_eDP, "eDP" },
	{ DRM_MODE_CONNECTOR_VIRTUAL, "Virtual" },
	{ DRM_MODE_CONNECTOR_DSI, "DSI" },
	{ DRM_MODE_CONNECTOR_DPI, "DPI" },
};

const char *util_lookup_connector_type_name(unsigned int type)
{
	return util_lookup_type_name(type, connector_type_names,
				     ARRAY_SIZE(connector_type_names));
}

static const struct type_name connector_status_names[] = {
	{ DRM_MODE_CONNECTED, "connected" },
	{ DRM_MODE_DISCONNECTED, "disconnected" },
	{ DRM_MODE_UNKNOWNCONNECTION, "unknown" },
};

const char *util_lookup_connector_status_name(unsigned int status)
{
	return util_lookup_type_name(status, connector_status_names,
				     ARRAY_SIZE(connector_status_names));
}

int32_t free_resources(struct resources *res)
{
	int32_t i;
	int32_t ret = -1;

	if (!res)
		return ret;

#define free_resource(_res, type, Type)					\
	do {									\
		if (!(_res)->type##s)						\
			break;							\
		for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
			if (!(_res)->type##s[i].type)				\
				break;						\
			drmModeFree##Type((_res)->type##s[i].type);		\
		}								\
		free((_res)->type##s);						\
	} while (0)

#define free_properties(_res, type)					\
	do {									\
		for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
			unsigned int j;										\
			for (j = 0; j < res->type##s[i].props->count_props; ++j)\
				drmModeFreeProperty(res->type##s[i].props_info[j]);\
			free(res->type##s[i].props_info);			\
			drmModeFreeObjectProperties(res->type##s[i].props);	\
		}								\
	} while (0)

	free_properties(res, plane);
	free_resource(res, plane, Plane);

	free_properties(res, connector);
	free_properties(res, crtc);

	for (i = 0; i < res->count_connectors; i++)
		free(res->connectors[i].name);

	free_resource(res, fb, FB);
	free_resource(res, connector, Connector);
	free_resource(res, encoder, Encoder);
	free_resource(res, crtc, Crtc);

	free(res);

	return 0;
}

struct resources *get_resources(int32_t fd)
{
	drmModeRes *_res;
	drmModePlaneRes *plane_res;
	struct resources *res;
	int i;

	res = calloc(1, sizeof(*res));
	if (res == 0)
		return NULL;

	drmSetClientCap(fd, DRM_CLIENT_CAP_UNIVERSAL_PLANES, 1);

	_res = drmModeGetResources(fd);
	if (!_res) {
		disp_gtest_err("drmModeGetResources failed: %s\n",
			strerror(errno));
		free(res);
		return NULL;
	}

	res->count_crtcs = _res->count_crtcs;
	res->count_encoders = _res->count_encoders;
	res->count_connectors = _res->count_connectors;
	res->count_fbs = _res->count_fbs;

	res->crtcs = calloc(res->count_crtcs, sizeof(*res->crtcs));
	res->encoders = calloc(res->count_encoders, sizeof(*res->encoders));
	res->connectors = calloc(res->count_connectors, sizeof(*res->connectors));
	res->fbs = calloc(res->count_fbs, sizeof(*res->fbs));

	if (!res->crtcs || !res->encoders || !res->connectors || !res->fbs) {
	    drmModeFreeResources(_res);
		goto error;
    }

#define get_resource(_res, __res, type, Type)					\
	do {									\
		for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
			uint32_t type##id = (__res)->type##s[i];			\
			(_res)->type##s[i].type =							\
				drmModeGet##Type(fd, type##id);			\
			if (!(_res)->type##s[i].type)						\
				disp_gtest_err("could not get %s %i: %s\n",	\
					#type, type##id,							\
					strerror(errno));			\
		}								\
	} while (0)

	get_resource(res, _res, crtc, Crtc);
	get_resource(res, _res, encoder, Encoder);
	get_resource(res, _res, connector, Connector);
	get_resource(res, _res, fb, FB);

	drmModeFreeResources(_res);

	/* Set the name of all connectors based on the type name and the per-type ID. */
	for (i = 0; i < res->count_connectors; i++) {
		struct connector *connector = &res->connectors[i];
		drmModeConnector *conn = connector->connector;
		int num;

		num = asprintf(&connector->name, "%s-%u",
			 util_lookup_connector_type_name(conn->connector_type),
			 conn->connector_type_id);
		if (num < 0)
			goto error;
	}

#define get_properties(_res, type, Type)					\
	do {									\
		for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
			struct type *obj = &res->type##s[i];			\
			unsigned int j;						\
			obj->props =						\
				drmModeObjectGetProperties(fd, obj->type->type##_id, \
							   DRM_MODE_OBJECT_##Type); \
			if (!obj->props) {					\
				fprintf(stderr,					\
					"could not get %s %i properties: %s\n", \
					#type, obj->type->type##_id,		\
					strerror(errno));			\
				continue;					\
			}							\
			obj->props_info = calloc(obj->props->count_props,	\
						 sizeof(*obj->props_info));	\
			if (!obj->props_info)					\
				continue;					\
			for (j = 0; j < obj->props->count_props; ++j)		\
				obj->props_info[j] =				\
					drmModeGetProperty(fd, obj->props->props[j]); \
		}								\
	} while (0)

	get_properties(res, crtc, CRTC);
	get_properties(res, connector, CONNECTOR);

	for (i = 0; i < res->count_crtcs; ++i)
		res->crtcs[i].mode = &res->crtcs[i].crtc->mode;

	plane_res = drmModeGetPlaneResources(fd);
	if (!plane_res) {
		disp_gtest_err("drmModeGetPlaneResources failed: %s\n",
			strerror(errno));
		return res;
	}

	res->count_planes = plane_res->count_planes;

	res->planes = calloc(res->count_planes, sizeof(*res->planes));
	if (!res->planes) {
		drmModeFreePlaneResources(plane_res);
		goto error;
	}

	get_resource(res, plane_res, plane, Plane);
	drmModeFreePlaneResources(plane_res);
	get_properties(res, plane, PLANE);

	return res;

error:
	free_resources(res);
	return NULL;
}

void dump_fourcc(uint32_t fourcc)
{
	printf(" %c%c%c%c",
		fourcc,
		fourcc >> 8,
		fourcc >> 16,
		fourcc >> 24);
}

static const struct type_name encoder_type_names[] = {
	{ DRM_MODE_ENCODER_NONE, "none" },
	{ DRM_MODE_ENCODER_DAC, "DAC" },
	{ DRM_MODE_ENCODER_TMDS, "TMDS" },
	{ DRM_MODE_ENCODER_LVDS, "LVDS" },
	{ DRM_MODE_ENCODER_TVDAC, "TVDAC" },
	{ DRM_MODE_ENCODER_VIRTUAL, "Virtual" },
	{ DRM_MODE_ENCODER_DSI, "DSI" },
	{ DRM_MODE_ENCODER_DPMST, "DPMST" },
	{ DRM_MODE_ENCODER_DPI, "DPI" },
};

const char *util_lookup_encoder_type_name(unsigned int type)
{
	return util_lookup_type_name(type, encoder_type_names,
				     ARRAY_SIZE(encoder_type_names));
}

void dump_encoders(struct device *dev)
{
	drmModeEncoder *encoder;
	int i;

	printf("Encoders:\n");
	printf("id\tcrtc\ttype\tpossible crtcs\tpossible clones\t\n");
	for (i = 0; i < dev->resources->count_encoders; i++) {
		encoder = dev->resources->encoders[i].encoder;
		if (!encoder)
			continue;

		printf("%d\t%d\t%s\t0x%08x\t0x%08x\n",
		       encoder->encoder_id,
		       encoder->crtc_id,
		       util_lookup_encoder_type_name(encoder->encoder_type),
		       encoder->possible_crtcs,
		       encoder->possible_clones);
	}
	printf("\n");
}

void dump_mode(drmModeModeInfo *mode, int index)
{
	printf("  #%i %s %.2f %d %d %d %d %d %d %d %d %d",
	       index,
	       mode->name,
	       mode_vrefresh(mode),
	       mode->hdisplay,
	       mode->hsync_start,
	       mode->hsync_end,
	       mode->htotal,
	       mode->vdisplay,
	       mode->vsync_start,
	       mode->vsync_end,
	       mode->vtotal,
	       mode->clock);

	printf(" flags: ");
	mode_flag_str(mode->flags);
	printf("; type: ");
	mode_type_str(mode->type);
	printf("\n");
}

void dump_blob(struct device *dev, uint32_t blob_id)
{
	uint32_t i;
	unsigned char *blob_data;
	drmModePropertyBlobPtr blob;

	blob = drmModeGetPropertyBlob(dev->fd, blob_id);
	if (!blob) {
		printf("\n");
		return;
	}

	blob_data = blob->data;

	for (i = 0; i < blob->length; i++) {
		if (i % 16 == 0)
			printf("\n\t\t\t");
		printf("%.2hhx", blob_data[i]);
	}
	printf("\n");

	drmModeFreePropertyBlob(blob);
}

static const char *modifier_to_string(uint64_t modifier)
{
	static char mod_string[4096];

	char *modifier_name = drmGetFormatModifierName(modifier);
	char *vendor_name = drmGetFormatModifierVendor(modifier);
	memset(mod_string, 0x00, sizeof(mod_string));

	if (!modifier_name) {
		if (vendor_name)
			snprintf(mod_string, sizeof(mod_string), "%s_%s",
				 vendor_name, "UNKNOWN_MODIFIER");
		else
			snprintf(mod_string, sizeof(mod_string), "%s_%s",
				 "UNKNOWN_VENDOR", "UNKNOWN_MODIFIER");
		/* safe, as free is no-op for NULL */
		free(vendor_name);
		return mod_string;
	}

	if (modifier == DRM_FORMAT_MOD_LINEAR) {
		snprintf(mod_string, sizeof(mod_string), "%s", modifier_name);
		free(modifier_name);
		free(vendor_name);
		return mod_string;
	}

	snprintf(mod_string, sizeof(mod_string), "%s_%s",
		 vendor_name, modifier_name);

	free(modifier_name);
	free(vendor_name);
	return mod_string;
}

void dump_in_formats(struct device *dev, uint32_t blob_id)
{
	drmModeFormatModifierIterator iter = {0};
	drmModePropertyBlobPtr blob;
	uint32_t fmt = 0;

	printf("\t\tin_formats blob decoded:\n");
	blob = drmModeGetPropertyBlob(dev->fd, blob_id);
	if (!blob) {
		printf("\n");
		return;
	}

	while (drmModeFormatModifierBlobIterNext(blob, &iter)) {
		if (!fmt || fmt != iter.fmt) {
			printf("%s\t\t\t", !fmt ? "" : "\n");
			fmt = iter.fmt;
			dump_fourcc(fmt);
			printf(": ");
		}

		printf(" %s", modifier_to_string(iter.mod));
	}

	printf("\n");

	drmModeFreePropertyBlob(blob);
}

void dump_prop(struct device *dev, drmModePropertyPtr prop,
		      uint32_t prop_id, uint64_t value)
{
	int i;
	printf("\t%d", prop_id);
	if (!prop) {
		printf("\n");
		return;
	}

	printf(" %s:\n", prop->name);

	printf("\t\tflags:");
	if (prop->flags & DRM_MODE_PROP_PENDING)
		printf(" pending");
	if (prop->flags & DRM_MODE_PROP_IMMUTABLE)
		printf(" immutable");
	if (drm_property_type_is(prop, DRM_MODE_PROP_SIGNED_RANGE))
		printf(" signed range");
	if (drm_property_type_is(prop, DRM_MODE_PROP_RANGE))
		printf(" range");
	if (drm_property_type_is(prop, DRM_MODE_PROP_ENUM))
		printf(" enum");
	if (drm_property_type_is(prop, DRM_MODE_PROP_BITMASK))
		printf(" bitmask");
	if (drm_property_type_is(prop, DRM_MODE_PROP_BLOB))
		printf(" blob");
	if (drm_property_type_is(prop, DRM_MODE_PROP_OBJECT))
		printf(" object");
	printf("\n");

	if (drm_property_type_is(prop, DRM_MODE_PROP_SIGNED_RANGE)) {
		printf("\t\tvalues:");
		for (i = 0; i < prop->count_values; i++)
			printf(" %"PRId64, U642I64(prop->values[i]));
		printf("\n");
	}

	if (drm_property_type_is(prop, DRM_MODE_PROP_RANGE)) {
		printf("\t\tvalues:");
		for (i = 0; i < prop->count_values; i++)
			printf(" %"PRIu64, prop->values[i]);
		printf("\n");
	}

	if (drm_property_type_is(prop, DRM_MODE_PROP_ENUM)) {
		printf("\t\tenums:");
		for (i = 0; i < prop->count_enums; i++)
			printf(" %s=%llu", prop->enums[i].name,
			       prop->enums[i].value);
		printf("\n");
	} else if (drm_property_type_is(prop, DRM_MODE_PROP_BITMASK)) {
		printf("\t\tvalues:");
		for (i = 0; i < prop->count_enums; i++)
			printf(" %s=0x%llx", prop->enums[i].name,
			       (1LL << prop->enums[i].value));
		printf("\n");
	} else {
		assert(prop->count_enums == 0);
	}

	if (drm_property_type_is(prop, DRM_MODE_PROP_BLOB)) {
		printf("\t\tblobs:\n");
		for (i = 0; i < prop->count_blobs; i++)
			dump_blob(dev, prop->blob_ids[i]);
		printf("\n");
	} else {
		assert(prop->count_blobs == 0);
	}

	printf("\t\tvalue:");
	if (drm_property_type_is(prop, DRM_MODE_PROP_BLOB))
		dump_blob(dev, value);
	else if (drm_property_type_is(prop, DRM_MODE_PROP_SIGNED_RANGE))
		printf(" %"PRId64"\n", value);
	else
		printf(" %"PRIu64"\n", value);

	if (strcmp(prop->name, "IN_FORMATS") == 0)
		dump_in_formats(dev, value);
}

void dump_connectors(struct device *dev)
{
	int i, j;

	printf("Connectors:\n");
	printf("id\tencoder\tstatus\t\tname\t\tsize (mm)\tmodes\tencoders\n");
	for (i = 0; i < dev->resources->count_connectors; i++) {
		struct connector *_connector = &dev->resources->connectors[i];
		drmModeConnector *connector = _connector->connector;
		if (!connector)
			continue;

		printf("%d\t%d\t%s\t%-15s\t%dx%d\t\t%d\t",
		       connector->connector_id,
		       connector->encoder_id,
		       util_lookup_connector_status_name(connector->connection),
		       _connector->name,
		       connector->mmWidth, connector->mmHeight,
		       connector->count_modes);

		for (j = 0; j < connector->count_encoders; j++)
			printf("%s%d", j > 0 ? ", " : "", connector->encoders[j]);
		printf("\n");

		if (connector->count_modes) {
			printf("  modes:\n");
			printf("\tindex name refresh (Hz) hdisp hss hse htot vdisp "
			       "vss vse vtot\n");
			for (j = 0; j < connector->count_modes; j++)
				dump_mode(&connector->modes[j], j);
		}

		if (_connector->props) {
			printf("  props:\n");
			for (j = 0; j < (int)_connector->props->count_props; j++)
				dump_prop(dev, _connector->props_info[j],
					  _connector->props->props[j],
					  _connector->props->prop_values[j]);
		}
	}
	printf("\n");
}

void dump_crtcs(struct device *dev)
{
	int i;
	uint32_t j;

	printf("CRTCs:\n");
	printf("id\tfb\tpos\tsize\n");
	for (i = 0; i < dev->resources->count_crtcs; i++) {
		struct crtc *_crtc = &dev->resources->crtcs[i];
		drmModeCrtc *crtc = _crtc->crtc;
		if (!crtc)
			continue;

		printf("%d\t%d\t(%d,%d)\t(%dx%d)\n",
		       crtc->crtc_id,
		       crtc->buffer_id,
		       crtc->x, crtc->y,
		       crtc->width, crtc->height);
		dump_mode(&crtc->mode, 0);

		if (_crtc->props) {
			printf("  props:\n");
			for (j = 0; j < _crtc->props->count_props; j++)
				dump_prop(dev, _crtc->props_info[j],
					  _crtc->props->props[j],
					  _crtc->props->prop_values[j]);
		} else {
			printf("  no properties found\n");
		}
	}
	printf("\n");
}

void dump_framebuffers(struct device *dev)
{
	drmModeFB *fb;
	int i;

	printf("Frame buffers:\n");
	printf("id\tsize\tpitch\n");
	for (i = 0; i < dev->resources->count_fbs; i++) {
		fb = dev->resources->fbs[i].fb;
		if (!fb)
			continue;

		printf("%u\t(%ux%u)\t%u\n",
		       fb->fb_id,
		       fb->width, fb->height,
		       fb->pitch);
	}
	printf("\n");
}

void dump_planes(struct device *dev)
{
	unsigned int i, j;

	printf("Planes:\n");
	printf("id\tcrtc\tfb\tCRTC x,y\tx,y\tgamma size\tpossible crtcs\n");

	for (i = 0; i < dev->resources->count_planes; i++) {
		struct plane *plane = &dev->resources->planes[i];
		drmModePlane *ovr = plane->plane;
		if (!ovr)
			continue;

		printf("%d\t%d\t%d\t%d,%d\t\t%d,%d\t%-8d\t0x%08x\n",
		       ovr->plane_id, ovr->crtc_id, ovr->fb_id,
		       ovr->crtc_x, ovr->crtc_y, ovr->x, ovr->y,
		       ovr->gamma_size, ovr->possible_crtcs);

		if (!ovr->count_formats)
			continue;

		printf("  formats:");
		for (j = 0; j < ovr->count_formats; j++)
			dump_fourcc(ovr->formats[j]);
		printf("\n");

		if (plane->props) {
			printf("  props:\n");
			for (j = 0; j < plane->props->count_props; j++)
				dump_prop(dev, plane->props_info[j],
					  plane->props->props[j],
					  plane->props->prop_values[j]);
		} else {
			printf("  no properties found\n");
		}
	}
	printf("\n");

	return;
}

void vblank_handler(int fd, unsigned int frame, unsigned int sec,
			   unsigned int usec, void *data)
{
	drmVBlank vbl;
	struct timeval end;
	struct vbl_info *info = data;
	double t;

	vbl.request.type = DRM_VBLANK_RELATIVE | DRM_VBLANK_EVENT | DRM_VBLANK_SECONDARY;
	vbl.request.sequence = 1;
	vbl.request.signal = (unsigned long)data;

	drmWaitVBlank(fd, &vbl);

	info->vbl_count++;

	if (info->vbl_count == 60) {
		gettimeofday(&end, NULL);
		t = end.tv_sec + end.tv_usec * 1e-6 -
			(info->start.tv_sec + info->start.tv_usec * 1e-6);
		disp_gtest_err("freq: %.02fHz\n", info->vbl_count / t);
		info->vbl_count = 0;
		info->start = end;
	}
}

int32_t bo_fb_create(int fd, unsigned int fourcc, const uint32_t w, const uint32_t h,
		enum util_fill_pattern pat, struct bo **out_bo, unsigned int *out_fb_id)
{
	uint32_t handles[4] = {0}, pitches[4] = {0}, offsets[4] = {0};
	struct bo *bo;
	unsigned int fb_id;
	if (pat == UTIL_PATTERN_IMAGE) {
		bo = bo_create_with_image(fd, fourcc, w, h, handles, pitches, offsets);
	} else {
		bo = bo_create(fd, fourcc, w, h, handles, pitches, offsets, pat);
	}

	if (bo == NULL)
		return -1;

	if (drmModeAddFB2(fd, w, h, fourcc, handles, pitches, offsets, &fb_id, 0)) {
		disp_gtest_err("failed to add fb (%ux%u): %s\n", w, h, strerror(errno));
		bo_destroy(bo);
		return -1;
	}

	*out_bo = bo;
	*out_fb_id = fb_id;
	return 0;
}

void bo_fb_destroy(int fd, struct plane_arg *p, unsigned int count)
{
	unsigned int i;

	for (i = 0; i < count; i++) {
		if (p[i].fb_id) {
			drmModeRmFB(fd, p[i].fb_id);
			p[i].fb_id = 0;
		}
		if (p[i].old_fb_id) {
			drmModeRmFB(fd, p[i].old_fb_id);
			p[i].old_fb_id = 0;
		}
		if (p[i].bo) {
			bo_destroy(p[i].bo);
			p[i].bo = NULL;
		}
		if (p[i].old_bo) {
			bo_destroy(p[i].old_bo);
			p[i].old_bo = NULL;
		}
	}
}

static drmModeConnector *get_connector_by_name(struct device *dev, char *name)
{
	struct connector *connector;
	int i, index;

	index = strtoul(name, &name, 10);

	for (i = 0; i < dev->resources->count_connectors; i++) {
		if (i == index) {
			connector = &dev->resources->connectors[i];
			return connector->connector;
		}
	}

	return NULL;
}

static int pipe_resolve_connectors(struct device *dev, struct pipe_arg *pipe)
{
	drmModeConnector *connector;
	unsigned int i;

	for (i = 0; i < pipe->num_cons; i++) {
		connector = get_connector_by_name(dev, pipe->cons[i]);
		if (!connector) {
			disp_gtest_err("%d no connector named '%s'\n", dev->resources->count_connectors,
				pipe->cons[i]);
			return -ENODEV;
		}
		disp_gtest_dbg("find connector %d", connector->connector_id);
		pipe->con_ids[i] = connector->connector_id;
	}

	return 0;
}

static drmModeConnector *get_connector_by_id(struct device *dev, uint32_t id)
{
	drmModeConnector *connector;
	int i;

	for (i = 0; i < dev->resources->count_connectors; i++) {
		connector = dev->resources->connectors[i].connector;
		if (connector && connector->connector_id == id)
			return connector;
	}

	return NULL;
}

static drmModeModeInfo *
connector_find_mode(struct device *dev, uint32_t con_id, const char *mode_str,
	const float vrefresh)
{
	drmModeConnector *connector;
	drmModeModeInfo *mode;
	int i;

	connector = get_connector_by_id(dev, con_id);
	if (!connector || !connector->count_modes){
		disp_gtest_err("failed to get connector %d", con_id);
		return NULL;
	}

	/* Pick by Index */
	if (mode_str[0] == '#') {
		int index = atoi(mode_str + 1);

		if (index >= connector->count_modes || index < 0)
			return NULL;
		return &connector->modes[index];
	}

	/* Pick by Name */
	for (i = 0; i < connector->count_modes; i++) {
		mode = &connector->modes[i];
		if (!strcmp(mode->name, mode_str)) {
			/* If the vertical refresh frequency is not specified
			 * then return the first mode that match with the name.
			 * Else, return the mode that match the name and
			 * the specified vertical refresh frequency.
			 */
			if (vrefresh == 0)
				return mode;
			else if (fabs(mode_vrefresh(mode) - vrefresh) < 0.005)
				return mode;
		}
	}

	return NULL;
}

static uint32_t get_crtc_mask(struct device *dev, struct crtc *crtc)
{
	unsigned int i;

	for (i = 0; i < (unsigned int)dev->resources->count_crtcs; i++) {
		if (crtc->crtc->crtc_id == dev->resources->crtcs[i].crtc->crtc_id)
			return 1 << i;
	}
    /* Unreachable: crtc->crtc is one of resources->crtcs[] */
    /* Don't return zero or static analysers will complain */
	abort();
	return 0;
}

static struct crtc *get_crtc_by_id(struct device *dev, uint32_t id)
{
	int i;

	for (i = 0; i < dev->resources->count_crtcs; ++i) {
		drmModeCrtc *crtc = dev->resources->crtcs[i].crtc;
		if (crtc && crtc->crtc_id == id)
			return &dev->resources->crtcs[i];
	}

	return NULL;
}

static struct crtc *get_crtc_by_index(struct device *dev, uint32_t index)
{
	int i;

	for (i = 0; i < dev->resources->count_crtcs; ++i) {
		if (i == index) {
			return &dev->resources->crtcs[i];
		}
	}

	return NULL;
}

static drmModeEncoder *get_encoder_by_id(struct device *dev, uint32_t id)
{
	drmModeEncoder *encoder;
	int i;

	for (i = 0; i < dev->resources->count_encoders; i++) {
		encoder = dev->resources->encoders[i].encoder;
		if (encoder && encoder->encoder_id == id)
			return encoder;
	}

	return NULL;
}

uint32_t get_plane_id_by_index(struct device *dev, uint32_t index)
{
	return dev->resources->planes[index].plane->plane_id;
}

uint32_t get_crtc_id_by_index(struct device *dev, uint32_t index)
{
	return dev->resources->crtcs[index].crtc->crtc_id;
}

static struct crtc *pipe_find_crtc(struct device *dev, struct pipe_arg *pipe)
{
	uint32_t possible_crtcs = ~0;
	uint32_t active_crtcs = 0;
	unsigned int crtc_idx;
	unsigned int i;
	int j;

	for (i = 0; i < pipe->num_cons; ++i) {
		uint32_t crtcs_for_connector = 0;
		drmModeConnector *connector;
		drmModeEncoder *encoder;
		struct crtc *crtc;

		connector = get_connector_by_id(dev, pipe->con_ids[i]);
		if (!connector)
			return NULL;

		for (j = 0; j < connector->count_encoders; ++j) {
			encoder = get_encoder_by_id(dev, connector->encoders[j]);
			if (!encoder)
				continue;

			crtcs_for_connector |= encoder->possible_crtcs;
			crtc = get_crtc_by_id(dev, encoder->crtc_id);
			if (!crtc)
				continue;
			active_crtcs |= get_crtc_mask(dev, crtc);
		}

		possible_crtcs &= crtcs_for_connector;
	}

	if (!possible_crtcs)
		return NULL;

	/* Return the first possible and active CRTC if one exists, or the first
	 * possible CRTC otherwise.
	 */
	if (possible_crtcs & active_crtcs)
		crtc_idx = ffs(possible_crtcs & active_crtcs);
	else
		crtc_idx = ffs(possible_crtcs);

	return &dev->resources->crtcs[crtc_idx - 1];
}

static int pipe_find_crtc_and_mode(struct device *dev, struct pipe_arg *pipe)
{
	drmModeModeInfo *mode = NULL;
	int i;

	pipe->mode = NULL;

	for (i = 0; i < (int)pipe->num_cons; i++) {
		mode = connector_find_mode(dev, pipe->con_ids[i],
					   pipe->mode_str, pipe->vrefresh);
		if (mode == NULL) {
			if (pipe->vrefresh)
				disp_gtest_err("failed to find mode "
				"\"%s-%.2fHz\" for connector %d\n",
				pipe->mode_str, pipe->vrefresh, pipe->con_ids[i]);
			else
				disp_gtest_err("failed to find mode \"%s\" for connector %d\n",
				pipe->mode_str, pipe->con_ids[i]);
			return -EINVAL;
		}
	}

	/* If the CRTC ID was specified, get the corresponding CRTC. Otherwise
	 * locate a CRTC that can be attached to all the connectors.
	 */
	if (pipe->crtc_id != (uint32_t)-1) {
		pipe->crtc = get_crtc_by_index(dev, pipe->crtc_id);
	} else {
		pipe->crtc = pipe_find_crtc(dev, pipe);
		pipe->crtc_id = pipe->crtc->crtc->crtc_id;
	}

	if (!pipe->crtc) {
		disp_gtest_err("failed to find CRTC for pipe\n");
		return -EINVAL;
	}

	pipe->crtc_id = pipe->crtc->crtc->crtc_id;
	pipe->mode = mode;
	pipe->crtc->mode = mode;

	return 0;
}

static bool set_property(struct device *dev, struct property_arg *p)
{
	drmModeObjectProperties *props = NULL;
	drmModePropertyRes **props_info = NULL;
	const char *obj_type;
	int ret;
	int i;

	p->obj_type = 0;
	p->prop_id = 0;

#define find_object(_res, type, Type)					\
	do {									\
		for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
			struct type *obj = &(_res)->type##s[i];			\
			if (obj->type->type##_id != p->obj_id)			\
				continue;					\
			p->obj_type = DRM_MODE_OBJECT_##Type;			\
			obj_type = #Type;					\
			props = obj->props;					\
			props_info = obj->props_info;				\
		}								\
	} while(0)								\

	find_object(dev->resources, crtc, CRTC);
	if (p->obj_type == 0)
		find_object(dev->resources, connector, CONNECTOR);
	if (p->obj_type == 0)
		find_object(dev->resources, plane, PLANE);
	if (p->obj_type == 0) {
		disp_gtest_err("Object %i not found, can't set property",
			p->obj_id);
		return false;
	}

	if (!props) {
		disp_gtest_err("%s %i has no properties",
			obj_type, p->obj_id);
		return false;
	}

	for (i = 0; i < (int)props->count_props; ++i) {
		if (!props_info[i])
			continue;

		if (strcmp(props_info[i]->name, p->name) == 0)
			break;
	}

	if (i == (int)props->count_props) {
		if (!p->optional)
			disp_gtest_err("%s %i has no %s property",
				obj_type, p->obj_id, p->name);
		return false;
	}

	p->prop_id = props->props[i];

	if (!dev->use_atomic)
		ret = drmModeObjectSetProperty(dev->fd, p->obj_id, p->obj_type,
									   p->prop_id, p->value);
	else
		ret = drmModeAtomicAddProperty(dev->req, p->obj_id, p->prop_id, p->value);

	if (ret < 0)
		disp_gtest_err("failed to set %s %i property %s to %" PRIu64 ": %s\n",
			obj_type, p->obj_id, p->name, p->value, strerror(errno));

	return true;
}

static void add_property(struct device *dev, uint32_t obj_id,
			       const char *name, uint64_t value)
{
	struct property_arg p;

	p.obj_id = obj_id;
	strcpy(p.name, name);
	p.value = value;

	set_property(dev, &p);
}

int atomic_set_plane(struct device *dev, struct plane_arg *p,
							int pattern, bool update)
{
	struct graphic_bo *plane_bo;
	int crtc_x, crtc_y, crtc_w, crtc_h;
	struct crtc *crtc = NULL;
	unsigned int old_fb_id;

	/* Find an unused plane which can be connected to our CRTC. Find the
	 * CRTC index first, then iterate over available planes.
	 */
	crtc = get_crtc_by_index(dev, p->crtc_id);
	if (!crtc) {
		fprintf(stderr, "CRTC %u not found\n", p->crtc_id);
		return -1;
	}

	if (!update)
		fprintf(stderr, "testing %dx%d@%s on plane %u, crtc %u\n",
			p->w, p->h, p->format_str, p->plane_id, p->crtc_id);

	plane_bo = p->old_gbo;
	p->old_gbo = p->gbo;
	p->plane_id = get_plane_id_by_index(dev, p->plane_id);
	p->crtc_id = get_crtc_id_by_index(dev, p->crtc_id);

	// if (!plane_bo) {
	// 	if (bo_fb_create(dev->fd, p->fourcc, p->w, p->h,
        //                  pattern, &plane_bo, &p->fb_id))
	// 		return -1;
	// }

	p->gbo = plane_bo;

	old_fb_id = p->fb_id;
	p->old_fb_id = old_fb_id;

	crtc_w = p->w * p->scale;
	crtc_h = p->h * p->scale;
	if (!p->has_position) {
		/* Default to the middle of the screen */
		crtc_x = (crtc->mode->hdisplay - crtc_w) / 2;
		crtc_y = (crtc->mode->vdisplay - crtc_h) / 2;
	} else {
		crtc_x = p->x;
		crtc_y = p->y;
	}

	add_property(dev, p->plane_id, "FB_ID", p->fb_id);
	add_property(dev, p->plane_id, "CRTC_ID", p->crtc_id);
	add_property(dev, p->plane_id, "SRC_X", 0);
	add_property(dev, p->plane_id, "SRC_Y", 0);
	add_property(dev, p->plane_id, "SRC_W", p->w << 16);
	add_property(dev, p->plane_id, "SRC_H", p->h << 16);
	add_property(dev, p->plane_id, "CRTC_X", crtc_x);
	add_property(dev, p->plane_id, "CRTC_Y", crtc_y);
	add_property(dev, p->plane_id, "CRTC_W", crtc_w);
	add_property(dev, p->plane_id, "CRTC_H", crtc_h);

	return 0;
}

void atomic_set_planes(struct device *dev, struct plane_arg *p,
			      unsigned int count, bool update)
{
	unsigned int i, pattern = primary_fill;

	/* set up planes */
	for (i = 0; i < count; i++) {
		// if (i > 0)
		// 	pattern = secondary_fill;
		// else
		// 	set_gamma(dev, p[i].crtc_id, p[i].fourcc);

		if (atomic_set_plane(dev, &p[i], pattern, update))
			return;
	}
}

void set_mode(struct device *dev, struct pipe_arg *pipes, unsigned int count)
{
	unsigned int i, j;
	int ret, x = 0;
	int preferred = count == 0;

	for (i = 0; i < count; i++) {
		struct pipe_arg *pipe = &pipes[i];

		ret = pipe_resolve_connectors(dev, pipe);
		if (ret < 0)
			return;

		ret = pipe_find_crtc_and_mode(dev, pipe);
		if (ret < 0)
			continue;
	}
	// if (preferred) {
	// 	struct pipe_arg *pipe_args;

	// 	count = pipe_find_preferred(dev, &pipe_args);
	// 	if (!count) {
	// 		disp_gtest_err("can't find any preferred connector/mode.\n");
	// 		return;
	// 	}
	// 	pipes = pipe_args;
	// }

	if (!dev->use_atomic) {
		for (i = 0; i < count; i++) {
			struct pipe_arg *pipe = &pipes[i];

			if (pipe->mode == NULL)
				continue;

			if (!preferred) {
				dev->mode.width += pipe->mode->hdisplay;
				if (dev->mode.height < pipe->mode->vdisplay)
					dev->mode.height = pipe->mode->vdisplay;
			} else {
				/* XXX: Use a clone mode, more like atomic. We could do per
				 * connector bo/fb, so we don't have the stretched image.
				 */
				if (dev->mode.width < pipe->mode->hdisplay)
					dev->mode.width = pipe->mode->hdisplay;
				if (dev->mode.height < pipe->mode->vdisplay)
					dev->mode.height = pipe->mode->vdisplay;
			}
		}

		// if (bo_fb_create(dev->fd, pipes[0].fourcc, dev->mode.width, dev->mode.height,
		// 	             primary_fill, &dev->mode.bo, &dev->mode.fb_id))
		// 	return;
	}

	for (i = 0; i < count; i++) {
		struct pipe_arg *pipe = &pipes[i];
		uint32_t blob_id;

		if (pipe->mode == NULL)
			continue;

		for (j = 0; j < pipe->num_cons; ++j) {
			disp_gtest_info("setting mode %s-%.2fHz on connectors %d,crtc %d",
				pipe->mode->name, mode_vrefresh(pipe->mode),
				pipe->con_ids[j], pipe->crtc_id);

			if (dev->use_atomic)
				add_property(dev, pipe->con_ids[j], "CRTC_ID", pipe->crtc_id);
		}

		if (!dev->use_atomic) {
			ret = drmModeSetCrtc(dev->fd, pipe->crtc_id, dev->mode.fb_id,
								 x, 0, pipe->con_ids, pipe->num_cons,
								 pipe->mode);

			/* XXX: Actually check if this is needed */
			drmModeDirtyFB(dev->fd, dev->mode.fb_id, NULL, 0);

			if (!preferred)
				x += pipe->mode->hdisplay;

			if (ret) {
				disp_gtest_err("failed to set mode: %s\n", strerror(errno));
				return;
			}

			// set_gamma(dev, pipe->crtc_id, pipe->fourcc);
		} else {
			drmModeCreatePropertyBlob(dev->fd, pipe->mode, sizeof(*pipe->mode), &blob_id);
			add_property(dev, pipe->crtc_id, "MODE_ID", blob_id);
			add_property(dev, pipe->crtc_id, "ACTIVE", 1);

			/* By default atomic modeset does not set a primary plane, shrug */
			// if (preferred) {
			// 	struct plane *plane = get_primary_plane_by_crtc(dev, pipe->crtc);
			// 	struct plane_arg plane_args = {
			// 		.plane_id = plane->plane->plane_id,
			// 		.crtc_id = pipe->crtc_id,
			// 		.w = pipe->mode->hdisplay,
			// 		.h = pipe->mode->vdisplay,
			// 		.scale = 1.0,
			// 		.format_str = "XR24",
			// 		.fourcc = util_format_fourcc(pipe->format_str),
			// 	};

			// 	atomic_set_planes(dev, &plane_args, 1, false);
			// }
		}
	}
}

void atomic_clear_planes(struct device *dev, struct plane_arg *p, unsigned int count)
{
	unsigned int i;

	for (i = 0; i < count; i++) {
		add_property(dev, p[i].plane_id, "FB_ID", 0);
		add_property(dev, p[i].plane_id, "CRTC_ID", 0);
		add_property(dev, p[i].plane_id, "SRC_X", 0);
		add_property(dev, p[i].plane_id, "SRC_Y", 0);
		add_property(dev, p[i].plane_id, "SRC_W", 0);
		add_property(dev, p[i].plane_id, "SRC_H", 0);
		add_property(dev, p[i].plane_id, "CRTC_X", 0);
		add_property(dev, p[i].plane_id, "CRTC_Y", 0);
		add_property(dev, p[i].plane_id, "CRTC_W", 0);
		add_property(dev, p[i].plane_id, "CRTC_H", 0);
	}
}

void atomic_clear_FB(struct device *dev, struct plane_arg *p, unsigned int count)
{
	unsigned int i;

	for (i = 0; i < count; i++) {
		if (p[i].fb_id) {
			drmModeRmFB(dev->fd, p[i].fb_id);
			p[i].fb_id = 0;
		}
		if (p[i].old_fb_id) {
			drmModeRmFB(dev->fd, p[i].old_fb_id);
			p[i].old_fb_id = 0;
		}
		if (p[i].bo) {
			bo_destroy(p[i].bo);
			p[i].bo = NULL;
		}
		if (p[i].old_bo) {
			bo_destroy(p[i].old_bo);
			p[i].old_bo = NULL;
		}

	}
}

void clear_planes(struct device *dev, struct plane_arg *p, unsigned int count)
{
	unsigned int i;

	for (i = 0; i < count; i++) {
		if (p[i].fb_id)
			drmModeRmFB(dev->fd, p[i].fb_id);
		if (p[i].bo)
			bo_destroy(p[i].bo);
	}
}

void atomic_clear_mode(struct device *dev, struct pipe_arg *pipes, unsigned int count)
{
	unsigned int i;
	unsigned int j;

	for (i = 0; i < count; i++) {
		struct pipe_arg *pipe = &pipes[i];

		if (pipe->mode == NULL)
			continue;

		for (j = 0; j < pipe->num_cons; ++j)
			add_property(dev, pipe->con_ids[j], "CRTC_ID",0);

		add_property(dev, pipe->crtc_id, "MODE_ID", 0);
		add_property(dev, pipe->crtc_id, "ACTIVE", 0);
	}
}