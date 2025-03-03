/**
 * Copyright 2024 <Copyright hobot>
 * @brief Invoking libbpu interface to implement model inference
 * @date 1/1/2024
 * @author yuan.liu
 */

#include <iostream>
#include <vector>
#include <pthread.h>
#include <unistd.h>
#ifdef __linux__
#include <sys/syscall.h>
#endif
#include <cassert>
#include <map>
#include <stdint.h>
#include <stdlib.h>
#include <fstream>
#include <cstring>
#include <time.h>

#include <hb_bpu.h>
#include <hb_bpu_mem.h>
#include "hbdk_type.h"
#include "hbrt4-c/hbrt4-c.h"
#include "hbrt4/hbrt4.hpp"
#include "hbtl/Dispatch/Dispatcher.h"
#include "hbtl_c_api.h"
#include "common_utils.h"

#include "bpu_os_hbrt4.h"
#include "bpu_os_libbpu.h"
#include "bpu_os_src.h"
// md5
#include "md5.h"
#define vio_test_pr_fmt(fmt) "[SCENARIO BPU HBRT]:[%s][%d]" fmt, __func__, __LINE__

inline hbrt_element_type_t convertHbrtTypeTagToElementType(Hbrt4TypeTag typeTag)
{
	switch (typeTag) {
	case HBRT4_TYPE_TAG_SI8:
		return ELEMENT_TYPE_INT8;
	case HBRT4_TYPE_TAG_SI16:
		return ELEMENT_TYPE_INT16;
	case HBRT4_TYPE_TAG_SI32:
		return ELEMENT_TYPE_INT32;
	case HBRT4_TYPE_TAG_SI64:
		return ELEMENT_TYPE_INT64;
	case HBRT4_TYPE_TAG_UI8:
		return ELEMENT_TYPE_UINT8;
	case HBRT4_TYPE_TAG_UI16:
		return ELEMENT_TYPE_UINT16;
	case HBRT4_TYPE_TAG_UI32:
		return ELEMENT_TYPE_UINT32;
	case HBRT4_TYPE_TAG_UI64:
		return ELEMENT_TYPE_UINT64;
	case HBRT4_TYPE_TAG_F32:
		return ELEMENT_TYPE_FLOAT32;
	case HBRT4_TYPE_TAG_F64:
		return ELEMENT_TYPE_FLOAT64;
	default:
		return ELEMENT_TYPE_UNKNOWN;
	}
}

inline hbrt_cpu_args_type_t convertHbrtTypeTagToCpuArgsType(Hbrt4TypeTag typeTag, Hbrt4TypeTag elementTypeTag)
{
	switch (typeTag) {
	case HBRT4_TYPE_TAG_BOOL:
		return BOOL;
	case HBRT4_TYPE_TAG_SI64:
		return INT64;
	case HBRT4_TYPE_TAG_F32:
		return FLOAT;
	case HBRT4_TYPE_TAG_F64:
		return DOUBLE;
	case HBRT4_TYPE_TAG_STRING:
		return STRING;
	case HBRT4_TYPE_TAG_TENSOR:
		return TENSOR;
	case HBRT4_TYPE_TAG_ARRAY: {
		switch (elementTypeTag) {
		case HBRT4_TYPE_TAG_SI64:
			return I64_ARRAY;
		case HBRT4_TYPE_TAG_F32:
			return F32_ARRAY;
		case HBRT4_TYPE_TAG_F64:
			return F64_ARRAY;
		default:
			return F32_ARRAY;
		}
	}
	default:
		return FLOAT;
	}
}

ssize_t hbrtLogToStderr(Hbrt4ArrayRef message, const char *moduleName, Hbrt4LogLevel level, uint64_t messageId,
			Hbrt4LoggerData logData, void *userData)
{
	// cast others to void to avoid unused variable warnings
	(void)moduleName;
	(void)level;
	(void)messageId;
	(void)logData;
	(void)userData;
	auto ret = ::write(STDERR_FILENO, message.data, message.len);
	if (ret != static_cast<ssize_t>(message.len)) {
		return ret;
	}
	::write(STDERR_FILENO, "\n", 1);
	return ret;
}

Hbrt4Logger createLogger()
{
	Hbrt4LoggerInitializer initializer = {};
	initializer.handler = hbrtLogToStderr;
	initializer.handlerUserdata = nullptr;
	initializer.level = HBRT4_LOG_LEVEL_INFO;
	Hbrt4Logger logger;
	hbrt4LoggerCreate(initializer, &logger);
	return logger;
}

Hbrt4Instance createInstance(Hbrt4Logger logger)
{
	Hbrt4InstanceBuilder builder;
	hbrt4InstanceBuilderCreate(HBRT4_BPU_MARCH_BPU30G, &builder);
	hbrt4InstanceBuilderRegisterLogger(builder, logger);
	Hbrt4Instance instance;
	hbrt4InstanceBuilderInto(&builder, &instance);
	return instance;
}

Hbrt4Hbm loadHbm(const char *filename, Hbrt4Instance instance)
{
	Hbrt4Hbm hbm;
	CHECK_STATUS(hbrt4HbmCreateByFilename(instance, filename, Hbrt4HbmCreateFlag{}, &hbm));
	return hbm;
}

Hbrt4Graph getGraph(Hbrt4Hbm hbm, const char *graphName)
{
	Hbrt4Graph graph;
	Hbrt4Status ret = HBRT4_STATUS_OK;
	Hbrt4CStringArrayRef names;

	CHECK_STATUS(hbrt4HbmGetGraphNames(hbm, &names));
	for (size_t i = 0; i < names.len; i++) {
		vio_gtest_info("model name:%s\n", names.data[i]);
	}

	if (graphName != nullptr) {
		hbrt4HbmGetGraphByName(hbm, graphName, &graph);
	} else {
		hbrt4HbmGetGraphByName(hbm, names.data[0], &graph);
	}

	return graph;
}

void get_variable_shape(Hbrt4Variable var, Hbrt4PtrdiffTArrayRef &dims, Hbrt4PtrdiffTArrayRef &strides)
{
	Hbrt4Type var_type;

	hbrt4VariableGetType(var, &var_type);
	hbrt4TypeGetTensorDims(var_type, &dims);
	hbrt4TypeGetTensorStrides(var_type, &strides);

	return;
}

void tensor_data_padding(char *src, char *dst, Hbrt4PtrdiffTArrayRef dims, Hbrt4PtrdiffTArrayRef strides)
{
	size_t inner_type_size = strides.data[strides.len - 1];
	size_t dims_len = dims.len;
	size_t strides_len = strides.len;
	assert((dims_len == strides_len) && "The dims_length must be equal to strides_length.");
	size_t dst_len = dims.data[0] * strides.data[0];
	size_t src_element = 1;
	for (size_t i = 0; i < dims_len; ++i) {
		src_element *= dims.data[i];
	}

	std::memset(dst, 0, dst_len);

	auto getOutputIdx = [=](size_t input_idx) -> size_t {
		size_t res = 0;
		size_t idx = input_idx;
		for (size_t i = 0; i < dims_len; ++i) {
			size_t i_dims = dims.data[dims_len - i - 1];
			size_t i_coord = idx % i_dims;
			idx /= i_dims;
			size_t i_stride = strides.data[dims_len - i - 1];
			res += i_coord * i_stride;
		}
		return res;
	};

	for (size_t input_idx = 0; input_idx < src_element; ++input_idx) {
		size_t input_offset = input_idx * inner_type_size;
		size_t output_offset = getOutputIdx(input_idx);
		std::memcpy(dst + output_offset, src + input_offset, inner_type_size);
	}

	vio_gtest_info("tensor_data_padding,end, dims_len =%d, strides.len=%d\n", dims_len, strides.len);

	return;
}

void prepare_tensor_data(Hbrt4Variable var, char *input_ddr_data,
			 std::map<Hbrt4Memspace, Hbrt4Buffer, hbrt4::CmpObjectByPtr<Hbrt4Memspace> > &buffers)
{
	Hbrt4Type var_type;
	Hbrt4TypeTag type_tag;
	hbrt4VariableGetType(var, &var_type);
	hbrt4TypeGetTag(var_type, &type_tag);
	assert((type_tag == HBRT4_TYPE_TAG_TENSOR) && "Ddr example only handles tensor");

	// variable => memspace => [buffers] => buffer=> address
	// variable => memspace => offset
	Hbrt4Memspace memspace;
	size_t offsetInMemspace = 0;
	void *address = nullptr;
	hbrt4VariableGetMemspace(var, &memspace);
	Hbrt4Buffer buffer = buffers.at(memspace);
	hbrt4VariableGetOffsetInMemspace(var, &offsetInMemspace);
	hbrt4BufferGetAddress(buffer, &address);
	void *buffer_addr = address + offsetInMemspace;

	Hbrt4PtrdiffTArrayRef dims;
	Hbrt4PtrdiffTArrayRef strides;
	get_variable_shape(var, dims, strides);
	// padding........
	tensor_data_padding(input_ddr_data, reinterpret_cast<char *>(buffer_addr), dims, strides);

	return;
}

void allocmem_type(void **address, size_t size, hb_bpu_map_t &map, bpu_test_ctx_t *bpu_ctx)
{
	int32_t ret = -1;

	switch (bpu_ctx->alloc_type) {
	case 0: { // hb_bpu
		*address = reinterpret_cast<void *>(hb_bpu_mem_alloc(static_cast<uint32_t>(size), BPU_CACHEABLE));
		assert((*address) && "hb_bpu_mem_alloc fail.");
		break;
	}
	case 1: { // hb_mem com/bpu map
		int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		hb_mem_common_buf_t common_buf;
		ret = hb_mem_alloc_com_buf(static_cast<uint64_t>(size), flags, &common_buf);
		assert((ret == 0) && "hb_mem_alloc_com_buf fail.");
		hb_bpu_map(&map, bpu_ctx->core, reinterpret_cast<uint64_t>(common_buf.virt_addr), size);
		hb_bpu_map_mode_set(map, (uint32_t)0, BPU_WR);

		*address = reinterpret_cast<void *>(common_buf.virt_addr);
		break;
	}
	case 2: { // hb_mem com/bpu register
		int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		hb_mem_common_buf_t common_buf;
		ret = hb_mem_alloc_com_buf(static_cast<uint64_t>(size), flags, &common_buf);
		assert((ret == 0) && "hb_mem_alloc_com_buf fail.");
		bpu_addr_t bpu_addr = hb_bpu_mem_register(reinterpret_cast<void *>(common_buf.phys_addr),
							  static_cast<uint32_t>(size));
		*address = reinterpret_cast<void *>(bpu_addr);
		break;
	}
	case 3: //to do
	default:
		break;
	}

	return;
}

void freemem_type(void *address, uint32_t freemem_type, hb_bpu_map_t &map)
{
	switch (freemem_type) {
	case 0: // hb_bpu
		hb_bpu_mem_free(reinterpret_cast<size_t>(address));
		break;
	case 1: // hb_mem/bpu map
		hb_mem_free_buf_with_vaddr(reinterpret_cast<uint64_t>(address));
		hb_bpu_unmap(map);
		break;
	case 2: // hb_mem/bpu reg
		hb_mem_free_buf_with_vaddr(reinterpret_cast<uint64_t>(address));
		break;
	default:
		break;
	}

	return;
}

void allocateBuffers(std::map<Hbrt4Memspace, Hbrt4Buffer, hbrt4::CmpObjectByPtr<Hbrt4Memspace> > &buffers,
		     std::vector<hb_bpu_map_t> &buffers_map, bpu_test_ctx_t *bpu_ctx)
{
	// buffers
	size_t numMemspaces = 0;
	hbrt4GraphGetNumMemspaces(bpu_ctx->graph, &numMemspaces);
	assert((numMemspaces > 0) && "The number of memspaces should larger than zero.");

	for (size_t i = 0; i < numMemspaces; i++) {
		Hbrt4Memspace memspace;
		hbrt4GraphGetMemspace(bpu_ctx->graph, i, &memspace);

		size_t alignment = 0;
		size_t size = 0;
		Hbrt4Status ret_status = HBRT4_STATUS_UNKNOWN;

		hbrt4MemspaceGetAlignment(memspace, &alignment);
		ret_status = hbrt4MemspaceGetSize(memspace, &size);
		// Check whether the status of ret_status is Hbrt4Status::DyncmicValue

		Hbrt4MemspaceUsage usage;
		hbrt4MemspaceGetUsage(memspace, &usage);
		Hbrt4Buffer buffer;

		// If the memsapce category is not Constant
		if (usage == HBRT4_MEMSPACE_USAGE_CONSTANT) {
			// Get the prepared buffer space directly
			vio_gtest_info("usage == HBRT4_MEMSPACE_USAGE_CONSTANT\n");
			hbrt4MemspaceGetConstantBuffer(memspace, &buffer);
			buffers[memspace] = buffer;
		} else if (ret_status != HBRT4_STATUS_DYNAMIC_VALUE) {
			// If size < 0, the actually size depend on input
			void *address;
			hb_bpu_map_t map;
			allocmem_type(&address, size, map, bpu_ctx);
			if (bpu_ctx->alloc_type != 0) {
				buffers_map.push_back(map);
			}
			vio_gtest_info("ret_status != HBRT4_STATUS_DYNAMIC_VALUE, buffer size =%d\n", size);
			assert((reinterpret_cast<size_t>(address) % alignment) == 0);
			hbrt4BufferCreate(memspace, address, &buffer);
			buffers[memspace] = buffer;
		}
	}

	return;
}

void freeBuffers(std::map<Hbrt4Memspace, Hbrt4Buffer, hbrt4::CmpObjectByPtr<Hbrt4Memspace> > &buffers,
		 uint32_t free_type, std::vector<hb_bpu_map_t> &buffers_map)
{
	int32_t i = 0;
	hb_bpu_map_t map;

	for (auto &b : buffers) {
		auto memspace = b.first;
		Hbrt4MemspaceUsage usage;
		size_t size;
		hbrt4MemspaceGetUsage(memspace, &usage);
		auto ret_status = hbrt4MemspaceGetSize(memspace, &size);
		if (usage != HBRT4_MEMSPACE_USAGE_CONSTANT && ret_status != HBRT4_STATUS_DYNAMIC_VALUE) {
			auto buffer = b.second;
			void *address = nullptr;
			hbrt4BufferGetAddress(buffer, &address);
			if (free_type != 0) {
				map = buffers_map[i];
				i++;
			}
			assert((address != nullptr) && "address is nullptr");
			freemem_type(address, free_type, map);
		}
	}
	return;
}

void freeValues(std::map<Hbrt4Variable, Hbrt4Value, hbrt4::CmpObjectByPtr<Hbrt4Variable> > &values, uint32_t free_type,
		std::vector<std::vector<hb_bpu_map_t> > &values_map)
{
	int32_t i = 0, j = 0;
	hb_bpu_map_t map;

	for (auto &v : values) {
		auto value = v.second;
		size_t num_sub_values = 0;
		hbrt4ValueGetNumSubValues(value, &num_sub_values);
		for (size_t i = 0; i < num_sub_values; ++i) {
			Hbrt4Value sub_value;
			hbrt4ValueGetSubValue(value, i, &sub_value);
			Hbrt4Buffer sub_buffer;
			hbrt4ValueGetBuffer(sub_value, &sub_buffer);
			void *address;
			hbrt4BufferGetAddress(sub_buffer, &address);
			if (free_type != 0) {
				map = values_map[i][j];
			}
			freemem_type(address, free_type, map);
			j++;
		}
		i++;
	}
	return;
}

Hbrt4VariableInputSemantic
prepareInputData(char *input_data_0, char *input_data_1, std::vector<std::vector<size_t> > &user_strides,
		 std::map<Hbrt4Memspace, Hbrt4Buffer, hbrt4::CmpObjectByPtr<Hbrt4Memspace> > &buffers,
		 std::map<Hbrt4Variable, Hbrt4Value, hbrt4::CmpObjectByPtr<Hbrt4Variable> > &values,
		 std::vector<std::vector<hb_bpu_map_t> > &values_map, bpu_test_ctx_t *bpu_ctx)
{
	Hbrt4VariableInputSemantic input_semantic;
	// values
	size_t numInputVariables = 0;
	hbrt4GraphGetNumInputVariables(bpu_ctx->graph, &numInputVariables);

	for (size_t i = 0; i < numInputVariables; i++) {
		// Nested vector, used only by Pyramid/Resizer
		std::vector<hb_bpu_map_t> nested_value_map;
		char *actual_data = input_data_0;
		Hbrt4Variable parent_var;
		hbrt4GraphGetInputVariable(bpu_ctx->graph, i, &parent_var);

		//The class of variable is Normal/Pyramid/Resizer
		hbrt4VariableGetInputSemantic(parent_var, &input_semantic);

		if (input_semantic == HBRT4_VARIABLE_INPUT_SEMANTIC_NORMAL) {
			prepare_tensor_data(parent_var, actual_data, buffers);
		} else if (input_semantic == HBRT4_VARIABLE_INPUT_SEMANTIC_PYRAMID ||
			   input_semantic == HBRT4_VARIABLE_INPUT_SEMANTIC_RESIZER) {
			Hbrt4Type var_type;
			Hbrt4TypeTag type_tag;
			hbrt4VariableGetType(parent_var, &var_type);
			hbrt4TypeGetTag(var_type, &type_tag);
			assert((type_tag == HBRT4_TYPE_TAG_TUPLE) && "The Tag of Pyramid input must be tuple.");

			size_t num_children = 0;
			hbrt4VariableGetTupleNumChildren(parent_var, &num_children);
			if (input_semantic == HBRT4_VARIABLE_INPUT_SEMANTIC_PYRAMID) {
				assert((num_children == 2) && "The input number of Pyramid must be 2.");
			} else {
				assert((num_children == 3) && "The input number of Resizer must be 3.");
			}

			vio_gtest_info("num_children = %d\n", num_children);

			Hbrt4ValueBuilder parent_value_builder;
			hbrt4ValueBuilderCreate(parent_var, &parent_value_builder);
			for (size_t j = 0; j < num_children; j++) {
				Hbrt4Variable child_var;
				hbrt4VariableGetTupleChild(parent_var, j, &child_var);

				Hbrt4PtrdiffTArrayRef dims;
				Hbrt4PtrdiffTArrayRef strides;
				get_variable_shape(child_var, dims, strides);
				size_t strides_len = strides.len;
				assert((strides_len == 4) && "The length of Pyramid strides must equal to 4.");
				user_strides[j][1] = bpu_ctx->input_stride;
				user_strides[j][2] = strides.data[2];
				user_strides[j][3] = strides.data[3];
				user_strides[j][0] = dims.data[1] * user_strides[j][1];

				size_t buffer_size = dims.data[0] * user_strides[j][0];
				assert((buffer_size > 0) && "Allocation size must larger than zero.");

				vio_gtest_info("buffer_size =%d,input_stride=%d,dims.data[1]=%d,dims.data[0]=%d\n",
					       buffer_size, bpu_ctx->input_stride, dims.data[1], dims.data[0]);

				void *address;
				hb_bpu_map_t map;
				allocmem_type(&address, buffer_size, map, bpu_ctx);
				// The memory applied for by hbmem requires map
				if (bpu_ctx->alloc_type != 0) {
					nested_value_map.push_back(map);
				}
				Hbrt4Memspace child_memspace;
				Hbrt4Buffer child_buffer;
				hbrt4VariableGetMemspace(child_var, &child_memspace);
				hbrt4BufferCreateWithSize(child_memspace, address, buffer_size, &child_buffer);

				Hbrt4PtrdiffTArrayRef set_strides = { reinterpret_cast<const ptrdiff_t *>(
									      user_strides[j].data()),
								      user_strides[j].size() };

				Hbrt4ValueBuilder child_value_builder;
				hbrt4ValueBuilderCreate(child_var, &child_value_builder);
				hbrt4ValueBuilderSetBuffer(child_value_builder, child_buffer);
				hbrt4ValueBuilderSetTensorDims(child_value_builder, dims);
				hbrt4ValueBuilderSetTensorStrides(child_value_builder, set_strides);
				Hbrt4Value child_value;
				hbrt4ValueBuilderInto(&child_value_builder, &child_value);

				hbrt4ValueBuilderSetSubValue(parent_value_builder, j, child_value);

				tensor_data_padding(actual_data, reinterpret_cast<char *>(address), dims, set_strides);
				actual_data = input_data_1;
			}

			Hbrt4Value parent_value;
			hbrt4ValueBuilderInto(&parent_value_builder, &parent_value);
			values[parent_var] = parent_value;

			// The memory applied for by hbmem requires map
			// Add a nested vector
			if (bpu_ctx->alloc_type != 0) {
				values_map.push_back(nested_value_map);
			}
		}
	}

	return input_semantic;
}

void run_bpu_node(Hbrt4Node node, std::map<Hbrt4Memspace, Hbrt4Buffer, hbrt4::CmpObjectByPtr<Hbrt4Memspace> > &buffers,
		  std::map<Hbrt4Variable, Hbrt4Value, hbrt4::CmpObjectByPtr<Hbrt4Variable> > &values,
		  bpu_test_ctx_t *bpu_ctx)
{
	size_t num_memspaces = 0;
	hbrt4NodeGetNumMemspaces(node, &num_memspaces);

	Hbrt4CommandBuilder builder;
	hbrt4CommandBuilderCreate(node, &builder);
	for (size_t i = 0; i < num_memspaces; i++) {
		Hbrt4Memspace memspace;
		hbrt4NodeGetMemspace(node, i, &memspace);
		assert(buffers.count(memspace) > 0);
		Hbrt4Buffer buffer = buffers.at(memspace);
		size_t size = 0;
		void *address = 0;
		hbrt4MemspaceGetSize(memspace, &size);
		hbrt4BufferGetAddress(buffer, &address);
		hb_bpu_mem_cache_flush(reinterpret_cast<bpu_addr_t>(address), static_cast<int32_t>(size),
				       BPU_MEM_CLEAN);
		hbrt4CommandBuilderBindBuffer(builder, buffer);

		vio_gtest_info("run_bpu_node memspace buffer size =%d\n", size);
	}

	size_t num_input_variables = 0;
	hbrt4NodeGetNumInputVariables(node, &num_input_variables);
	for (size_t i = 0; i < num_input_variables; i++) {
		Hbrt4Variable input_var;
		hbrt4NodeGetInputVariable(node, i, &input_var);
		auto iter = values.find(input_var);
		if (iter != values.end()) {
			Hbrt4Value value = values.at(input_var);
			hbrt4CommandBuilderBindValue(builder, value);
		}
	}

	Hbrt4Command command;
	hbrt4CommandBuilderInto(&builder, &command);

	// Used to fuse multiple bpu command into one pipeline
	// This example run command one by one
	Hbrt4PipelineBuilder pipe_builder;
	hbrt4PipelineBuilderCreate(bpu_ctx->instance, &pipe_builder);
	hbrt4PipelineBuilderPushCommand(pipe_builder, command);

	Hbrt4Pipeline pipeline;
	hbrt4PipelineBuilderInto(&pipe_builder, &pipeline);

	// HBRT4__TASK_TYPE_SYNC
	Hbrt4__hb_task_type_t task_type = static_cast<Hbrt4__hb_task_type_t>(bpu_ctx->task_type);
	Hbrt4BpuTask task;

	// pipeline generation task
	hbrt4PipelineGetBpuTask(pipeline, task_type, &task);

	// Converts a task into a handle form of the system software library
	hb_bpu_task_t *derive_handle;
	hbrt4BpuTaskGetDriverHandle(task, reinterpret_cast<hbrt4__hb_bpu_task_t **>(&derive_handle));

	vio_gtest_info("bpu_task_process,num_memspaces =%d,num_input_variables=%d\n", num_memspaces,
		       num_input_variables);

	int32_t ret = test_bpu_task_process(*derive_handle, static_cast<hb_task_type_t>(bpu_ctx->task_type), bpu_ctx);

	assert((!ret) && "test_bpu_task_process fail.\n");

	hbrt4PipelineDestroy(&pipeline);
	hbrt4CommandDestroy(&command);

	vio_gtest_info("test_bpu_task_process,end\n");

	return;
}

#if 0
void run_cpu_node(Hbrt4Node					   node,
		  std::map<Hbrt4Memspace, Hbrt4Buffer,
			   hbrt4::CmpObjectByPtr<Hbrt4Memspace> > &buffers)
{
	size_t numOutput;
	hbrt4NodeGetNumOutputVariables(node, &numOutput);
	size_t numParam;
	hbrt4NodeGetNumParameterVariables(node, &numParam);

	std::vector<HbtlVariableWrapper> paramVec(numParam);
	std::vector<HbtlVariableWrapper> tupleVec;

	Hbrt4Variable var;
	Hbrt4Type     type;
	Hbrt4TypeTag  typeTag;
	for (size_t i = 0; i < numParam; ++i) {
		hbrt4NodeGetParameterVariable(node, i, &var);
		hbrt4VariableGetType(var, &type);
		hbrt4TypeGetTag(type, &typeTag);
		if (typeTag == HBRT4_TYPE_TAG_TUPLE) {
			size_t numChild;
			hbrt4VariableGetTupleNumChildren(var, &numChild);
			for (size_t j = 0; j < numChild; j++) {
				Hbrt4Variable childVar;
				hbrt4VariableGetTupleChild(var, j, &childVar);
				Hbrt4Type childType;
				hbrt4VariableGetType(childVar, &childType);
				Hbrt4Type eleType;
				hbrt4TypeGetElementType(childType, &eleType);
				Hbrt4TypeTag childTypeTag;
				hbrt4TypeGetTag(eleType, &childTypeTag);

				auto hbrtDataType =
					convertHbrtTypeTagToElementType(
						childTypeTag);

				HbtlVariableWrapper childVarWrapper = {
					resizerGlobalVec[j].address,
					resizerGlobalVec[j].size,
					resizerGlobalVec[j].strides_data,
					resizerGlobalVec[j].dims_data,
					resizerGlobalVec[j].stride_len,
					hbrtDataType,
					hbrt_cpu_args_type_t::FLOAT
				};
				tupleVec.push_back(childVarWrapper);
				std::cout << "childCpuArgs: "
					  << childVarWrapper.hbrtCpuArgsType
					  << " childDataType: "
					  << childVarWrapper.hbrtDataType
					  << std::endl;
			}
			HbtlVariableWrapper tupleWrapper = {
				reinterpret_cast<char *>(tupleVec.data()),
				tupleVec.size(),
				reinterpret_cast<const int64_t *>(0),
				reinterpret_cast<const int64_t *>(0),
				0,
				ELEMENT_TYPE_UNKNOWN,
				TENSOR_ARRAY
			};
			paramVec[i] = tupleWrapper;
		} else {
			Hbrt4Memspace memspace;
			hbrt4VariableGetMemspace(var, &memspace);
			assert((buffers.count(memspace) > 0) &&
			       "None Memspace in buffers");
			const auto buffer = buffers.at(memspace);
			void	  *baseAddr;
			size_t	   size;
			hbrt4BufferGetAddress(buffer, &baseAddr);
			hbrt4BufferGetSize(buffer, &size);
			size_t variableAddrOffset;
			hbrt4VariableGetOffsetInMemspace(var,
							 &variableAddrOffset);
			auto *variableAddr =
				reinterpret_cast<char *>(baseAddr) +
				variableAddrOffset;

			// elementTypeTag only used for Tensor and Array
			Hbrt4Type elementType;
			hbrt4TypeGetElementType(type, &elementType);
			Hbrt4TypeTag elementTypeTag;
			hbrt4TypeGetTag(elementType, &elementTypeTag);
			auto hbrtDataType =
				convertHbrtTypeTagToElementType(elementTypeTag);

			Hbrt4PtrdiffTArrayRef dims;
			Hbrt4PtrdiffTArrayRef strides;
			hbrt4TypeGetTensorDims(type, &dims);
			hbrt4TypeGetTensorStrides(type, &strides);

			auto hbrtCpuArgsType = convertHbrtTypeTagToCpuArgsType(
				typeTag, elementTypeTag);

			HbtlVariableWrapper normalWrapper = {
				variableAddr,	size,	  strides.data,
				dims.data,	dims.len, hbrtDataType,
				hbrtCpuArgsType
			};
			paramVec[i] = normalWrapper;
		}
	}

	for (size_t i = 0; i < numParam; ++i) {
		std::cout << "CpuArgs: " << paramVec[i].hbrtCpuArgsType
			  << " DataType: " << paramVec[i].hbrtDataType
			  << std::endl;
	}

	HbtlVariableWrapperArray outputWrapperArray = { paramVec.data(),
							numOutput };
	HbtlVariableWrapperArray inputWrapperArray = {
		paramVec.data() + numOutput, numParam - numOutput
	};

	const char *operationName;
	hbrt4NodeGetOperationName(node, &operationName);
	std::string operationString(operationName);

	HbtlArray signature = { operationString.data(),
				operationString.size() };

	std::cout << "Start to run hbtlKernel" << std::endl;
	runHbtlKernel(&outputWrapperArray, &inputWrapperArray, &signature);
	std::cout << "Run hbtlKernel OK" << std::endl;
}
#endif

void runGraph(std::map<Hbrt4Memspace, Hbrt4Buffer, hbrt4::CmpObjectByPtr<Hbrt4Memspace> > buffers,
	      std::map<Hbrt4Variable, Hbrt4Value, hbrt4::CmpObjectByPtr<Hbrt4Variable> > values,
	      bpu_test_ctx_t *bpu_ctx)
{
	size_t num_nodes = 0;
	hbrt4GraphGetNumNodes(bpu_ctx->graph, &num_nodes);

	for (size_t i = 0; i < num_nodes; i++) {
		Hbrt4Node node;
		hbrt4GraphGetNode(bpu_ctx->graph, i, &node);
		Hbrt4DeviceCategory category;
		hbrt4NodeGetDeviceCategory(node, &category);
		if (category == HBRT4_DEVICE_CATEGORY_BPU) {
			run_bpu_node(node, buffers, values, bpu_ctx);
		} else {
			assert(category == HBRT4_DEVICE_CATEGORY_CPU);
			// run_cpu_node(node,buffers);
		}
	}

	return;
}

void saveOutput(Hbrt4Graph graph, std::map<Hbrt4Memspace, Hbrt4Buffer, hbrt4::CmpObjectByPtr<Hbrt4Memspace> > buffers,
		char *output_path, uint32_t compar_md5, uint32_t &compar_md5_count)
{
	size_t numOutputs;
	hbrt4GraphGetNumOutputVariables(graph, &numOutputs);

	vio_gtest_info("numOutputs = %d", numOutputs);

	for (size_t i = 0; i < numOutputs; ++i) {
		Hbrt4Variable variable;
		hbrt4GraphGetOutputVariable(graph, i, &variable);
		Hbrt4Memspace memspace;
		hbrt4VariableGetMemspace(variable, &memspace);
		size_t offset = 0;
		size_t size = 0;
		hbrt4VariableGetOffsetInMemspace(variable, &offset);
		hbrt4MemspaceGetSize(memspace, &size);
		auto buffer = buffers.at(memspace);
		void *address = nullptr;
		hbrt4BufferGetAddress(buffer, &address);
		vio_gtest_info("Outputs address=%p, size=%,offset=%d", address, size, offset);
		assert((address != nullptr) && "address is nullptr.");

		char file_name[100];
		char *dumpaddr;
		snprintf(file_name, sizeof(file_name), "./output.yuv");

		vio_gtest_info("numOutputs filename %s", file_name);

#if 0
		if (compar_md5 && compar_md5_count) {
			char *src_md5 = new char[32];
			char *dst_md5 = new char[32];
			calculate_md5sum_str(
				reinterpret_cast<char *>(address) + offset,
				static_cast<uint32_t>(size), src_md5);
			calculate_md5sum_file(output_filename.c_str(), dst_md5);
			assert((!strcmp(src_md5, dst_md5)) &&
			       "md5 value not equal.");
			delete[] src_md5;
			delete[] dst_md5;
		}
#endif

		dumpaddr = (char *)address;
		dumpToFile(file_name, dumpaddr + offset, size);
	}

	if (compar_md5) {
		compar_md5_count++;
	}

	return;
}
