
#ifndef DRIVERS_WATCHDOG_HB_WDT_IOCTL_H_
#define DRIVERS_WATCHDOG_HB_WDT_IOCTL_H_
#define WDT_MAGIC_NUM 'W'  /**< ioctl magic num*/
#define HB_WDT_START					_IO(WDT_MAGIC_NUM, 1)  /**< ioctl cmd to start*/
#define HB_WDT_STOP						_IO(WDT_MAGIC_NUM, 2)  /**< ioctl cmd to stop*/
#define HB_WDT_RESTART					_IO(WDT_MAGIC_NUM, 3)  /**< ioctl cmd to restart*/
#define HB_WDT_GETSTATUS			    _IOR(WDT_MAGIC_NUM, 4, int)  /**< ioctl cmd to get status*/
#define HB_WDT_SETTIMEOUT				_IOW(WDT_MAGIC_NUM, 5, int)  /**< ioctl cmd to set timeout*/
#define HB_WDT_GETTIMEOUT				_IOR(WDT_MAGIC_NUM, 6, int)  /**< ioctl cmd to get timeout*/
#define HB_WDT_GETTIMELEFT				_IOR(WDT_MAGIC_NUM, 7, int)  /**< ioctl cmd to get timeleft*/
#define HB_WDT_SETMODE			        _IOW(WDT_MAGIC_NUM, 8, int)  /**< ioctl cmd to set mode*/
#define HB_WDT_GETMODE			        _IOR(WDT_MAGIC_NUM, 9, int)  /**< ioctl cmd to get mode*/
#define HB_WDT_PAUSE        			_IO(WDT_MAGIC_NUM, 10)  /**< ioctl cmd to pause*/
#define HB_WDT_PROCEED          		_IO(WDT_MAGIC_NUM, 11)  /**< ioctl cmd to proceed*/
#endif
