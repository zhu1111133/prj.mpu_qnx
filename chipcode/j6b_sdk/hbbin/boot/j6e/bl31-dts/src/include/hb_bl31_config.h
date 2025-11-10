#ifndef HB_BL31_CONF_H
#define HB_BL31_CONF_H

#include <stdio.h>
#include <stdlib.h>
#include <libfdt.h>
#include <stdint.h>
#include <dt-bindings/hb_bl31_conf.h>

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

#define CONF_NUM_MAX 64U

typedef struct bl31_config {
    char name[64];
    int (*func)(void *fdt);
} bl31_config_t;


#define TPD_PROPERTY_ONE(_size) (((_size) & 0xFFFFFUL) << 12UL | ((1UL) & 0xFFFUL))
#define TPD_PROPERTY_MULTI(_size, _num) (((_size) & 0xFFFFFUL) << 12UL | ((_num) & 0xFFFUL))
#define TPD_READ_64(data) ((((uint64_t) data[1]) << 32UL) | ((uint64_t) data[0]))
#define TPD_WRITE_64(_var, _val) \
    do { \
        _var[0] = (uint32_t)((_val) & 0xFFFFFFFFU); \
        _var[1] = (uint32_t)((_val) >> 32U); \
    } while (0)

#define CONF_TP_INFO(_type, _property) \
    { \
        .type = (_type), \
        .property = (_property), \
    }

#define CONF_TPD_INFO(_type, _property, _data) \
    { \
        .tp = CONF_TP_INFO(_type, _property), \
        .data[0] = (_data & 0xFFFFFFFFU), \
        .data[1] = (((uint64_t) _data) >> 32U), \
    }

#define CONF_TPD_INFO_INIT(_type, _property) \
    { \
        .tp = CONF_TP_INFO(_type, _property), \
        .data[0] = (0U), \
        .data[1] = (0U), \
    }

#define CONF_TPD_INFO_INIT_PROC_SINGLE(_type) \
    { \
        .tp = CONF_TP_INFO(_type, TPD_PROPERTY_ONE(sizeof(tpd_t))), \
        .data[0] = (0U), \
        .data[1] = (0U), \
    }

#define SET_TPD_MEMBER(_var, _member, _data) \
    do { \
        (_var)->_member.data[0] = (_data); \
        (_var)->_member.data[1] = 0U; \
    } while (0)

#define SET_TPD_MEMBER_64(_var, _member, _data) \
    do { \
        (_var)->_member.data[0] = (_data & 0xFFFFFFFFU); \
        (_var)->_member.data[1] = (((uint64_t) _data) >> 32U); \
    } while (0)

#define SET_TPD_TYPE(_var, _type) \
    do { \
        (_var)->tp.type = (_type); \
    } while (0)

#define INIT_TPD_MEMBER(_var, _member, _member_type) \
    do { \
        (_var)->_member.tp.type = (_member_type); \
        (_var)->_member.tp.property = TPD_PROPERTY_ONE(sizeof(tpd_t)); \
        (_var)->_member.data[0] = 0U; \
        (_var)->_member.data[1] = 0U; \
    } while (0)

#define TPD_POPULATE(_var, _type, _data) \
    do { \
        (_var).tp.type = (_type); \
        (_var).tp.property = TPD_PROPERTY_ONE(sizeof(tpd_t)); \
        (_var).data[0] = (_data); \
        (_var).data[1] = 0U; \
    } while (0)

#define TPD_POPULATE_64(_var, _type, _data) \
    do { \
        (_var).tp.type = (_type); \
        (_var).tp.property = TPD_PROPERTY_ONE(sizeof(tpd_t)); \
        (_var).data[0] = ((_data) & 0xFFFFFFFFU); \
        (_var).data[1] = ((_data) >> 32U); \
    } while (0)

#define SET_TP_HEADER(_header, _type, _property) \
    do { \
        (_header).type = (_type); \
        (_header).property = (_property); \
    } while (0)

int hb_bl31_tp_write(FILE *file, tp_t *data);
int hb_bl31_tpd_write(FILE *file, tpd_t *data);
int hb_bl31_fconf_root_get(void *fdt);
int hb_bl31_config_populate(void *fdt, const char* name, void *value, size_t size);

extern bl31_config_t *bl31_conf_vector[CONF_NUM_MAX];

#endif /* HB_BL31_CONF_H */
