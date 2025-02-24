#ifndef __BPU_OS_HBRT4_H__
#define __BPU_OS_HBRT4_H__

#include <iostream>
#include <vector>
#include <pthread.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <cassert>
#include <map>
#include <stdint.h>
#include <stdlib.h>

#include <hb_bpu.h>
#include <hb_bpu_mem.h>
#include "hbrt4-c/hbrt4-c.h"
#include "hbrt4/hbrt4.hpp"
#include "hb_mem_mgr.h"
#include "hbmem.h"

#include "bpu_os_src.h"
#include "bpu_os_libbpu.h"
#include "common_log.h"

Hbrt4Logger createLogger();

Hbrt4Instance createInstance(Hbrt4Logger logger);

Hbrt4Hbm loadHbm(const char *filename, Hbrt4Instance instance);

size_t getGraphNum(Hbrt4Hbm hbm);

Hbrt4Graph getGraph(Hbrt4Hbm hbm, const char *graphName, size_t Graph_Idx);

void allocateBuffers(std::map<Hbrt4Memspace, Hbrt4Buffer,
			      hbrt4::CmpObjectByPtr<Hbrt4Memspace> > &buffers,
		     std::vector<hb_bpu_map_t> &buffers_map,
		     bpu_test_ctx_t	       *bpu_ctx);

Hbrt4VariableInputSemantic
prepareInputData(char *input_data_0, char *input_data_1,
		 std::vector<std::vector<size_t> >		 &user_strides,
		 std::map<Hbrt4Memspace, Hbrt4Buffer,
			  hbrt4::CmpObjectByPtr<Hbrt4Memspace> > &buffers,
		 std::map<Hbrt4Variable, Hbrt4Value,
			  hbrt4::CmpObjectByPtr<Hbrt4Variable> > &values,
		 std::vector<std::vector<hb_bpu_map_t> >	 &values_map,
		 bpu_test_ctx_t					 *bpu_ctx,
		 std::vector<std::vector<size_t> >		 &user_dims);

void runGraph(std::map<Hbrt4Memspace, Hbrt4Buffer,
		       hbrt4::CmpObjectByPtr<Hbrt4Memspace> >
		      buffers,
	      std::map<Hbrt4Variable, Hbrt4Value,
		       hbrt4::CmpObjectByPtr<Hbrt4Variable> >
			      values,
	      bpu_test_ctx_t *bpu_ctx);

void saveOutput(Hbrt4Graph graph,
		std::map<Hbrt4Memspace, Hbrt4Buffer,
			 hbrt4::CmpObjectByPtr<Hbrt4Memspace> >
			buffers,
		char *output_path, uint32_t compar_md5,
		uint32_t &compar_md5_count);

void freeBuffers(std::map<Hbrt4Memspace, Hbrt4Buffer,
			  hbrt4::CmpObjectByPtr<Hbrt4Memspace> > &buffers,
		 uint32_t free_type, std::vector<hb_bpu_map_t> &buffers_map,
		 bpu_test_ctx_t *bpu_ctx);

void freeValues(std::map<Hbrt4Variable, Hbrt4Value,
			 hbrt4::CmpObjectByPtr<Hbrt4Variable> > &values,
		uint32_t					 free_type,
		std::vector<std::vector<hb_bpu_map_t> >		&values_map,
		bpu_test_ctx_t *bpu_ctx);

#endif