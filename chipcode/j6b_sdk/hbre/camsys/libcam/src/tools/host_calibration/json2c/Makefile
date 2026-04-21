#include  ${SRC_BUILD_DIR}/core/Makefile
ifeq (${BUILD_OUTPUT_PATH},)
export BUILD_OUTPUT_PATH=$(shell pwd)
endif

BIN_OBJECT = $(BUILD_OUTPUT_PATH)/j2cf
SRCS = $(wildcard *.c)

CC =
#CFLAGS += -static
LIBS += -lpthread

OBJS = $(addprefix ${BUILD_OUTPUT_PATH}/, $(SRCS:.c=.o))

.PHONY: all all_32 clean
all :$(BIN_OBJECT)
$(BIN_OBJECT): $(OBJS)
	@mkdir -p $(abspath $(dir $@))
	@echo CC $@
	@$(CC)gcc $(CFLAGS) $^ $(LDFLAGS) $(LIBS) -o $@
	rm -rf $(OBJS)

$(BUILD_OUTPUT_PATH)/%.o:%.c
	@mkdir -p $(abspath $(dir $@))
	@echo CC $@
	$(CC)gcc $(CFLAGS) $(INCS) -c $< $(LDFLAGS) $(LIBS) -o $@

clean:
	rm -rf $(BIN_OBJECT) $(OBJS)
