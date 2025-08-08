
LINK_TARGET = libaid
export CC := /usr/bin/cc
export AR := /usr/bin/gcc-ar-7
export RANLIB := /usr/bin/gcc-ranlib-7

# Find all folders and use them as a include path.
SOURCES := $(shell find -type f -name '*.c')
OBJECTS := $(SOURCES:.c=.o)

LDFLAGS=
CFLAGS=-fPIC
CFLAGS+=
export CFLAGS

C_INCLUDES := -I./include

REBUILDABLES = $(OBJECTS) $(LINK_TARGET).so $(LINK_TARGET).a

.PHONY: all static shared

#static linkage by default.
all : static shared
	@echo All done

static : $(OBJECTS)
	@echo [AR] $(LINK_TARGET).a 
	@$(AR) rcs $(LINK_TARGET).a  $(OBJECTS) 

shared : $(OBJECTS)
	@echo [LD] $(LINK_TARGET).so
	@$(CC) $(OBJECTS) $(LDFLAGS) -shared -lrt -o $(LINK_TARGET).so

%.o: %.c
	@echo [CC] $@
	@$(CC) $(CFLAGS) $(C_INCLUDES) -c -o $@ $<

clean :
	@rm -f $(REBUILDABLES)
	@echo Clean done

print-%:
	@echo $*=$($*)
