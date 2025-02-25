
define mainbuild

.PHONY: all
all: CREATE_DIR $${OUTDIR}/$${TARGET}

$$(COBJS): 
	echo $$@
	echo $N
	$$(foreach n, $$@, mkdir -p $$(dir $$(n)))
	$${CC} -c $$(patsubst $${OBJDIR}/%.o, ./src/%.c, $$@) $${INCS} -o $$@ $${CFLAGS}

$$(CPPOBJS): 
	echo "CPPOBJS ="$$@
	echo $$N
	$$(foreach n, $$@, mkdir -p $$(dir $$(n)))
	$${CXX} -c $$(patsubst $${OBJDIR}/%.o, ./src/%.cpp, $$@) $${INCS} -o $$@ $${CXXFLAGS}

$${OUTDIR}/$${TARGET}: $${COBJS} $${CPPOBJS}
	$${CXX} -o $$@ $$^ $${LIBS}

clean:
	rm -rf ${OBJDIR}
	rm -rf ${OUTDIR}

CREATE_DIR:
	echo "CROSS_COMPILE ="$${CROSS_COMPILE}
	echo "CC ="$${CC}
	echo "CXX ="$${CXX}
	echo "CFLAGS ="$${CFLAGS}
	echo "CXXFLAGS ="$${CXXFLAGS}
	echo "LIBS ="$${LIBS}
	echo "INCS ="$${INCS}
	echo "COBJS ="$${COBJS}
	echo "CPPOBJS ="$${CPPOBJS}
	-mkdir -p $$(OBJDIR)
	-mkdir -p $$(OUTDIR)

endef


