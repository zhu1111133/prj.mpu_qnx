/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <asm/io.h>
#include <linux/delay.h>
#include <time.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#if CONFIG_HOBOT_J6B
#define DDRSYS_BASE_ADDR		(0x26000000UL)
#define DDRSYS_OFFSET			(0x0UL)
#define DDRSYS_DDRCTL_CH_OFFSET		(0x800000UL)
#define DDRSYS_DDRCTL_OFFSET                    (0x0UL)
#endif

#define DDRSYS_BASE(sys)		(DDRSYS_BASE_ADDR + \
					(sys) * DDRSYS_OFFSET)

#define DDRSYS_DDRCTL_CH_BASE(sys, ch)	(DDRSYS_BASE(sys) + \
					DDRSYS_DDRCTL_OFFSET + \
					ch * DDRSYS_DDRCTL_CH_OFFSET)

#define DDRCTL_CH0_ECCCTL		0x1060c
#define DDRCTL_CH0_LNKECCCTL1		0x10984
#define DDRCTL_CH0_ECCCFG0		0x10600

#define DDRCTL_ECCCFG0_ECCMODE_MASK	0x7
#define DDRCTL_ECCCFG0_ECCMODE_ON	0x4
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
void hb_ddr_ecc_interrupt_control(uint32_t enable)
{
	ulong ddrctl_ch_base;
	uint32_t reg_val;
	uint32_t ch;
	uint32_t sys = 0;
	uint32_t inline_ecc_irq_enable_bit = BIT(8) | BIT(9) | BIT(10);
	uint32_t inline_ecc_error_clr_bit = BIT(4) | BIT(3) | BIT(2)
					    | BIT(1) | BIT(0);

	uint32_t link_ecc_error_clr_bit = BIT(6) | BIT(5) | BIT(2) | BIT(1);
	uint32_t link_ecc_irq_enable_bit = BIT(0) | BIT(4);

	for (ch = 0; ch < 2; ch++) {
		ddrctl_ch_base = DDRSYS_DDRCTL_CH_BASE(sys, ch);
		reg_val = readl(ddrctl_ch_base + DDRCTL_CH0_ECCCTL);
		if (enable) {
			/* clear error interrupt & count */
			reg_val |= inline_ecc_error_clr_bit;
			writel(reg_val, ddrctl_ch_base + DDRCTL_CH0_ECCCTL);

			/* enable interrupt */
			reg_val |= inline_ecc_irq_enable_bit;
			writel(reg_val, ddrctl_ch_base + DDRCTL_CH0_ECCCTL);
		}
		else {
			/* disable interrupt */
			reg_val &= ~inline_ecc_irq_enable_bit;
			writel(reg_val, ddrctl_ch_base + DDRCTL_CH0_ECCCTL);
		}

		/* operate linkecc */
		reg_val = readl(ddrctl_ch_base + DDRCTL_CH0_LNKECCCTL1);
		if (enable) {
			/* clear error interrupt & count */
			reg_val |= link_ecc_error_clr_bit;
			writel(reg_val, ddrctl_ch_base + DDRCTL_CH0_LNKECCCTL1);

			/* enable interrupt */
			reg_val |= link_ecc_irq_enable_bit;
			writel(reg_val, ddrctl_ch_base + DDRCTL_CH0_LNKECCCTL1);
		}
		else {
			/* disable interrupt */
			reg_val &= ~link_ecc_irq_enable_bit;
			writel(reg_val, ddrctl_ch_base + DDRCTL_CH0_LNKECCCTL1);
		}
	}

	return ;
}

bool hb_ddr_is_inline_ecc_enable(void)
{
	ulong ddrctl_ch_base;
	uint32_t reg_val;

	ddrctl_ch_base = DDRSYS_DDRCTL_CH_BASE(0, 0);
	reg_val = readl(ddrctl_ch_base + DDRCTL_CH0_ECCCFG0);
	if ((reg_val & DDRCTL_ECCCFG0_ECCMODE_MASK) ==
	    DDRCTL_ECCCFG0_ECCMODE_ON)
		return true;
	else
		return false;
}

