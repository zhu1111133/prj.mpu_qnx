#ifndef __INTERFACE_H__
#define __INTERFACE_H__
int rtc_read_bin_time(struct rtc_device *rtc, struct rtc_binary_time *tm);
int rtc_read_snapshot_time(struct rtc_device *rtc, struct rtc_binary_time *tm);
#endif// __INTERFACE_H__

