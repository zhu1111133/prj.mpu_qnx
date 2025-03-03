#ifndef __LINUX_COMPAT_MISC_H__
#define __LINUX_COMPAT_MISC_H__

#define trace_printk(fmt, ...)

#define __ARG_PLACEHOLDER_1 0,
#define __take_second_arg(__ignored, val, ...) val

/*
 * The use of "&&" / "||" is limited in certain expressions.
 * The following enable to calculate "and" / "or" with macro expansion only.
 */
#define __and(x, y)			___and(x, y)
#define ___and(x, y)			____and(__ARG_PLACEHOLDER_##x, y)
#define ____and(arg1_or_junk, y)	__take_second_arg(arg1_or_junk y, 0)

#define __or(x, y)			___or(x, y)
#define ___or(x, y)			____or(__ARG_PLACEHOLDER_##x, y)
#define ____or(arg1_or_junk, y)		__take_second_arg(arg1_or_junk 1, y)


#define __is_defined(x)			___is_defined(x)
#define ___is_defined(val)		____is_defined(__ARG_PLACEHOLDER_##val)
#define ____is_defined(arg1_or_junk)	__take_second_arg(arg1_or_junk 1, 0)


#define IS_BUILTIN(option) __is_defined(option)


#define IS_MODULE(option) __is_defined(option##_MODULE)

#define IS_REACHABLE(option) __or(IS_BUILTIN(option), \
				__and(IS_MODULE(option), __is_defined(MODULE)))


#define IS_ENABLED(option) __or(IS_BUILTIN(option), IS_MODULE(option))

# ifndef likely
#  define likely(x)	(x)
# endif
# ifndef unlikely
#  define unlikely(x)	(x)
# endif

#define WRITE_ONCE(x, val)		({ x = (val); x; })
#define DIV_ROUND_UP(n,d) (((n) + (d) - 1) / (d))

#define DRM_DEV_ERROR(dev, fmt, ...)					\
	printf("*ERROR* " fmt, ##__VA_ARGS__)
#endif

static inline void panic(const char *fmt, ...)
{
	va_list args;
	va_start(args, fmt);

	printf("Panic: ");
	vprintf(fmt, args);
	printf("\n");

	va_end(args);

	abort();
}


#ifndef __packed
#define __packed __attribute__((packed))
#endif