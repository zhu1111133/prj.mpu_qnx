/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

#ifndef _EINC_TEST_HOOK_H
#define _EINC_TEST_HOOK_H

#include <chrono>
#include <thread>
#include <mutex>

#include <map>
#include <vector>
#include <memory>

#include <sys/mman.h>
#include <fcntl.h>
#include <semaphore.h>

#ifndef VRTE_R2408
#include "com/bosch/wave3/testinject/swtestinject_common.h"
#include "com/bosch/wave3/testinject/swtestinject_proxy.h"
#endif

#include "einc_err_inject_shared.h"

namespace wave3 {
namespace einc {

/**
 * @brief Error inject handler
 * 
 * This class is used for error inject test. It interacts with einctest for obtaining 
 * inject parameters and responding inject result.
 * 
 */
class EincErrInjectHandler {
public:
    static EincErrInjectHandler& getInstance();
    void init();
    void start();
    void stop();
    void injectHandlerLoop();

    bool errorInjected(uint8_t dir, uint8_t trx_mode, uint8_t node_id, uint8_t ch_id, int32_t& error);
    void resetInjectValue();

private:
    EincErrInjectHandler();
    ~EincErrInjectHandler();

    EincErrInjectHandler(const EincErrInjectHandler&);
    EincErrInjectHandler& operator=(const EincErrInjectHandler&);

    sem_t                 *_inject_sem;
    int32_t                   _shm_fd;   
    ErrInjectShmT*        _inject_shm;
    bool                  _inject_loop;

    uint8_t               _inject_dir;
    uint8_t               _inject_trx_mode;
    uint8_t               _inject_node_id;
    uint8_t               _inject_ch_id;
    uint8_t               _inject_index;
};

}
}

#endif
