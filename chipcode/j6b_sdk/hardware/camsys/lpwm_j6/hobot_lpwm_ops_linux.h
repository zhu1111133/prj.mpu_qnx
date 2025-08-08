/* Linux pwm ops */
extern int32_t hobot_lpwm_request(struct pwm_chip *chip, struct pwm_device *pwm);
extern void hobot_lpwm_free(struct pwm_chip *chip, struct pwm_device *pwm);
extern int32_t hobot_lpwm_apply(struct pwm_chip *chip, struct pwm_device *pwm,
				const struct pwm_state *state);
/* Linux char dev file ops */
extern int lpwm_chip_open(struct inode *pinode, struct file *pfile);
extern int lpwm_chip_release(struct inode *pinode, struct file *pfile);
extern long lpwm_chip_ioctl(struct file *pfile, unsigned int cmd, unsigned long args);
