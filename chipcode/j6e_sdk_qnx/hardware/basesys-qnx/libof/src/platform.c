/**
 * @file platform.c
 *
 * @NO{S17E09C01U}
 * @ASIL{B}
 */
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <osal.h>

#include <of_fdt.h>
#include "of_fdt_int.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define OF_IMAP_NO_PHANDLE	0x00000002

#define of_irq_workarounds (0)

/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------- Function Prototypes -----------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------------- Global variables  -----------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------------- Local variables  ------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------------- Global Function -------------------------------*/
/******************************************************************************/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
struct device_node *of_irq_find_parent(struct device_node *child)
{
	struct device_node *p;
	phandle parent;

	if (of_node_get(child) == NULL)
		return NULL;

	do {
		if (of_property_read_u32(child, "interrupt-parent", &parent)) {
			p = of_get_parent(child);
		} else	{
			// if (of_irq_workarounds & OF_IMAP_NO_PHANDLE)
			// 	p = of_node_get(of_irq_dflt_pic);
			// else
				p = of_find_node_by_phandle(parent);
		}
		of_node_put(child);
		child = p;
	} while ((p != NULL) && of_get_property(p, "#interrupt-cells", NULL) == NULL);

	return p;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int of_irq_parse_raw(const __be32 *addr, struct of_phandle_args *out_irq)
{
	struct device_node *ipar, *tnode, *old = NULL, *newpar = NULL;
	__be32 initial_match_array[MAX_PHANDLE_ARGS];
	const __be32 *match_array = initial_match_array;
	//coverity[misra_c_2012_rule_9_5_violation:SUPPRESS], ## violation reason SYSSW_V_9.5_01
	const __be32 *tmp, *imap, *imask, dummy_imask[] = { [0 ... MAX_PHANDLE_ARGS] = cpu_to_be32(~0UL) };
	u32 intsize = 1, addrsize, newintsize = 0, newaddrsize = 0;
	int imaplen, i, rc = -EINVAL;
	u32 match;

#ifdef DEBUG
	of_print_phandle_args("of_irq_parse_raw: ", out_irq);
#endif

	ipar = of_node_get(out_irq->np);

	/* First get the #interrupt-cells property of the current cursor
	 * that tells us how to interpret the passed-in intspec. If there
	 * is none, we are nice and just walk up the tree
	 */
	do {
		if ((of_property_read_u32(ipar, "#interrupt-cells", &intsize) == 0))
			break;
		tnode = ipar;
		ipar = of_irq_find_parent(ipar);
		of_node_put(tnode);
	} while (ipar != NULL);
	if (ipar == NULL) {
		fdt_dbg(" -> no parent found !\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}

	fdt_dbg("of_irq_parse_raw: ipar=%pOF, size=%d\n", ipar, intsize);

	if (out_irq->args_count != (int)intsize)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;

	/* Look for this #address-cells. We have to implement the old linux
	 * trick of looking for the parent here as some device-trees rely on it
	 */
	old = of_node_get(ipar);
	do {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		tmp = of_get_property(old, "#address-cells", NULL);
		tnode = of_get_parent(old);
		of_node_put(old);
		old = tnode;
	} while (old != NULL && tmp == NULL);
	of_node_put(old);
	old = NULL;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	addrsize = (tmp == NULL) ? 2 : be32_to_cpu(*tmp);

	fdt_dbg(" -> addrsize=%d\n", addrsize);

	/* Range check so that the temporary buffer doesn't overflow */
	if (WARN_ON(addrsize + intsize > (u32)MAX_PHANDLE_ARGS)) {
		rc = -EFAULT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}

	/* Precalculate the match array - this simplifies match loop */
	for (i = 0; i < (int)addrsize; i++)
		initial_match_array[i] = (addr != NULL) ? addr[i] : 0U;
	for (i = 0; i < (int)intsize; i++)
		initial_match_array[(int)addrsize + i] = cpu_to_be32(out_irq->args[i]);

	/* Now start the actual "proper" walk of the interrupt tree */
	while (ipar != NULL) {
		/*
		 * Now check if cursor is an interrupt-controller and
		 * if it is then we are done, unless there is an
		 * interrupt-map which takes precedence except on one
		 * of these broken platforms that want to parse
		 * interrupt-map themselves for $reason.
		 */
		bool intc = of_property_read_bool(ipar, "interrupt-controller");
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		imap = of_get_property(ipar, "interrupt-map", &imaplen);
#if 0
		if (intc &&
		    (!imap || of_device_compatible_match(ipar, of_irq_imap_abusers))) {
			fdt_dbg(" -> got it !\n");
			return 0;
		}
#else
		if (intc && (imap == NULL)) {
			fdt_dbg(" -> got it !\n");
			return 0;
		}
#endif
		/*
		 * interrupt-map parsing does not work without a reg
		 * property when #address-cells != 0
		 */
		if ((addrsize != 0U) && (addr == NULL)) {
			fdt_dbg(" -> no reg passed in when needed !\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto fail;
		}

		/* No interrupt map, check for an interrupt parent */
		if (imap == NULL) {
			fdt_dbg(" -> no map, getting parent\n");
			newpar = of_irq_find_parent(ipar);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto skiplevel;
		}
		imaplen /= (int)sizeof(u32);

		/* Look for a mask */
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		imask = of_get_property(ipar, "interrupt-map-mask", NULL);
		if (imask == NULL)
			imask = dummy_imask;

		/* Parse interrupt-map */
		match = 0;
		while (imaplen > ((int)addrsize + (int)intsize + 1) && (match == 0U)) {
			/* Compare specifiers */
			match = 1;
			for (i = 0; i < ((int)addrsize + (int)intsize); i++, imaplen--)
				match = ((uint32_t)match & ((((match_array[i] ^ *imap++) & imask[i]) == 0U) ? 1U : 0U));

			fdt_dbg(" -> match=%d (imaplen=%d)\n", match, imaplen);

			/* Get the interrupt parent */
			// if (of_irq_workarounds & OF_IMAP_NO_PHANDLE)
			// 	newpar = of_node_get(of_irq_dflt_pic);
			// else
				newpar = of_find_node_by_phandle(be32_to_cpup(imap));
			imap++;
			--imaplen;

			/* Check if not found */
			if (newpar == NULL) {
				fdt_dbg(" -> imap parent not found !\n");
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto fail;
			}

			if (!of_device_is_available(newpar))
				match = 0;

			/* Get #interrupt-cells and #address-cells of new
			 * parent
			 */
			if (of_property_read_u32(newpar, "#interrupt-cells",
						 &newintsize)) {
				fdt_dbg(" -> parent lacks #interrupt-cells!\n");
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto fail;
			}
			if (of_property_read_u32(newpar, "#address-cells",
						 &newaddrsize))
				newaddrsize = 0;

			fdt_dbg(" -> newintsize=%d, newaddrsize=%d\n",
			    newintsize, newaddrsize);

			/* Check for malformed properties */
			if (WARN_ON(newaddrsize + newintsize > (u32)MAX_PHANDLE_ARGS)
			    || (imaplen < (int)newaddrsize + (int)newintsize)) {
				rc = -EFAULT;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto fail;
			}

			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
			imap += newaddrsize + newintsize;
			imaplen -= (int)newaddrsize + (int)newintsize;

			fdt_dbg(" -> imaplen=%d\n", imaplen);
		}
		if (match == 0U) {
			if (intc) {
				/*
				 * The PASEMI Nemo is a known offender, so
				 * let's only warn for anyone else.
				 */
				// WARN(!IS_ENABLED(CONFIG_PPC_PASEMI),
				//      "%pOF interrupt-map failed, using interrupt-controller\n",
				//      ipar);
				return 0;
			}

			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto fail;
		}

		/*
		 * Successfully parsed an interrupt-map translation; copy new
		 * interrupt specifier into the out_irq structure
		 */
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		match_array = imap - newaddrsize - newintsize;
		for (i = 0; i < (int)newintsize; i++)
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
			out_irq->args[i] = be32_to_cpup(imap - newintsize + i);
		out_irq->args_count = (int)(intsize = newintsize);
		addrsize = newaddrsize;

		if (ipar == newpar) {
			fdt_dbg("%pOF interrupt-map entry to self\n", ipar);
			return 0;
		}

	skiplevel:
		/* Iterate again with new parent */
		out_irq->np = newpar;
		fdt_dbg(" -> new parent: %pOF\n", newpar);
		of_node_put(ipar);
		ipar = newpar;
		newpar = NULL;
	}
	rc = -ENOENT; /* No interrupt-map found */

 fail:
	of_node_put(ipar);
	of_node_put(newpar);

	return rc;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
int of_irq_parse_one(struct device_node *device, int index, struct of_phandle_args *out_irq)
{
	struct device_node *p;
	const __be32 *addr;
	u32 intsize;
	int i, res;

	fdt_dbg("of_irq_parse_one: dev=%pOF, index=%d\n", device, index);

	/* Get the reg property (if any) */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	addr = of_get_property(device, "reg", NULL);

	// /* Try the new-style interrupts-extended first */
	// res = of_parse_phandle_with_args(device, "interrupts-extended",
	// 				"#interrupt-cells", index, out_irq);
	// if (!res)
	// 	return of_irq_parse_raw(addr, out_irq);

	/* Look for the interrupt parent. */
	p = of_irq_find_parent(device);
	if (p == NULL)
		return -EINVAL;

	/* Get size of interrupt specifier */
	if (of_property_read_u32(p, "#interrupt-cells", &intsize)) {
		res = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	fdt_dbg(" parent=%pOF, intsize=%d\n", p, intsize);

	/* Copy intspec into irq structure */
	out_irq->np = p;
	out_irq->args_count = (int)intsize;
	for (i = 0; i < (int)intsize; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		res = of_property_read_u32_index(device, "interrupts",
						 (((u32)index * intsize) + (u32)i),
						 //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
						 out_irq->args + i);
		if (res)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
	}

	fdt_dbg(" intspec=%d\n", *out_irq->args);


	/* Check if there are any interrupt-map translations to process */
	res = of_irq_parse_raw(addr, out_irq);
 out:
	of_node_put(p);
	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int of_irq_get(struct device_node *dev, int index)
{
	int rc;
	struct of_phandle_args oirq;
	// struct irq_domain *domain;

	rc = of_irq_parse_one(dev, index, &oirq);
	if (rc) {
		osal_pr_err("dev=%s, index=%d, err:%d\n", dev->name, index, rc);
		return rc;
	}

	fdt_dbg("irq num:%d\n", oirq.args_count);

	for (int i = 0; i < oirq.args_count; i++) {
		fdt_dbg("id:%d, irq:%u\n", i, oirq.args[i]);
	}

	if (3 != oirq.args_count) {
		osal_pr_err("irq item count error: %dn", oirq.args_count);
		return -EINVAL;
	}

	return (int)oirq.args[1]; // dts: interrupts = <0x1 0x5 0x4>;

	// domain = irq_find_host(oirq.np);
	// if (!domain)
	// 	return -EPROBE_DEFER;

	// return irq_create_of_mapping(&oirq);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
struct resource *platform_get_resource(struct platform_device *dev,
				       unsigned int type, unsigned int num)
{
	u32 i;

	for (i = 0; i < dev->num_resources; i++) {
		struct resource *r = &dev->resource[i];

		if (type == resource_type(r) && (int)num-- == 0)
			return r;
	}
	return NULL;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int platform_get_irq_optional(struct platform_device *dev, unsigned int num)
{
	int ret;
	// struct resource *r;

	if (dev->dev.of_node != NULL) {
		ret = of_irq_get(dev->dev.of_node, (int)num);
		if (ret > 0 || ret == -EPROBE_DEFER)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
	}

	// r = platform_get_resource(dev, IORESOURCE_IRQ, num);
	// if (has_acpi_companion(&dev->dev)) {
	// 	if (r && r->flags & IORESOURCE_DISABLED) {
	// 		ret = acpi_irq_get(ACPI_HANDLE(&dev->dev), num, r);
	// 		if (ret)
	// 			goto out;
	// 	}
	// }

// TODO_gaoxu
	/*
	 * The resources may pass trigger flags to the irqs that need
	 * to be set up. It so happens that the trigger flags for
	 * IORESOURCE_BITS correspond 1-to-1 to the IRQF_TRIGGER*
	 * settings.
	 */
	// if (r && r->flags & IORESOURCE_BITS) {
	// 	struct irq_data *irqd;

	// 	irqd = irq_get_irq_data(r->start);
	// 	if (!irqd)
	// 		goto out_not_found;
	// 	irqd_set_trigger_type(irqd, r->flags & IORESOURCE_BITS);
	// }

	// if (r) {
	// 	ret = r->start;
	// 	fdt_dbg("get irq id:%d\n", ret);
	// 	goto out;
	// }

	// /*
	//  * For the index 0 interrupt, allow falling back to GpioInt
	//  * resources. While a device could have both Interrupt and GpioInt
	//  * resources, making this fallback ambiguous, in many common cases
	//  * the device will only expose one IRQ, and this fallback
	//  * allows a common code path across either kind of resource.
	//  */
	// if (num == 0 && has_acpi_companion(&dev->dev)) {
	// 	ret = acpi_dev_gpio_irq_get(ACPI_COMPANION(&dev->dev), num);
	// 	/* Our callers expect -ENXIO for missing IRQs. */
	// 	if (ret >= 0 || ret == -EPROBE_DEFER)
	// 		goto out;
	// }

// out_not_found:
	ret = -ENXIO;
out:
	// if (WARN((ret == 0), "0 is an invalid IRQ number\n"))
	// 	return -EINVAL;

	fdt_dbg("get irq id:%d\n", ret);
	ret += GIC_SPI_IRQ_MIN;
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int platform_get_irq(struct platform_device *dev, unsigned int num)
{
	int ret;

	ret = platform_get_irq_optional(dev, num);
#if 0
	if (ret < 0)
		return dev_err_probe(&dev->dev, ret,
				     "IRQ index %u not found\n", num);
#else
	if (ret < 0) {
		osal_pr_err("IRQ index %u not found\n", num);
		return ret;
	}
#endif

	return ret;
}


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
struct resource *platform_get_resource_byname(struct platform_device *dev,
					      unsigned int type,
					      const char *name)
{
	u32 i;

	for (i = 0; i < dev->num_resources; i++) {
		struct resource *r = &dev->resource[i];

		if (r->name == NULL)
			continue;

		if (type == resource_type(r) && (strcmp(r->name, name) == 0))
			return r;
	}
	return NULL;
}
