/*
 * Copyright (c) 2023 Horizon Robotics. All Rights Reserved.
 * @brief This file is primarily used for user space testing of the DMA memory-to-memory driver.
 * The purpose is to load as a module.
 * @date 25/NOV/2023
 * @author liying.wang
 */
#ifndef __J6_DMA_TEST_UTILS__
#define __J6_DMA_TEST_UTILS__
#define J6_DMA_IOC_MAGIC     0x83

/* The testing driver can manage a series of buffers.  These are
 * allocated and freed using these calls.
 */
struct j6_dma_alloc_req {
	int size;		/* Size of this request, in bytes. */
	int bufnum;		/* OUT: Number of buffer allocated. */
	int buf_alloc;  /* buf alloc api, 0: dma_alloc_coherent, 1: dma_pool api, 2: kmalloc */
};
#define J6_DMA_IOALLOC _IOWR(J6_DMA_IOC_MAGIC, 2, struct j6_dma_alloc_req *)

struct j6_dma_free_buf_info{
	int buf_index;  /* free buf's index */
	int buf_alloc; /* buf alloc api, 0: dma_alloc_coherent, 1: dma_pool api, 2: kmalloc */
};
/* Free the specified buffer. */
#define J6_DMA_IOFREE _IOW(J6_DMA_IOC_MAGIC, 3, struct j6_dma_free_buf_info *)
// #define J6_DMA_IOFREE _IOW(J6_DMA_IOC_MAGIC, 3, int)

/* Free all used buffers. */
#define J6_DMA_IOFREEALL  _IOW(J6_DMA_IOC_MAGIC, 7, int)
// #define J6_DMA_IOFREEALL  _IO(J6_DMA_IOC_MAGIC, 7)

/* Read/write data into kernel buffer. */
struct j6_dma_bufxfer {
	void *data;
	int size;
	int bufnum;
	int direct; /* dma direct: 0: mem_to_mem, 1: mem_to_dev, 2: dev_to_mem*/
};
#define J6_DMA_IOWBUF _IOW(J6_DMA_IOC_MAGIC, 4, struct j6_dma_bufxfer *)
#define J6_DMA_IORBUF _IOR(J6_DMA_IOC_MAGIC, 5, struct j6_dma_bufxfer *)

/* Use the data mover to copy from one buffer to another. */
struct j6_dma_scopy {
	int srcbuf;
	int destbuf;
	int size;
	int dev_id;
	int chan_id;
	int buf_alloc;  /* buf alloc api, 0: dma_alloc_coherent, 1: dma_pool api, 2: kmalloc */
	int buf_map; /* buf map api, 0: dma_map_page, 1: dma_map_single, 2: dma_map_sg */
	// int sg_buffers;
};
#define J6_DMA_IOSCOPY _IOWR(J6_DMA_IOC_MAGIC, 6, struct j6_dma_scopy *)
#define BUFFER_SIZE 16384



void set_pattern(char *buf, unsigned seed);
int check_pattern(char *buf, unsigned seed);
int alloc_buffer(int fd, int size, int buf_alloc);
void free_buffer(int fd, int buf_num, int buf_alloc);
void free_all(int fd, int buf_alloc);
void write_data(int fd, int bufnum, void *data, int size);
void read_data(int fd, int bufnum, void *data, int size);
int copy_buffer(int fd, int src, int dest, int size, int dev, int chan);
int dma_copy_buffer_check(int fd, int* buf, char tmp_buffer[2][BUFFER_SIZE]);
unsigned int crc32(unsigned char *data, unsigned int size);

#endif /* __MSM_DMA_TEST__ */
