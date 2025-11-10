ifeq (${BUILD_OUTPUT_PATH},)
export BUILD_OUTPUT_PATH=$(shell pwd)
endif
CC = gcc
CFLAGS +=  -g -Wall
# Set lib files name and path
LDLIBS  += -lm

SRCS = $(wildcard *.c)
OBJS = $(addprefix ${BUILD_OUTPUT_PATH}/,$(SRCS:.c=.o))

EFUSEMAP_PARSE_TOOL = ${BUILD_OUTPUT_PATH}/efusemap_parse_tool

.PHONY: all clean

all:$(EFUSEMAP_PARSE_TOOL)

$(EFUSEMAP_PARSE_TOOL): $(OBJS)
	@mkdir -p $(abspath $(dir $@))
	@echo CC $@
	$(CC) $(CFLAGS) $(INCS) $^ $(LDFLAGS) $(LDLIBS) -o $@

$(OBJS): $(SRCS)

${BUILD_OUTPUT_PATH}/%.o:%.c
	@mkdir -p $(abspath $(dir $@))
	@echo CC $@
	@$(CC) $(CFLAGS) $(INCS) -c $< $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -f ${EFUSEMAP_PARSE_TOOL} $(OBJS)

