/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "timesync_sample.h"
#define APSYNC_SLAVE_IP "192.168.6.10"

#ifdef __QNX__
#undef  pr_err
#define pr_err printf
#undef  pr_info
#define pr_info printf
#undef  pr_warn
#define pr_warn printf
#undef  pr_debug
#define pr_debug printf
#endif

int is_running = 1;
uint8_t phc_sync = 0, sys_sync = 0;
uint8_t phc_lock = 1, sys_lock = 1;
                         /*  pps0         pps1        pps2          pps3            pps4    */
const char *pps_name[] = {"rtc_sync", "pps_sync0", "pps_sync1",  "pps_sync2", "mcu_eth_sync"};
double servo_max_frequency = 100000000;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
int pps_source = 3;
#else
int pps_source = 4;
#endif

uint32_t CalculateChecksum(const uint8_t *data, uint32_t len) {
    uint32_t checksum = 0;
    for (uint32_t i = 0; i < len; i++) {
        checksum += (uint32_t)data[i];
    }
    return checksum;
}

int32_t InitIpcfhal(const char *config_file, const char *config_channel,\
                           struct IPCFHAL_Channel *IpcChanel) {
    int32_t ret;
    ret = HorizonHal_IPCF_GetChannelbyJson(config_channel, IpcChanel, config_file);
    if (ret >= 0) {
        ret = HorizonHal_IPCF_Init(IpcChanel);
        if (ret >= 0) {
            ret = HorizonHal_IPCF_Config(IpcChanel);
            if (ret < 0) {
                pr_err("Timesync Err:%s channel config failed, ret %d\n", config_channel, ret);
                return ret;
            }
        } else {
            pr_err("Timesync Err:%s channel init failed, ret %d\n", config_channel, ret);
            return ret;
        }
    } else {
        pr_err("Timesync Err:get %s channel info by %s failed, ret %d\n",
                    config_channel, config_file, ret);
        return ret;
    }
    return 1;
}

void servo_sync_interval(struct pi_servo *servo, double interval) {
    servo->kp = servo->configured_pi_kp_scale * pow(interval, servo->configured_pi_kp_exponent);
    if (servo->kp > servo->configured_pi_kp_norm_max / interval)
        servo->kp = servo->configured_pi_kp_norm_max / interval;

    servo->ki = servo->configured_pi_ki_scale * pow(interval, servo->configured_pi_ki_exponent);
    if (servo->ki > servo->configured_pi_ki_norm_max / interval)
        servo->ki = servo->configured_pi_ki_norm_max / interval;

    pr_debug("sync interval %.3f kp %.3f ki %.6f\n",\
            interval, servo->kp, servo->ki);
}

void servo_init(struct pi_servo *pi_servo) {
    pi_servo->first_update = 1;
    pi_servo->first_step_threshold = 0.00002;
    pi_servo->step_threshold = 2.0;
    pi_servo->configured_pi_ki_scale = 0.0;
    pi_servo->configured_pi_kp_scale = 0.0;
    pi_servo->configured_pi_kp_exponent = -0.3;
    pi_servo->configured_pi_ki_exponent = 0.4;
    pi_servo->configured_pi_ki_norm_max = 0.3;
    pi_servo->configured_pi_kp_norm_max = 0.7;
}

int servo_create(int fadj, int max_ppb, int sw_ts, struct pi_servo *pi_servo) {
    pi_servo->drift  = fadj;
    pi_servo->last_freq     = fadj;
    pi_servo->kp            = 0.0;
    pi_servo->ki            = 0.0;

    if (pi_servo->configured_pi_kp && pi_servo->configured_pi_ki) {
        pi_servo->configured_pi_kp_scale = pi_servo->configured_pi_kp;
        pi_servo->configured_pi_ki_scale = pi_servo->configured_pi_ki;
        pi_servo->configured_pi_kp_exponent = 0.0;
        pi_servo->configured_pi_ki_exponent = 0.0;
        pi_servo->configured_pi_kp_norm_max = MAX_KP_NORM_MAX;
        pi_servo->configured_pi_ki_norm_max = MAX_KI_NORM_MAX;
    } else if (!pi_servo->configured_pi_kp_scale || !pi_servo->configured_pi_ki_scale) {
        if (sw_ts) {
            pi_servo->configured_pi_kp_scale = SWTS_KP_SCALE;
            pi_servo->configured_pi_ki_scale = SWTS_KI_SCALE;
        } else {
            pi_servo->configured_pi_kp_scale = HWTS_KP_SCALE;
            pi_servo->configured_pi_ki_scale = HWTS_KI_SCALE;
        }
    }

    if (pi_servo->step_threshold > 0.0) {
        pi_servo->step_threshold = pi_servo->step_threshold * NS_PER_SEC;
    } else {
        pi_servo->step_threshold = 0.0;
    }

    if (pi_servo->first_step_threshold > 0.0) {
        pi_servo->first_step_threshold =
            pi_servo->first_step_threshold * NS_PER_SEC;
    } else {
        pi_servo->first_step_threshold = 0.0;
    }

    pi_servo->max_frequency = max_ppb;
    if (pi_servo->max_frequency && servo_max_frequency > pi_servo->max_frequency) {
        pi_servo->max_frequency = servo_max_frequency;
    }

    pi_servo->first_update = 1;

    return 0;
}

double pi_sample(struct pi_servo *s, int64_t offset, uint64_t local_ts,
        double weight,
        enum servo_state *state) {
    double ki_term, ppb = s->last_freq;
    double freq_est_interval, localdiff;

    switch (s->count) {
    case 0:
        s->offset[0] = offset;
        s->local[0] = local_ts;
        *state = SERVO_UNLOCKED;
        s->count = 1;
        break;
    case 1:
        s->offset[1] = offset;
        s->local[1] = local_ts;

        if (s->local[0] >= s->local[1]) {
            *state = SERVO_UNLOCKED;
            s->count = 0;
            break;
        }

        localdiff = (s->local[1] - s->local[0]) / 1e9;
        localdiff += localdiff * FREQ_EST_MARGIN;
        freq_est_interval = 0.016 / s->ki;
        if (freq_est_interval > 1000.0) {
            freq_est_interval = 1000.0;
        }
        if (localdiff < freq_est_interval) {
            *state = SERVO_UNLOCKED;
            break;
        }

        s->drift += (1e9 - s->drift) * (s->offset[1] - s->offset[0]) /
                        (s->local[1] - s->local[0]);

        if (s->drift < -s->max_frequency)
            s->drift = -s->max_frequency;
        else if (s->drift > s->max_frequency)
            s->drift = s->max_frequency;

        if ((s->first_update &&
             s->first_step_threshold &&
             s->first_step_threshold < llabs(offset)) ||
            (s->step_threshold &&
             s->step_threshold < llabs(offset)))
            *state = SERVO_JUMP;
        else
            *state = SERVO_LOCKED;

        ppb = s->drift;
        s->count = 2;
        break;
    case 2:
        if (s->step_threshold &&
            s->step_threshold < llabs(offset)) {
            *state = SERVO_UNLOCKED;
            s->count = 0;
            break;
        }

        ki_term = s->ki * offset * weight;
        ppb = s->kp * offset * weight + s->drift + ki_term;
        if (ppb < -s->max_frequency) {
            ppb = -s->max_frequency;
        } else if (ppb > s->max_frequency) {
            ppb = s->max_frequency;
        } else {
            s->drift += ki_term;
        }
        *state = SERVO_LOCKED;
        break;
    }

    s->last_freq = ppb;
    return ppb;
}

void update_clock(struct pi_servo *pi_servo, timesyncClock *hb_clock,
        int64_t offset, struct timespec time) {
    double ppb;
    enum servo_state state = SERVO_UNLOCKED;
    uint64_t ts;
    int8_t ret;

    ts = time.tv_sec * NS_PER_SEC;
    ts += time.tv_nsec;

    ppb = pi_sample(pi_servo, offset, ts, 1.0, &state);

    switch (state) {
    case SERVO_UNLOCKED:
        break;
    case SERVO_JUMP:
        ret = timesyncAdjClockTime(hb_clock, offset);
        if(ret < 0) {
            pr_err("clock step failed! offset:%ld clock type:%d\n", offset, hb_clock->type);
            exit(1);
        }
        break;
    case SERVO_LOCKED:
    case SERVO_LOCKED_STABLE:
        ret = timesyncSetClockFreq(hb_clock, ppb);
        if(ret < 0) {
            pr_err("clock freq adjust failed! ppb:%f clock type:%d\n", ppb, hb_clock->type);
            exit(1);
        }
        break;
    }
}

#ifdef __linux__
/*find pps path with pps name*/
int find_pps_path(char *pps_path, const char *pps_find_name) {
    int fd;
    int ret;
    char current_pps_name[MAX_PPS_PATH];

    if ((pps_path == NULL) || (pps_find_name == NULL)) {
        return -EINVAL;
    }

    for (int i = 0; i < 5; i++) {
        memset(current_pps_name, 0, sizeof(current_pps_name));
        memset(pps_path, 0, MAX_PPS_PATH);

        snprintf(pps_path, MAX_PPS_PATH, "/sys/class/pps/pps%d/name", i);

        fd = open(pps_path, O_RDONLY);
        if (fd < 0) {
            pr_err("open pps_path failed\n");
            return -1;
        }

        ret = read(fd, current_pps_name, sizeof(current_pps_name));
        if (ret < 0) {
            close(fd);
            pr_err("read pps_name error\n");
            return -1;
        }

        if (strstr(current_pps_name, pps_find_name) != NULL) {
            snprintf(pps_path, MAX_PPS_PATH, "/dev/pps%d", i);
            close(fd);
            return 0;
        }

        close(fd);
    }

    close(fd);
    return -1;
}
#endif
#ifdef __QNX__
/*find pps path with pps index*/
int find_pps_path(char *pps_path, int id) {
    snprintf(pps_path, MAX_PPS_PATH, "/dev/pps%d", id);
    return 0;
}
#endif

void usage(char *progname) {
    (void)fprintf(stderr,
        "\nusage: %s [options]\n\n"
        "   -s      -s 0: do not sync system time, -s 1: sync system time\n"
        "   -S      set step threshold\n"
        "   -e      -e 1: adjust frequncy, -e 0: do not adjust frequncy\n"
        "   -l      set log level. default 11. range: ALOG[0-5] stdout[10-15]\n"
        "   -m      set max frequency\n"
        "   -G      gps timesync\n"
        "   -P      set pps source\n"
        "   -d      do not lock phc time\n"
        "   -D      do not lock sys time\n"
        "   -r      rtc timesync\n"
        "   -b      sync mcu stbm time to linux sys clock\n"
        "   -a      ap timesync\n"
        "   -p      set ptp id. -p 0: ptp0, -p 1: ptp1\n"
        "   -w      set max sys clock offset value(ns) for warning. default 1ms\n"
        "   -n      set max phc offset value(ns) for warning. default 100us\n"
        "   -h      help message\n"
        "\n",
        progname);
}

void sigint_handler(int sig) {
    if (sig == SIGINT){
        is_running = 0;
    }
}

int main(int argc, char *argv[]) {
    int ret;
    int opt;
    char *optstring = (char *)"Ddbhram:l:S:w:n:s:e:p:P:G";
    uint8_t loglevel = 15;
    uint8_t sync_sys = 1;/*If sync_sys = 0, do not update sys clock. Otherwise, update sys clock*/
    uint8_t sync_rtc = 0;
    uint8_t sync_ap = 0;
    uint8_t GPSTimeSource = 0;
    uint8_t StbmTimeSource = 0;
    uint8_t ptp_id  = 0;
    uint8_t use_servo = 1;
    int64_t offset;
    double interval = 1.0;
    uint32_t phc_warning_offset = 100000; /*if phc clock time offset > 100us, we should report warning*/
    uint32_t sys_warning_offset = 1000000; /*if sys time offset > 1ms, we should report warning*/

    struct gps_monitor *gps_info;
#ifdef __linux__
    static const char *config_file = "timesync_ipcf_config.json";
#endif
#ifdef __QNX__
    static const char *config_file = "/app/sample/S83_Sample/S83E10_Timesync/timesync_sample/json/timesync_ipcf_config.json";
#endif
    static const char *config_channel = "timesync";
    struct IPCFHAL_Channel Chanel;
    tp_type ipc_timesync_pack;
    tp_type udp_timesync_pack;

    timesyncClock phc_clock;
    timesyncClock sys_clock;
    timesyncClock rtc_clock;

    char pps_path[MAX_PPS_PATH] = {0};
    timesyncPPS hb_pps;
    pps_info_t infobuf;
    struct timespec rtc_ts;
    struct timespec stbm_ts;
    struct timespec phc_ts;
    struct timespec gps_ts;
    struct timespec source_ts;
    struct timespec sys_current_time;
    struct timespec phc_current_time;
    struct timespec rtc_current_time;
    struct timespec rxtime;
    static struct pi_servo pi_servo_phc, pi_servo_sys;
    double ppb_phc, ppb_sys;
    int max_ppb_phc, max_ppb_sys;

    struct sockaddr_in server_addr;
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9876);
    inet_pton(AF_INET, APSYNC_SLAVE_IP, &server_addr.sin_addr);

    while ((opt = getopt(argc, argv, optstring)) != -1) {
        switch (opt) {
        case 'S':
            pi_servo_phc.step_threshold = (double)atoi(optarg);
            pi_servo_sys.step_threshold = (double)atoi(optarg);
            break;
        case 'r':
            sync_rtc = 1;
            break;
        case 'd':
            phc_lock = 0;
            break;
        case 'b':
            StbmTimeSource = 1;
            break;
        case 'D':
            sys_lock = 0;
            break;
        case 'a':
            sync_ap = 1;
            break;
        case 'G':
            GPSTimeSource = 1;
            break;
        case 'P':
            pps_source= atoi(optarg);
            break;
        case 's':
            sync_sys = (uint8_t)atoi(optarg);
            break;
        case 'p':
            ptp_id = (uint8_t)atoi(optarg);
            break;
        case 'e':
            use_servo = (uint8_t)atoi(optarg);
            break;
        case 'm':
            servo_max_frequency = (double)atoi(optarg);
            break;
        case 'w':
            sys_warning_offset = (uint32_t)atoi(optarg);
            break;
        case 'n':
            phc_warning_offset = (uint32_t)atoi(optarg);
            break;
        case 'l':
            loglevel = atoi(optarg);
            if ((loglevel <= 5) || (loglevel >= 10 && loglevel <= 15))
                setenv(LOGLEVEL_ENV, optarg, 1);
            else
                pr_err("Invalid loglevel %d. Using default 11.\n", loglevel);
            break;
        case 'h':
            usage(argv[0]);
            return 0;
        }
    }

    memset(&pi_servo_phc, 0x00, sizeof(pi_servo_phc));
    memset(&pi_servo_sys, 0x00, sizeof(pi_servo_sys));
    servo_init(&pi_servo_phc);
    servo_init(&pi_servo_sys);
    signal(SIGINT, sigint_handler);

    if(sync_rtc || StbmTimeSource) {
        ret = InitIpcfhal(config_file, config_channel, &Chanel);
        if (ret < 0) {
            pr_err("ipcfhal init failed %d\n", ret);
            goto exit1;
        }
        pr_info("ipcfhal init succeed\n");
    }

#ifdef __linux__
    ret = find_pps_path(pps_path, pps_name[pps_source]);
#endif
#ifdef __QNX__
    ret = find_pps_path(pps_path, pps_source);
#endif
    if (ret < 0) {
        pr_err("Find pps path failed\n");
        goto exit1;
    }
    pr_info("Find pps path:%s succeed\n", pps_path);

    memset(&gps_info, 0, sizeof(gps_info));
    if(GPSTimeSource) {
        gps_info = create_gps_monitor();
        if (!gps_info) {
            pr_err("Create GPS monitor failed\n");
            goto exit1;
        }
    }

    ret = timesyncOpenPPS(pps_path, &hb_pps);
    if (ret < 0) {
        pr_err("Open pps %s failed\n", pps_path);
        goto exit1;
    }
    pr_info("Open pps:%s succeed\n", pps_path);

    if(ptp_id == 0) {
        ret = timesyncOpenClock(CLOCK_PHC0_ID, &phc_clock);
    } else {
        ret = timesyncOpenClock(CLOCK_PHC1_ID, &phc_clock);
    }

    if (ret < 0) {
        pr_err("Open phc%d clock failed. ret = %d\n", ptp_id, ret);
        goto exit2;
    }
    pr_info("Open ptp%d succeed\n", ptp_id);

    ret = timesyncOpenClock(CLOCK_SYS_ID, &sys_clock);
    if (ret < 0) {
        pr_err("Open sys clock failed %d\n", ret);
        goto exit3;
    }
    pr_info("Open sys clock succeed\n");

    ret = timesyncOpenClock(CLOCK_EXRTC_32768_ID, &rtc_clock);
    if (ret < 0) {
        pr_err("Open rtc clock failed\n");
        goto exit4;
    }
    pr_info("Open rtc clock  succeed\n");

    /*create sys clock servo*/
    ret = timesyncGetClockFreq(&sys_clock, &ppb_sys);
    if (ret < 0) {
        pr_err("Get sys clock freq failed %d\n", ret);
        goto exit5;
    }
    ret = timesyncSetClockFreq(&sys_clock, ppb_sys);
    if (ret < 0) {
        pr_err("Set sys clock freq failed %d\n", ret);
        goto exit5;
    }
    max_ppb_sys = timesyncGetMaxClockFreq(&sys_clock);
    servo_create(-ppb_sys, max_ppb_sys, 0, &pi_servo_sys);
    servo_sync_interval(&pi_servo_sys, interval);

    /*create phc clock servo*/
    ret = timesyncGetClockFreq(&phc_clock, &ppb_phc);
    if (ret < 0) {
        pr_err("Get ptp%d clock freq failed %d\n", ptp_id, ret);
        goto exit5;
    }
    ret = timesyncSetClockFreq(&phc_clock, ppb_phc);
    if (ret < 0) {
        pr_err("Set ptp%d clock freq failed %d\n", ptp_id, ret);
        goto exit5;
    }
    max_ppb_phc = timesyncGetMaxClockFreq(&phc_clock);
    servo_create(-ppb_phc, max_ppb_phc, 0, &pi_servo_phc);
    servo_sync_interval(&pi_servo_phc, interval);

    /*set phc snapshot source*/
    ret = timesyncSetClockSnapshotSource(&phc_clock, (enum timesyncSnapshotSource)pps_source);
    if (ret < 0) {
        pr_err("Set phc snapshot source failed\n");
        goto exit5;
    }

    while (is_running) {
        pr_info("************************************************\n");
        ret = timesyncFetchPPS(&hb_pps, &infobuf);
        if (ret < 0) {
            pr_warn("Fetch pps info failed\n");
            continue;
        }
        clock_gettime(CLOCK_MONOTONIC, &rxtime);
        pr_info("Monotonic time: second = %ld, nanosecond = %ld\n",
                rxtime.tv_sec,
                rxtime.tv_nsec);
        pr_info("PPS fetch infobuf time: second = %ld, nanosecond = %ld\n",
                infobuf.assert_timestamp.tv_sec,
                infobuf.assert_timestamp.tv_nsec);

        usleep(10000);
        memset(&rtc_ts, 0, sizeof(rtc_ts));
        ret = timesyncGetClockSnapshotTime(&rtc_clock, &rtc_ts);
        if (ret < 0) {
            pr_err("Get rtc clock snapshot time failed\n");
            goto exit5;
        }
        pr_info("rtc snapshot: sec = %ld, nsec = %ld\n", rtc_ts.tv_sec, rtc_ts.tv_nsec);
        memset(&phc_ts, 0, sizeof(phc_ts));
        ret = timesyncGetClockSnapshotTime(&phc_clock, &phc_ts);
        if (ret < 0) {
            pr_err("Get ptp%d clock snapshot time failed\n", ptp_id);
            goto exit5;
        }
        pr_info("ptp%d snapshot: sec = %ld, nsec = %ld\n", ptp_id, phc_ts.tv_sec, phc_ts.tv_nsec);

        if(GPSTimeSource) {
            memset(&gps_ts, 0, sizeof(gps_ts));
            pr_info("try to get GPS time...\n");
            ret =  get_gps_time(gps_info, rxtime, &gps_ts, 7); 
            if(ret) {
                pr_warn("skip invalid GPS time\n");
                continue;
            } else
            {
                pr_info("GPS snapshot: sec = %ld, nsec = %ld\n", gps_ts.tv_sec, gps_ts.tv_nsec);
            }
        }

        memset(&stbm_ts, 0, sizeof(stbm_ts));
        if(StbmTimeSource) {/*sync mcu stbm time to sys clock*/
            ret = HorizonHal_IPCF_Recv((uint8_t*)&ipc_timesync_pack,\
                                      sizeof(ipc_timesync_pack), -1, &Chanel);
            if (ret >= 0) {
                pr_info("Timesync Info: get ipc timesync pack succeed\n");
            } else {
                pr_err("Timesync Info: get ipc timesync pack failed\n");
                goto exit5;
            }
            stbm_ts = ipc_timesync_pack.phc_ts;
            pr_info("stbm snapshot: sec = %ld, nsec = %ld\n", stbm_ts.tv_sec, stbm_ts.tv_nsec);
        }

        if(GPSTimeSource) {
            source_ts = gps_ts;
        } else {
            source_ts = rtc_ts;
        }

        /*Adjust mcu rtc time via ipc*/
        if(sync_rtc) {
            ipc_timesync_pack.rtc_ts = rtc_ts;
            ipc_timesync_pack.phc_ts = (GPSTimeSource == 1)? gps_ts : phc_ts;

            ipc_timesync_pack.checksum = CalculateChecksum((const uint8_t *)\
                                         (&ipc_timesync_pack), 2*sizeof(struct timespec));
            ret = HorizonHal_IPCF_Send((uint8_t*)&ipc_timesync_pack,\
                                      sizeof(ipc_timesync_pack), &Chanel);
            if (ret >= 0) {
                pr_info("Timesync Info: timesync ipc send data succeed\n");
            } else {
                pr_err("Timesync Info: timesync ipc send data failed\n");
                goto exit5;
            }
            continue;
        }

        /*sync external mcu time via network*/
        if(sync_ap) {
            udp_timesync_pack.rtc_ts = rtc_ts;
            udp_timesync_pack.phc_ts = (GPSTimeSource == 1)? gps_ts : phc_ts;

            udp_timesync_pack.checksum = CalculateChecksum((const uint8_t *)\
                                           (&udp_timesync_pack), 2*sizeof(struct timespec));
            ret = sendto(sockfd, (uint8_t*)&udp_timesync_pack,\
                    sizeof(udp_timesync_pack), 0, (struct sockaddr*)&server_addr, sizeof(server_addr));

            if (ret >= 0) {
                pr_info("Timesync Info: timesync send udp pack succeed\n");
            } else {
                pr_err("Timesync Info: timesync send udp pack failed\n");
                goto exit5;
            }
            continue;
        }

        /*Adjust phc time*/
        offset = (source_ts.tv_sec * NS_PER_SEC + source_ts.tv_nsec) - \
                 (phc_ts.tv_sec * NS_PER_SEC + phc_ts.tv_nsec);
        pr_info("ptp%d  offset: %ld ns\n", ptp_id, offset);
        if((phc_sync == 0) && (llabs(offset) < (phc_warning_offset / 2)) && phc_lock) {
            phc_sync = 1;
            pr_info("phc%d sync lock. phc offset:%ld ns\n", ptp_id, offset);
        }

        if (llabs(offset) >= phc_warning_offset) {
            pr_warn("ptp%d offset warning:%lld ns\n", ptp_id, llabs(offset));
        }

        if((phc_sync == 0) || (llabs(offset) < phc_warning_offset)) {
            if (use_servo) { /*adjust time with frequncy servo*/
                update_clock(&pi_servo_phc, &phc_clock, offset, phc_ts);
            } else { /*adjust time with offset adj*/
                ret = timesyncAdjClockTime(&phc_clock, offset);
                if(ret < 0) {
                    pr_err("adjust clock offset failed! clock type:%d\n", phc_clock.type);
                    goto exit5;
                }
            }
        }

        /*Adjust sys time*/
        if(StbmTimeSource) {
            source_ts = stbm_ts;
        }

        offset = (source_ts.tv_sec * NS_PER_SEC + source_ts.tv_nsec) - \
                 (infobuf.assert_timestamp.tv_sec * NS_PER_SEC + infobuf.assert_timestamp.tv_nsec);

        if(1 == sync_sys){/*sync system clock directly*/
            pr_info("systime offset: %ld ns\n", offset);
            if((sys_sync == 0) && (llabs(offset) < (sys_warning_offset / 2)) && sys_lock) {
                sys_sync = 1;
                pr_info("systime sync locked. systime offset:%ld ns\n", offset);
            }
            if (llabs(offset) >= sys_warning_offset) {
                pr_warn("systime offset warning:%lld ns\n", llabs(offset));
            }
            if ((sys_sync == 0) || (llabs(offset) < sys_warning_offset)) {
                if(use_servo){
                    update_clock(&pi_servo_sys, &sys_clock, offset, infobuf.assert_timestamp);
                } else {
                    ret = timesyncAdjClockTime(&sys_clock, offset);
                    if(ret < 0) {
                        pr_err("adjust clock offset failed! clock type:%d\n", sys_clock.type);
                        goto exit5;
                    }
                }
            }
        } else {
            /*not to sync sys time*/
        }
        ret = timesyncGetCurrentTime(&rtc_clock, &rtc_current_time);
        if (ret < 0) {
            pr_err("Get rtc clock current time failed\n");
            goto exit5;
        }

        ret = timesyncGetCurrentTime(&phc_clock, &phc_current_time);
        if (ret < 0) {
            pr_err("Get ptp%d clock current time failed\n", ptp_id);
            goto exit5;
        }

        ret = timesyncGetCurrentTime(&sys_clock, &sys_current_time);
        if (ret < 0) {
            pr_err("Get sys clock current time failed\n");
            goto exit5;
        }

        pr_info("time after adjust:\n");
        pr_info("ptp%d: sec = %ld, nsec = %ld\n", ptp_id, phc_current_time.tv_sec, \
                phc_current_time.tv_nsec);
        pr_info("rtc: sec = %ld, nsec = %ld\n", rtc_current_time.tv_sec, rtc_current_time.tv_nsec);
        pr_info("sys: sec = %ld, nsec = %ld\n", sys_current_time.tv_sec, sys_current_time.tv_nsec);

    }

    timesyncCloseClock(&phc_clock);
    timesyncCloseClock(&sys_clock);
    timesyncCloseClock(&rtc_clock);
    timesyncClosePPS(&hb_pps);
    return 0;

exit1:
    return -1;
exit2:
    timesyncClosePPS(&hb_pps);
    return -1;
exit3:
    timesyncClosePPS(&hb_pps);
    timesyncCloseClock(&phc_clock);
    return -1;
exit4:
    timesyncClosePPS(&hb_pps);
    timesyncCloseClock(&phc_clock);
    timesyncCloseClock(&sys_clock);
    return -1;
exit5:
    timesyncClosePPS(&hb_pps);
    timesyncCloseClock(&phc_clock);
    timesyncCloseClock(&sys_clock);
    timesyncCloseClock(&rtc_clock);
    close(sockfd);
    return -1;
}
