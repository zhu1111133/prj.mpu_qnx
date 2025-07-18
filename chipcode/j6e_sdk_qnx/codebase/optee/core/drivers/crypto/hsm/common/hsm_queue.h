/**
 * @file hsm_queue.h
 *
 * @NO{S06E08C10}
 * @ASIL{B}
 */

#ifndef __HSM_QUEUE_H__
#define __HSM_QUEUE_H__

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
/**
 * @NO{S06E08C10}
 * @def HSM_QUEUE_MAX_SIZE
 * max entry of a queue
 */ 
#define HSM_QUEUE_MAX_SIZE  16

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
/**
 * @struct hsm_queue_t
 * @brief Describe a queue
 * @NO{S06E08C10}
 */
typedef struct {
    int32_t  top;  /**< top of a queue */
    int32_t  bottom;  /**< bottom of a queue */
    uint32_t data[HSM_QUEUE_MAX_SIZE];  /**< data entry of a queue */
} hsm_queue_t;

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

void hsm_queue_destroy(hsm_queue_t *queue);
int32_t hsm_queue_create(hsm_queue_t **p_que, int32_t size);
int32_t hsm_queue_pop(hsm_queue_t *queue,uint32_t *pdata);
int32_t hsm_queue_push(hsm_queue_t *queue, uint32_t data);

#endif /*__HSM_QUEUE_H__*/
