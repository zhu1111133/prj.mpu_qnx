/**
 * @file hsm_queue.c
 *
 * @NO{S06E08C10}
 * @ASIL{B}
 */

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <malloc.h>
#include <trace.h>
#include "hsm_queue.h"

/*********************************************************************
******************************* Headers  ****************************
*********************************************************************/

/*********************************************************************
******************* Macro Enumeration Definition  *******************
*********************************************************************/

/*********************************************************************
***************************** Structures  ***************************
*********************************************************************/

/*********************************************************************
*************************** Global Variable  ************************
*********************************************************************/

/*********************************************************************
************************* Function Declaration  *********************
*********************************************************************/

/*********************************************************************
************************* Function Definition  **********************
*********************************************************************/
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief create a queue
 *
 * @param[out] queue: new queue to create
 * @param[in] queue: size of the new queue
 *
 * @return 0: not full; 1: full
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hsm_queue_create(hsm_queue_t **p_que, int32_t size)
{
	hsm_queue_t *queue = NULL;
    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	queue = (hsm_queue_t *)malloc(size);
	if(!queue)
	{
		return -1;
	}
	
	memset(queue, 0, size);

	queue->top = -1;
	queue->bottom = -1;

	*p_que = queue;

	return 0;
}
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief destroy the queue
 *
 * @param[in] queue: dst queue to destroy
 *
 * @callgraph
 * @callergraph
 * @design
 */
void hsm_queue_destroy(hsm_queue_t *queue)
{
	if(queue)
	{
		free(queue);
	}
}
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief check the queue is full or not
 *
 * @param[in] queue: dst queue to check
 *
 * @return 0: not full; 1: full
 *
 * @callgraph
 * @callergraph
 * @design
 */
bool hsm_queue_is_full(hsm_queue_t * queue)
{
	bool state = false;

    if(queue->bottom == -1)
    {
        if(queue->top == HSM_QUEUE_MAX_SIZE - 1){
            state = true;
        }
	}
    else if(((queue->top - queue->bottom) + 1) == HSM_QUEUE_MAX_SIZE)
    {
		state = true;
    }

    return state;
}
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief check the queue is empty or not
 *
 * @param[in] queue: dst queue to check
 *
 * @return 0: not empty; 1: emtpy
 *
 * @callgraph
 * @callergraph
 * @design
 */
bool  hsm_queue_is_empty(hsm_queue_t * queue)
{
	bool state = false;

    if(queue->top <= queue->bottom)
    {
		state = true;
    }

    return state;
}
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief push a data entry to queue
 *
 * @param[in] queue: dst queue to push
 * @param[in] pdata: data to push to the queue
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hsm_queue_push(hsm_queue_t *queue, uint32_t data)
{
    int32_t i;
	
    if(hsm_queue_is_full(queue) == true)
    {
        EMSG("the quece is FULL\n");
		//WAITTODO ERRCODE queue 
		return -1;
    }

    if(queue->top < (HSM_QUEUE_MAX_SIZE - 1)) {
        queue->top++; 
        queue->data[queue->top] = data;
    } else{
        for(i = queue->bottom; i <= queue->top; i++)
        {
            queue->data[i - queue->bottom] = queue->data[i];
        }
        
        queue->top = queue->top - queue->bottom;
		if (queue->top == 0)
		{
			queue->top = -1;
		}
		
        queue->bottom = -1;
		queue->top++;
        queue->data[queue->top] = data;
    }
	
    return 0;
}
/**
 * @NO{S06E08C10I}
 * @ASIL{B}
 * @brief pop a data entry from queue
 *
 * @param[in] queue: dst queue to pop
 * @param[out] pdata: data pop from queue
 *
 * @return 0: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hsm_queue_pop(hsm_queue_t *queue,uint32_t *pdata)
{
    if (hsm_queue_is_empty(queue) == true )
    {
        EMSG("the quece is empty");
		//WAITTODO errcode queue is Depletion
		return -1;
    }

	*pdata = queue->data[++(queue->bottom)];

    return 0;
}
