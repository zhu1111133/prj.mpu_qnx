#ifndef INCLUDED_NVDVMS_CLIENT_H
#define INCLUDED_NVDVMS_CLIENT_H

#include "nvdvms_types.h"

NvDvmsStatus nvdvms_set_vm_state(NvDvmsState state);
NvDvmsStatus nvdvms_get_vm_state(NvDvmsState *state);

#endif //INCLUDED_NVDVMS_CLIENT_H
