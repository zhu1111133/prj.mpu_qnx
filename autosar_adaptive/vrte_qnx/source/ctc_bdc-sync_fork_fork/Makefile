# Sphinx options
SPHINXBUILD   = sphinx-build
SOURCEDIR     = .
BUILDDIR      = _doc
SPHINXLOGFOLDER = html/_sphinx_reports
SPHINXLOG	  = _sphinx_warnings.log
SPHINXOPTS    = -w $(BUILDDIR)/$(SPHINXLOGFOLDER)/$(SPHINXLOG)

# Put it first so that "make" without argument is like "make help".
help:
	@$(info clean         to deletes the output folders)
	@$(info html.sphinx   to only run sphinx-build -M html) 
	@$(SPHINXBUILD) -M help $(SOURCEDIR) $(BUILDDIR) $(SPHINXOPTS)

.PHONY: help Makefile

clean:
	@$(SPHINXBUILD) -M clean $(SOURCEDIR) $(BUILDDIR) $(SPHINXOPTS)
	rm -rf $(BUILDDIR)

%.sphinx:
	mkdir -p $(BUILDDIR); \
	mkdir -p $(BUILDDIR)/$(SPHINXLOGFOLDER); \
	> $(BUILDDIR)/$(SPHINXLOG); \
	$(SPHINXBUILD) -M $* $(SOURCEDIR) $(BUILDDIR) $(SPHINXOPTS)

# Catch-all target: route all unknown targets to Sphinx using the new
# "make mode" option.
%: Makefile
	make $@.sphinx
