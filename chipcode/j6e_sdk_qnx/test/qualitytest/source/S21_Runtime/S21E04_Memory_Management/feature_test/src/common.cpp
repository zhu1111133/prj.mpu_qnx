#include "include/common.h"

void creat_fifo(int src,int dst){
    char fifo_name[256];
    if (snprintf(fifo_name,sizeof(fifo_name),"fifo_%d_%d",src,dst) < 0){
        test_err(TAG,"err with snprintf fail ");
    }
    if(access(fifo_name, F_OK) == -1){
        if(0 != mkfifo(fifo_name, 0777)){
            test_err(TAG,"err with mkfifo %s error ",fifo_name);
        }
    }
}

void op_fifo_common(int src, int dst, int wr, void * p){
    //0 -- write 1--read
    char fifo_name[256];
    int fd;
    snprintf(fifo_name,sizeof(fifo_name),"fifo_%d_%d",src,dst);
    if(wr == 0){
        while(1){
            fd = open(fifo_name,O_WRONLY);
            if(fd < 0 )
                usleep(1000);
            else
                break;
        }
        if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
            write(fd,(mult_proc_data_t_common *)p,sizeof(mult_proc_data_t_common));
        }
        else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
            write(fd,(mult_proc_data_t_graphic *)p,sizeof(mult_proc_data_t_graphic));
        }
        else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
            write(fd,(mult_proc_data_t_graphic_group *)p,sizeof(mult_proc_data_t_graphic_group));
        }
        test_info(TAG,"info: pid[%d]write[%s] over",g_hbmem_pid,fifo_name);
    }
    else{
        while(1){
            fd = open(fifo_name,O_RDONLY);
            if(fd < 0 )
                usleep(1000);
            else
                break;
        }
        if((strcmp(g_hbmem_buf_flag,"com") == 0) || (strcmp(g_hbmem_buf_flag,"share_pool") == 0)){
            read(fd,(mult_proc_data_t_common *)p,sizeof(mult_proc_data_t_common));
        }
        else if(strcmp(g_hbmem_buf_flag,"graph") == 0){
            read(fd,(mult_proc_data_t_graphic *)p,sizeof(mult_proc_data_t_graphic));
        }
        else if(strcmp(g_hbmem_buf_flag,"graph_group") == 0){
            read(fd,(mult_proc_data_t_graphic_group *)p,sizeof(mult_proc_data_t_graphic_group));
        }
        test_info(TAG,"info: pid[%d]read[%s] over",g_hbmem_pid,fifo_name);
    }
    close(fd);
}

void compare_get_common_buf(hb_mem_common_buf_t *in_buf,hb_mem_common_buf_t *get_buf){
	ASSERT_EQ(in_buf->fd, get_buf->fd);
	ASSERT_EQ(in_buf->share_id, get_buf->share_id);
	ASSERT_EQ((in_buf->flags)&0xff, (get_buf->flags)&0xff);
	ASSERT_EQ(in_buf->size, get_buf->size);
	ASSERT_EQ(in_buf->virt_addr, get_buf->virt_addr);
	ASSERT_EQ(in_buf->phys_addr, get_buf->phys_addr);
    test_info(TAG,"debug with com_buf compare ended");
}

void compare_get_graphic_buf(hb_mem_graphic_buf_t *in_buf,hb_mem_graphic_buf_t *get_buf, int32_t planes){
	int32_t i = 0;
	ASSERT_EQ(in_buf->plane_cnt, get_buf->plane_cnt);
	ASSERT_EQ(in_buf->format, get_buf->format);
	ASSERT_EQ(in_buf->width, get_buf->width);
	ASSERT_EQ(in_buf->height, get_buf->height);
	ASSERT_EQ(in_buf->stride, get_buf->stride);
	ASSERT_EQ(in_buf->vstride, get_buf->vstride);
	ASSERT_EQ(in_buf->is_contig, get_buf->is_contig);
	ASSERT_EQ(in_buf->flags, get_buf->flags);
	for (i = 0; i < planes; i++) {
		ASSERT_EQ(in_buf->fd[i], get_buf->fd[i]);
		ASSERT_EQ(in_buf->share_id[i], get_buf->share_id[i]);
		ASSERT_EQ(in_buf->size[i], get_buf->size[i]);
		ASSERT_EQ(in_buf->virt_addr[i], get_buf->virt_addr[i]);
		ASSERT_EQ(in_buf->phys_addr[i], get_buf->phys_addr[i]);
	}
    test_info(TAG,"debug with graph_buf compare ended");
}

void compare_import_common_buf(hb_mem_common_buf_t *in_buf,hb_mem_common_buf_t *out_buf){
	ASSERT_NE(in_buf->fd, out_buf->fd); // It may be same in differe process
	ASSERT_EQ(in_buf->share_id, out_buf->share_id);
	ASSERT_EQ((in_buf->flags)&0xff, (out_buf->flags)&0xff);
	ASSERT_EQ(in_buf->size, out_buf->size);
	ASSERT_NE(in_buf->virt_addr, out_buf->virt_addr); // It may be same in differe process
	ASSERT_EQ(in_buf->phys_addr, out_buf->phys_addr);
	ASSERT_EQ(in_buf->offset, out_buf->offset);
}

void compare_import_graphic_buf(hb_mem_graphic_buf_t *in_buf,hb_mem_graphic_buf_t *out_buf, int32_t planes){
	int32_t i = 0;
	ASSERT_EQ(in_buf->plane_cnt, out_buf->plane_cnt);
	ASSERT_EQ(in_buf->format, out_buf->format);
	ASSERT_EQ(in_buf->width, out_buf->width);
	ASSERT_EQ(in_buf->height, out_buf->height);
	ASSERT_EQ(in_buf->stride, out_buf->stride);
	ASSERT_EQ(in_buf->vstride, out_buf->vstride);
	ASSERT_EQ(in_buf->is_contig, out_buf->is_contig);
	ASSERT_EQ(in_buf->flags, out_buf->flags);
	for (i = 0; i < planes; i++) {
		if (in_buf->is_contig != 0) {
			ASSERT_NE(in_buf->fd[0], out_buf->fd[0]);
			ASSERT_EQ(in_buf->share_id[0], out_buf->share_id[0]);
		} else {
			ASSERT_NE(in_buf->fd[i], out_buf->fd[i]);
			ASSERT_EQ(in_buf->share_id[i], out_buf->share_id[i]);
		}
		ASSERT_EQ(in_buf->size[i], out_buf->size[i]);
		ASSERT_NE(in_buf->virt_addr[i], out_buf->virt_addr[i]);
		ASSERT_EQ(in_buf->phys_addr[i], out_buf->phys_addr[i]);
		ASSERT_EQ(in_buf->offset[i], out_buf->offset[i]);
	}
}

void random_data_common(mult_proc_data_t_common * p){
    srand(g_hbmem_pid);
    p->base = rand();
    test_info(TAG,"info: g_hbmem_pid [%d ]base date: %d",g_hbmem_pid,p->base);
    for(uint64_t i = 0; i < p->buf.size; i++){
        p->buf.virt_addr[i] = p->base + i;
    }
}

void random_data_graphic(mult_proc_data_t_graphic * p){
    srand(g_hbmem_pid);
    p->base = rand();
    test_info(TAG,"info: g_hbmem_pid [%d ]base date: %d",g_hbmem_pid,p->base);
    for(int i = 0; i < p->buf.plane_cnt; i++ ){
        for(uint64_t j = 0; j < p->buf.size[i]; j++){
            p->buf.virt_addr[i][j] = p->base + j;
        }
    }
}

int compare_data_common(mult_proc_data_t_common * p){
    test_info(TAG,"info: g_hbmem_pid [%d ] compare_data : %d",g_hbmem_pid,p->base);
    for(uint64_t i = 0; i < p->buf.size; i++){
        if(p->buf.virt_addr[i] != ((p->base + i) & 0xff)){
            test_info(TAG,"info: g_hbmem_pid [%d ] compare_data failed : p->buf.virt_addr[%ld]",g_hbmem_pid,i);
            return -1;
        }
    }
    return 0;
}

int compare_data_graphic(mult_proc_data_t_graphic * p){
    test_info(TAG,"info: g_hbmem_pid [%d ] compare_data : %d",g_hbmem_pid,p->base);
    for(int i = 0; i < p->buf.plane_cnt; i++){
        for(uint64_t j = 0; j < p->buf.size[i]; j++){
            if(p->buf.virt_addr[i][j] != ((p->base + j) & 0xff)){
                test_info(TAG,"info: g_hbmem_pid [%d ] compare_data failed : p->buf.virt_addr[%d]",g_hbmem_pid,i);
                return -1;
            }
        }
    }
    return 0;
}

char * get_heap_name(int64_t heap_mask){
    if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_DMA) {
        return (char *)"ion_cma";
    }
    else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_RESERVERD || heap_mask == HB_MEM_USAGE_PRIV_HEAP_RESERVED) {
        return (char *)"carveout";
    }
    else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_SRAM) {
        return (char *)"custom";
    }
    else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD || heap_mask == HB_MEM_USAGE_PRIV_HEAP_2_RESERVED) {
        return (char *)"cma_reserved";
    }
    else {
        return (char *)"ion_cma";
    }
}

int32_t do_sys_command(int64_t heap_mask){
    int32_t ret;
    char sys_cmd[256];
    snprintf(sys_cmd, sizeof(sys_cmd),
    "cat /sys/kernel/debug/ion/heaps/%s | grep %s",
    get_heap_name(heap_mask), PID_NAME);
    test_info(TAG,"[%d:%d] Do system command %s", getpid(), gettid(), sys_cmd);
    ret = system(sys_cmd);
    test_info(TAG,"[%d:%d] Result %d", getpid(), gettid(), ret);
    return ret;
}

void common_set_buf_thread(hb_mem_common_buf_t *buf,uint8_t value){
    for(uint64_t m_i = 0; m_i < buf->size; m_i++){
       *(uint8_t *)((uint64_t)buf->virt_addr+m_i) = value;
    }
}

int32_t check_pool_get(hb_mem_pool_t * pool ,hb_mem_pool_t * pool_get){
	char *p = (char *)pool;
	char *p1 = (char *)pool_get;
	if((pool_get->flags) & (0x3 != 0x3)){
		return 0;
	}
	for (uint64_t i = 0; i < sizeof(hb_mem_pool_t); i++){
		if((*p+i) != (*p1+i))
			return -1;
	}
	return 0;
}

int32_t check_share_pool_get(hb_mem_share_pool_t * pool, hb_mem_share_pool_t * pool_get){
	EXPECT_EQ(pool->flags&0xff,pool_get->flags&0xff);
	EXPECT_EQ(pool->size,pool_get->size);
	EXPECT_EQ(pool->fd,pool_get->fd);
	EXPECT_EQ(pool->total_buf_cnt,pool_get->total_buf_cnt);
	// EXPECT_EQ(pool->avail_buf_cnt,pool_get->avail_buf_cnt);
	// EXPECT_EQ(pool->reserved,pool_get->reserved);
	test_info(TAG,"info: check get pool ended");
	return 0;
}

uint64_t get_time_us(void){
    struct timespec m_tp;
    clock_gettime(CLOCK_MONOTONIC, &m_tp);
    return ((uint64_t)m_tp.tv_sec*1000000 + m_tp.tv_nsec/1000);
}

void random_data_graphic_group(mult_proc_data_t_graphic_group * p){
    srand(g_hbmem_pid);
    p->base = rand();
    test_info(TAG,"info: g_hbmem_pid [%d ]base date: %d",g_hbmem_pid,p->base);
    for (int i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (p->buf.bit_map & (1U << i)) {
            for(int z = 0; z < p->buf.graph_group[i].plane_cnt; z++){
                for(uint64_t j = 0; j < p->buf.graph_group[i].size[z]; j++){
                    p->buf.graph_group[i].virt_addr[z][j] = p->base + j;
                }
            }
        }
    }
}

int compare_data_graphic_group(mult_proc_data_t_graphic_group * p){
    test_info(TAG,"info: g_hbmem_pid [%d ] compare_data : %d",g_hbmem_pid,p->base);
    for (int i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (p->buf.bit_map & (1U << i)) {
            for(int z = 0; z < p->buf.graph_group[i].plane_cnt; z++){
                for(uint64_t j = 0; j < p->buf.graph_group[i].size[z]; j++){
                    if(p->buf.graph_group[i].virt_addr[z][j] != ((p->base + j) & 0xff)){
                        test_info(TAG,"info: g_hbmem_pid [%d ] compare_data failed : p->buf.graph_group[%d].virt_addr[%d]",g_hbmem_pid,i,z);
                        return -1;
                    }
                }
            }
        }
    }
    return 0;
}

void compare_get_graphic_group(hb_mem_graphic_buf_group_t *in_buf,hb_mem_graphic_buf_group_t *out_buf){
    for (int i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (in_buf->bit_map & (1U << i)) {
            ASSERT_EQ(in_buf->graph_group[i].plane_cnt, out_buf->graph_group[i].plane_cnt);
            ASSERT_EQ(in_buf->graph_group[i].format, out_buf->graph_group[i].format);
            ASSERT_EQ(in_buf->graph_group[i].width, out_buf->graph_group[i].width);
            ASSERT_EQ(in_buf->graph_group[i].height, out_buf->graph_group[i].height);
            ASSERT_EQ(in_buf->graph_group[i].stride, out_buf->graph_group[i].stride);
            ASSERT_EQ(in_buf->graph_group[i].vstride, out_buf->graph_group[i].vstride);
            ASSERT_EQ(in_buf->graph_group[i].is_contig, out_buf->graph_group[i].is_contig);
            ASSERT_EQ(in_buf->graph_group[i].flags, out_buf->graph_group[i].flags);
            for (int32_t j = 0; j < in_buf->graph_group[i].plane_cnt; j++) {
                ASSERT_EQ(in_buf->graph_group[i].fd[j], out_buf->graph_group[i].fd[j]);
                ASSERT_EQ(in_buf->graph_group[i].share_id[j], out_buf->graph_group[i].share_id[j]);
                ASSERT_EQ(in_buf->graph_group[i].size[j], out_buf->graph_group[i].size[j]);
                ASSERT_EQ(in_buf->graph_group[i].virt_addr[j], out_buf->graph_group[i].virt_addr[j]);
                ASSERT_EQ(in_buf->graph_group[i].phys_addr[j], out_buf->graph_group[i].phys_addr[j]);
                ASSERT_EQ(in_buf->graph_group[i].offset[j], out_buf->graph_group[i].offset[j]);
            }
        }
    }
}

void compare_import_graphic_buf_group(hb_mem_graphic_buf_group_t *in_buf,hb_mem_graphic_buf_group_t *out_buf){
    for (int i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (in_buf->bit_map & (1U << i)) {
            ASSERT_EQ(in_buf->graph_group[i].plane_cnt, out_buf->graph_group[i].plane_cnt);
            ASSERT_EQ(in_buf->graph_group[i].format, out_buf->graph_group[i].format);
            ASSERT_EQ(in_buf->graph_group[i].width, out_buf->graph_group[i].width);
            ASSERT_EQ(in_buf->graph_group[i].height, out_buf->graph_group[i].height);
            ASSERT_EQ(in_buf->graph_group[i].stride, out_buf->graph_group[i].stride);
            ASSERT_EQ(in_buf->graph_group[i].vstride, out_buf->graph_group[i].vstride);
            ASSERT_EQ(in_buf->graph_group[i].is_contig, out_buf->graph_group[i].is_contig);
            ASSERT_EQ(in_buf->graph_group[i].flags, out_buf->graph_group[i].flags);
            for (int32_t j = 0; j < in_buf->graph_group[i].plane_cnt; j++) {
                ASSERT_EQ(in_buf->graph_group[i].fd[j], out_buf->graph_group[i].fd[j]);
                ASSERT_EQ(in_buf->graph_group[i].share_id[j], out_buf->graph_group[i].share_id[j]);
                ASSERT_EQ(in_buf->graph_group[i].size[j], out_buf->graph_group[i].size[j]);
                ASSERT_EQ(in_buf->graph_group[i].virt_addr[j], out_buf->graph_group[i].virt_addr[j]);
                ASSERT_EQ(in_buf->graph_group[i].phys_addr[j], out_buf->graph_group[i].phys_addr[j]);
                ASSERT_EQ(in_buf->graph_group[i].offset[j], out_buf->graph_group[i].offset[j]);
            }
        }
    }
}

int32_t write_read_graphic_buf_group(hb_mem_graphic_buf_group_t *buf){
    uint8_t m_vaddr_date = 22;
    for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
        if (buf->bit_map & (1U << m_i)) {
            for (int32_t m_j = 0; m_j < buf->graph_group[m_i].plane_cnt; m_j++){
                for (uint64_t m_z = 0; m_z < buf->graph_group[m_i].size[m_j]; m_z++){
                    buf->graph_group[m_i].virt_addr[m_j][m_z] = m_vaddr_date;
                }
            }
            for (int32_t m_j = 0; m_j < buf->graph_group[m_i].plane_cnt; m_j++){
                for (uint64_t m_z = 0; m_z < buf->graph_group[m_i].size[m_j]; m_z++){
                    if (buf->graph_group[m_i].virt_addr[m_j][m_z] != m_vaddr_date){
                        return -1;
                        break;
                    }
                }
            }
        }
    }
    return 0;
}

int32_t module_flag_check(char *m_flag){
    int32_t ret;
    char sys_cmd[256];
    snprintf(sys_cmd, sizeof(sys_cmd),
    "cat /sys/kernel/debug/ion/heaps/carveout | grep %s | grep %s",PID_NAME,m_flag);
    test_info(TAG,"[%d:%d] Do system command %s", getpid(), gettid(), sys_cmd);
    ret = system(sys_cmd);
    test_info(TAG,"[%d:%d] Result %d", getpid(), gettid(), ret);
    return ret;
}

void verify_graphic_buf_group_cnt(hb_mem_graphic_buf_group_t *buf,int32_t cnt){
    for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
        if (buf->bit_map & (1U << m_i)) {
            EXPECT_EQ(buf->graph_group[m_i].plane_cnt,cnt);
        }
    }
}

void graphic_buf_group_format_change(int32_t m_format,int32_t m_format_array[],uint32_t m_bitmap){
    for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
        if (m_bitmap & (1u << m_i)) {
            m_format_array[m_i] = m_format;
        }
    }
}

void graphic_buf_group_flags_change(int64_t m_flags,int64_t m_flags_array[],uint32_t m_bitmap){
    for (int m_i = 0; m_i < HB_MEM_MAXIMUM_GRAPH_BUF; m_i++) {
        if (m_bitmap & (1u << m_i)) {
            m_flags_array[m_i] = m_flags;
        }
    }
}

void graphic_buf_get_consume_info(hb_mem_graphic_buf_group_t *m_buf_group,int32_t m_cnt){
    int32_t m_get_cnt = 0;
    for (int m_j = 0; m_j < HB_MEM_MAXIMUM_GRAPH_BUF; m_j++) {
        if (m_buf_group->bit_map & (1U << m_j)) {
            for (int m_z = 0; m_z < m_buf_group->graph_group[m_j].plane_cnt; m_z++){
                EXPECT_EQ(hb_mem_get_consume_info(m_buf_group->graph_group[m_j].fd[m_z], &m_get_cnt), 0);
                EXPECT_EQ(m_get_cnt,m_cnt);
            }
        }
    }
}

int32_t while_break(int32_t m_break){
    if (m_break > 1000000){
        return m_break;
    }
    else{
        return 0;
    }
}

int32_t abnormal_process_exit(){
    int32_t m_break = 0;
    int32_t wc = 0;
    while(1){
        FILE *fp;
        char fp_buf[256];
        while(1){
            fp = fopen("kill_subprocess.log","r");
            if (fp != NULL){
                break;
            }
            usleep(10);
        }
        fgets(fp_buf,sizeof(fp_buf),fp);
        sscanf(fp_buf,"%d",&wc);
        fclose(fp);
        test_info(TAG,"wc = %d,fp_buf = %d\r\n",wc,fp_buf[0]);
        if (wc == 1){
            return 0;
        }
        else{
            if (m_break > 1000000){
                test_err(TAG,"while timeout, please check code");
                return 1;
                break;
            }
            usleep(10);
            m_break++;
        }
    }
}
