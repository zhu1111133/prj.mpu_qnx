/*
 * Horizon Robotics
 *
 *  Copyright (C) 2023 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#include "include/log.h"
#include "include/ratelimit.h"

int32_t log_time_duration(int64_t ts) {
    int32_t ret = 0;
    struct timespec cur;
    clock_gettime(CLOCK_MONOTONIC, &cur);
    if (ts - ((cur.tv_sec << 10) + (cur.tv_nsec >> 20)) < 0)
        ret = 1;
    return ret;
}

int32_t ratelimit(struct ratelimit *rs, const char *tag, const char *file, const char *func, int32_t line) {
    int32_t ret = 0;
    struct timespec ts;
    if (!rs->interval) {
        return 1;
    }

    if (pthread_mutex_lock(&rs->mutex))
        return 0;

    if (!rs->begin) {
        clock_gettime(CLOCK_MONOTONIC, &ts);
        rs->begin = ((ts.tv_sec << 10) + (ts.tv_nsec >> 20));
    }

    if (log_time_duration(rs->begin + (rs->interval << 10))) {
        if (rs->missed) {
            if (!rs->flag) {
                ALOG(LOG_INFO, tag, "lose %d logs(%s:%s:%d) due to rate limit\n", rs->missed, file, func, line);
                rs->missed = 0;
            }
        }
        clock_gettime(CLOCK_MONOTONIC, &ts);
        rs->begin = ((ts.tv_sec << 10) + (ts.tv_nsec >> 20));
        rs->printed = 0;
    }
    if (rs->burst && rs->burst > rs->printed) {
        rs->printed++;
        ret = 1;
    } else {
        rs->missed++;
        ret = 0;
    }
    pthread_mutex_unlock(&rs->mutex);

    return ret;
}
