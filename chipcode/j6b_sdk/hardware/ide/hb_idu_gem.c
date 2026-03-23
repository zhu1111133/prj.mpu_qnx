/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * Manage framebuffer malloc and free
 * @file hb_idu_gem.c
 *
 * @NO{S12E01C02}
 * @ASIL{B}
 *
 */
#include <linux/dma-buf.h>

#include "hb_ide_drv.h"
#include "hb_idu_gem.h"

static const struct drm_gem_object_funcs hb_gem_default_funcs;

static void nonseq_free(struct page **pages, uint32_t nr_page)
{
	uint32_t i;

	if (NULL == pages)
		return;

	for (i = 0; i < nr_page; i++)
		__free_page(pages[i]);
}

static void put_pages(uint32_t nr_page, struct hb_gem_object *hb_obj)
{
	uint32_t i;

	for (i = 0; i < nr_page; i++)
		ClearPageReserved(hb_obj->pages[i]);

	nonseq_free(hb_obj->pages, nr_page);

	return;
}

static int32_t hb_gem_alloc_buf(struct hb_gem_object *hb_obj)
{
	struct drm_device *dev = hb_obj->base.dev;
	uint32_t nr_pages;
	struct sg_table sgt;
	int32_t ret = -ENOMEM;

	if (hb_obj->dma_addr) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		DRM_DEV_DEBUG(dev->dev, "already allocated.\n");
		return 0;
	}

	hb_obj->dma_attrs = DMA_ATTR_WRITE_COMBINE | DMA_ATTR_NO_KERNEL_MAPPING;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	nr_pages = hb_obj->size >> PAGE_SHIFT;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	hb_obj->pages = kvmalloc_array(nr_pages, sizeof(struct page *),
				       GFP_KERNEL | __GFP_ZERO);
	if (NULL == hb_obj->pages) {
		DRM_DEV_ERROR(dev->dev, "failed to allocate pages.\n");
		return -ENOMEM;
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	hb_obj->cookie = dma_alloc_attrs(to_dma_dev(dev), hb_obj->size,
					 &hb_obj->dma_addr, GFP_KERNEL,
					 hb_obj->dma_attrs);
	if (NULL == hb_obj->cookie) {
		DRM_DEV_ERROR(dev->dev, "failed to allocate buffer.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free;
	}

	hb_obj->iova = (u64)hb_obj->dma_addr;

	if (!hb_obj->get_pages) {
		ret = dma_get_sgtable_attrs(to_dma_dev(dev), &sgt,
					    hb_obj->cookie, hb_obj->dma_addr,
					    hb_obj->size, hb_obj->dma_attrs);
		if (ret < 0) {
			DRM_DEV_ERROR(dev->dev, "failed to get sgtable.\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_mem_free;
		}
#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,10,59)
		if (drm_prime_sg_to_page_addr_arrays(&sgt, hb_obj->pages, NULL,
						     nr_pages)) {
#else
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if (drm_prime_sg_to_page_array(&sgt, hb_obj->pages, nr_pages)) {
#endif
			DRM_DEV_ERROR(dev->dev, "invalid sgtable.\n");
			ret = -EINVAL;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_sgt_free;
		}

		sg_free_table(&sgt);
	}

	return 0;

err_sgt_free:
	sg_free_table(&sgt);
err_mem_free:
	if (!hb_obj->get_pages)
		dma_free_attrs(to_dma_dev(dev), hb_obj->size, hb_obj->cookie,
			       hb_obj->dma_addr, hb_obj->dma_attrs);
	else
		put_pages(nr_pages, hb_obj);
err_free:
	kvfree(hb_obj->pages);

	return ret;
}

static void hb_gem_free_buf(struct hb_gem_object *hb_obj)
{
	struct drm_device *dev = hb_obj->base.dev;

	if ((!hb_obj->get_pages) && ((dma_addr_t)0 == hb_obj->dma_addr)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		DRM_DEV_DEBUG_KMS(dev->dev, "dma_addr is invalid.\n");
		return;
	}

	if (false == hb_obj->get_pages)
		dma_free_attrs(to_dma_dev(dev), hb_obj->size, hb_obj->cookie,
			       (dma_addr_t)hb_obj->dma_addr, hb_obj->dma_attrs);
	else
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		put_pages(hb_obj->size >> PAGE_SHIFT, hb_obj);
	kvfree(hb_obj->pages);
}

static void hb_gem_free_object(struct drm_gem_object *obj)
{
	struct hb_gem_object *hb_obj = to_hb_gem_object(obj);

	if (NULL != obj->import_attach) {
		drm_prime_gem_destroy(obj, hb_obj->sgt);
		kvfree(hb_obj->pages);
	} else {
		hb_gem_free_buf(hb_obj);
	}

	drm_gem_object_release(obj);

	kfree(hb_obj);
}

static struct hb_gem_object *hb_gem_alloc_object(struct drm_device *dev,
						 size_t size)
{
	struct hb_gem_object *hb_obj;
	struct drm_gem_object *obj;
	int32_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	hb_obj = kzalloc(sizeof(*hb_obj), GFP_KERNEL);
	if (NULL == hb_obj) {
		DRM_DEV_ERROR(dev->dev, "Fail to alloc struct hb_gem_object\n");
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return NULL;
	}

	hb_obj->size = size;
	obj = &hb_obj->base;

	ret = drm_gem_object_init(dev, obj, size);
	if (ret) {
		DRM_DEV_ERROR(dev->dev, "Fail to initialize gem object\n");
		kfree(hb_obj);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return NULL;
	}

	hb_obj->base.funcs = &hb_gem_default_funcs;

	ret = drm_gem_create_mmap_offset(obj);
	if (ret) {
		DRM_DEV_ERROR(dev->dev, "Fail to create mmap offset\n");
		drm_gem_object_release(obj);
		kfree(hb_obj);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return NULL;
	}

	return hb_obj;
}

static struct hb_gem_object *hb_gem_create_object(struct drm_device *dev, size_t size)
{
	struct hb_gem_object *hb_obj;
	int32_t ret;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	size = PAGE_ALIGN(size);

	hb_obj = hb_gem_alloc_object(dev, size);
	if (IS_ERR_OR_NULL(hb_obj)) {
		DRM_DEV_ERROR(dev->dev, "hobot gem object alloc filed\n");
		return hb_obj;
	}

	ret = hb_gem_alloc_buf(hb_obj);
	if (ret) {
		DRM_DEV_ERROR(dev->dev, "hobot gem buffer alloc filed\n");
		drm_gem_object_release(&hb_obj->base);
		kfree(hb_obj);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return NULL;
	}

	return hb_obj;
}

static struct hb_gem_object *hb_gem_create_with_handle(struct drm_device *dev,
						       struct drm_file *file_drm,
						       size_t size,
						       uint32_t *handle)
{
	struct hb_gem_object *hb_obj;
	struct drm_gem_object *obj;
	int32_t ret;

	hb_obj = hb_gem_create_object(dev, size);
	if (IS_ERR_OR_NULL(hb_obj))
		return hb_obj;

	obj = &hb_obj->base;

	ret = drm_gem_handle_create(file_drm, obj, handle);

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 9, 0)
	drm_gem_object_put(obj);
#else
	drm_gem_object_put_unlocked(obj);
#endif

	if (ret)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return NULL;

	return hb_obj;
}

static int32_t hb_gem_mmap_obj(struct drm_gem_object *obj,
			   struct vm_area_struct *vma)
{
	struct hb_gem_object *hb_obj = to_hb_gem_object(obj);
	struct drm_device *drm_dev = hb_obj->base.dev;
	unsigned long vm_size;
	int32_t ret = 0;

	vm_size = vma->vm_end - vma->vm_start;
	if (vm_size > hb_obj->size) {
		DRM_DEV_ERROR(drm_dev->dev, "Invalid vm_size = %ld, need size = %ld\n", vm_size, hb_obj->size);
		return -EINVAL;
	}

	vma->vm_pgoff = 0;

	if (!hb_obj->get_pages) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		vma->vm_flags &= (ulong)(~VM_PFNMAP);

		ret = dma_mmap_attrs(to_dma_dev(drm_dev), vma, hb_obj->cookie,
				     hb_obj->dma_addr, hb_obj->size,
				     hb_obj->dma_attrs);
	} else {
		uint32_t i, nr_pages, pfn = 0U;
		unsigned long start;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		vma->vm_page_prot = pgprot_writecombine(vma->vm_page_prot);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		vma->vm_flags |= (ulong)(VM_IO | VM_DONTCOPY | VM_DONTEXPAND |
				 VM_DONTDUMP);
		start = vma->vm_start;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		vm_size = PAGE_ALIGN(vm_size);
		nr_pages = vm_size >> PAGE_SHIFT;

		for (i = 0; i < nr_pages; i++) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			pfn = page_to_pfn(hb_obj->pages[i]);

			ret = remap_pfn_range(vma, start, pfn, PAGE_SIZE,
					      vma->vm_page_prot);
			if (ret < 0)
				break;

			start += PAGE_SIZE;
		}
	}

	if (ret)
		drm_gem_vm_close(vma);

	return ret;
}

static struct sg_table *hb_gem_prime_get_sg_table(struct drm_gem_object *obj)
{
	struct hb_gem_object *hb_obj = to_hb_gem_object(obj);

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 9, 0)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return drm_prime_pages_to_sg(obj->dev, hb_obj->pages,
				     hb_obj->size >> PAGE_SHIFT);
#else
	return drm_prime_pages_to_sg(hb_obj->pages, hb_obj->size >> PAGE_SHIFT);
#endif
}

#if LINUX_VERSION_CODE <= KERNEL_VERSION(5, 10, 59)
static void *hb_gem_prime_vmap(struct drm_gem_object *obj)
{
	return NULL;
}
#else
static int32_t hb_gem_prime_vmap(struct drm_gem_object *obj, struct iosys_map *map)
{
	return 0;
}
#endif


#if LINUX_VERSION_CODE <= KERNEL_VERSION(5, 10, 59)
static void hb_gem_prime_vunmap(struct drm_gem_object *obj, void *vaddr)
#else
static void hb_gem_prime_vunmap(struct drm_gem_object *obj, struct iosys_map *map)
#endif
{
	/* Nothing to do */
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct vm_operations_struct hb_vm_ops = {
	.open = drm_gem_vm_open,
	.close = drm_gem_vm_close,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct drm_gem_object_funcs hb_gem_default_funcs = {
	.free = hb_gem_free_object,
	.get_sg_table = hb_gem_prime_get_sg_table,
	.vmap = hb_gem_prime_vmap,
	.vunmap = hb_gem_prime_vunmap,
	.vm_ops = &hb_vm_ops,
};

int32_t hb_gem_dumb_create(struct drm_file *file_drm, struct drm_device *dev,
		       struct drm_mode_create_dumb *args)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_drm_private *priv = dev->dev_private;
	struct hb_gem_object *hb_obj;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t pitch = DIV_ROUND_UP(args->width * args->bpp, 8U);

	if (args->bpp % 10U)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		args->pitch = ALIGN(pitch, priv->pitch_alignment);
	else
		/* for costum 10bit format with no bit gaps */
		args->pitch = pitch;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	args->size = (u64)PAGE_ALIGN(args->pitch * args->height);

	hb_obj =
		hb_gem_create_with_handle(dev, file_drm, args->size, &args->handle);
	return PTR_ERR_OR_ZERO(hb_obj);
}

struct drm_gem_object *hb_gem_prime_import(struct drm_device *dev,
					   struct dma_buf *dma_buffer)
{
	return drm_gem_prime_import_dev(dev, dma_buffer, to_dma_dev(dev));
}

struct drm_gem_object *
hb_gem_prime_import_sg_table(struct drm_device *dev,
			     struct dma_buf_attachment *attach,
			     struct sg_table *sgt)
{
	struct hb_gem_object *hb_obj;
	int32_t npages;
	int32_t ret;
	struct scatterlist *s;
	uint32_t i;
	dma_addr_t expected;
	size_t size = attach->dmabuf->size;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	size = PAGE_ALIGN(size);

	hb_obj = hb_gem_alloc_object(dev, size);
	if (IS_ERR_OR_NULL(hb_obj))
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return ERR_CAST(hb_obj);

	expected = sg_dma_address(sgt->sgl);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	for_each_sg(sgt->sgl, s, sgt->nents, i) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (sg_dma_address(s) != expected) {
			DRM_ERROR("sg_table is not contiguous");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}

		if (sg_dma_len(s) & (PAGE_SIZE - 1U)) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}

		if (i == 0U)
			hb_obj->iova = (u64)sg_dma_address(s);

		expected = sg_dma_address(s) + sg_dma_len(s);
	}

	hb_obj->dma_addr = sg_dma_address(sgt->sgl);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	npages = hb_obj->size >> PAGE_SHIFT;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	hb_obj->pages =
		kvmalloc_array(npages, sizeof(struct page *), GFP_KERNEL);
	if (NULL == hb_obj->pages) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,10,59)
		ret = drm_prime_sg_to_page_addr_arrays(sgt, hb_obj->pages, NULL,
					       npages);
#else
		ret = drm_prime_sg_to_page_array(sgt, hb_obj->pages, npages);
#endif


	if (ret)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free_page;

	hb_obj->sgt = sgt;

	return &hb_obj->base;

err_free_page:
	kvfree(hb_obj->pages);
err:
	hb_gem_free_object(&hb_obj->base);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return NULL;
}

int32_t hb_gem_prime_mmap(struct drm_gem_object *obj, struct vm_area_struct *vma)
{
	int32_t ret = 0;

	ret = drm_gem_mmap_obj(obj, obj->size, vma);
	if (ret < 0)
		return ret;

	return hb_gem_mmap_obj(obj, vma);
}

int32_t hb_gem_mmap(struct file *filp, struct vm_area_struct *vma)
{
	struct drm_gem_object *obj;
	int32_t ret;

	ret = drm_gem_mmap(filp, vma);
	if (ret)
		return ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	obj = vma->vm_private_data;

	if (NULL != obj->import_attach)
		return dma_buf_mmap(obj->dma_buf, vma, 0);

	return hb_gem_mmap_obj(obj, vma);
}
