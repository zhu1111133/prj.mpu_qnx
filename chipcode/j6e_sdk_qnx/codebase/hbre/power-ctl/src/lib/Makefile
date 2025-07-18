LIST=CPU
ifndef QRECURSE
QRECURSE=recurse.mk
EXCLUDE_OBJS=hb_pwr_cb.o hb_pwr_service.o
ifdef QCONFIG
QRDIR=$(dir $(QCONFIG))
endif
endif
include $(QRDIR)$(QRECURSE)
