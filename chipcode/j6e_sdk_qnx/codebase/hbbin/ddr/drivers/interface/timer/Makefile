obj-y += i_timer_weak.o
ifndef CONFIG_FVP
obj-$(CONFIG_TIMER) += i_timer.o
obj-$(CONFIG_TIMER_SIGI) += sigi_timer.o

ifdef CONFIG_TIMER_SIGI
obj-$(CONFIG_R52) += v8r_timer.o
obj-$(CONFIG_A78) += v8a_timer.o
ifdef CONFIG_R52
#obj-$(CONFIG_R52) += v8r_timer.o
endif
endif
endif  # CONFIG_FVP
