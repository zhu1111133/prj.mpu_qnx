/*
 * This file is @generated automatically.
 * Do not modify anything in here by hand.
 *
 * Created from source file
 *   ../qnx/ptp/ptp_if.m
 * with
 *   makeobjops.awk
 *
 * See the source file for legal information
 */


#ifndef _ptp_if_h_
#define _ptp_if_h_

/** @brief Unique descriptor for the PTP_READ_TIME() method */
extern struct kobjop_desc ptp_read_time_desc;
/** @brief A function implementing the PTP_READ_TIME() method */
typedef int ptp_read_time_t(device_t dev, struct ptp_time *ptp_time);

static __inline int PTP_READ_TIME(device_t dev, struct ptp_time *ptp_time)
{
	kobjop_t _m;
	int rc;
	KOBJOPLOOKUP(((kobj_t)dev)->ops,ptp_read_time);
	rc = ((ptp_read_time_t *) _m)(dev, ptp_time);
	return (rc);
}

/** @brief Unique descriptor for the PTP_WRITE_TIME() method */
extern struct kobjop_desc ptp_write_time_desc;
/** @brief A function implementing the PTP_WRITE_TIME() method */
typedef int ptp_write_time_t(device_t dev, struct ptp_time *ptp_time);

static __inline int PTP_WRITE_TIME(device_t dev, struct ptp_time *ptp_time)
{
	kobjop_t _m;
	int rc;
	KOBJOPLOOKUP(((kobj_t)dev)->ops,ptp_write_time);
	rc = ((ptp_write_time_t *) _m)(dev, ptp_time);
	return (rc);
}

/** @brief Unique descriptor for the PTP_WRITE_COMP() method */
extern struct kobjop_desc ptp_write_comp_desc;
/** @brief A function implementing the PTP_WRITE_COMP() method */
typedef int ptp_write_comp_t(device_t dev, struct ptp_comp *comp);

static __inline int PTP_WRITE_COMP(device_t dev, struct ptp_comp *comp)
{
	kobjop_t _m;
	int rc;
	KOBJOPLOOKUP(((kobj_t)dev)->ops,ptp_write_comp);
	rc = ((ptp_write_comp_t *) _m)(dev, comp);
	return (rc);
}

/** @brief Unique descriptor for the PTP_READ_COMP() method */
extern struct kobjop_desc ptp_read_comp_desc;
/** @brief A function implementing the PTP_READ_COMP() method */
typedef int ptp_read_comp_t(device_t dev, struct ptp_comp *comp);

static __inline int PTP_READ_COMP(device_t dev, struct ptp_comp *comp)
{
	kobjop_t _m;
	int rc;
	KOBJOPLOOKUP(((kobj_t)dev)->ops,ptp_read_comp);
	rc = ((ptp_read_comp_t *) _m)(dev, comp);
	return (rc);
}

/** @brief Unique descriptor for the PTP_COMPARE_HDR() method */
extern struct kobjop_desc ptp_compare_hdr_desc;
/** @brief A function implementing the PTP_COMPARE_HDR() method */
typedef bool ptp_compare_hdr_t(device_t dev, struct ptp_uhdr *mod,
                               struct ptp_uhdr *drv);

static __inline bool PTP_COMPARE_HDR(device_t dev, struct ptp_uhdr *mod,
                                     struct ptp_uhdr *drv)
{
	kobjop_t _m;
	bool rc;
	KOBJOPLOOKUP(((kobj_t)dev)->ops,ptp_compare_hdr);
	rc = ((ptp_compare_hdr_t *) _m)(dev, mod, drv);
	return (rc);
}

#endif /* _ptp_if_h_ */
