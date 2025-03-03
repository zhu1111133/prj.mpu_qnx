-include ./version.mk

ifeq (${BUILD_OUTPUT_PATH},)
export BUILD_OUTPUT_PATH=$(shell pwd)
endif

TARGET = $(notdir $(shell pwd))
TARGET_INS = scripts ../../cfg

ifneq (${version},)
upv = $(TARGET)
endif

LIBHBPLAYER_EN = y

include ../Makefile
