/* qnx cdev file ops */
extern int lpwm_chip_open(struct inode *pinode, struct file *pfile);
extern int lpwm_chip_release(struct inode *pinode, struct file *pfile);
extern long lpwm_chip_ioctl(struct file *pfile, unsigned int cmd, unsigned long args);
