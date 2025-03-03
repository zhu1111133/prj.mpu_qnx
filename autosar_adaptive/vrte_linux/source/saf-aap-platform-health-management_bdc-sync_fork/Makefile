# Minimal makefile for Sphinx documentation

# Sphinx options
SPHINXBUILD   = sphinx-build
SPHINXPROJ    = SampleProject
SOURCEDIR     = .
BUILDDIR      = _doc
SPHINXLOGFOLDER = html/_sphinx_reports
SPHINXLOG	  = _sphinx_warnings.log
SPHINXOPTS    = -j auto -w $(BUILDDIR)/$(SPHINXLOGFOLDER)/$(SPHINXLOG)

# Breathe options
#BREATHEBUILD  = breathe-apidoc

# Doxygen options
DOXYGENBUILD  = doxygen
DOXYGENFILE   = Doxyfile
DOXYGENLOG    = ./_doc/_doxygen_warnings.log
DOXYGENLOGCPY = $(BUILDDIR)/$(SPHINXLOGFOLDER)/_doxygen_warnings.log


# Put it first so that "make" without argument is like "make help".
help:
	@$(info clean         to deletes the output folders)
	@$(info html.sphinx   to only run sphinx-build -M html) 
	@$(SPHINXBUILD) -M help $(SOURCEDIR) $(BUILDDIR) $(SPHINXOPTS)

.PHONY: help Makefile

clean:
	rm -rf $(BUILDDIR)/doxy
	rm -rf $(BUILDDIR)/_breathe/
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
	mkdir -p $(BUILDDIR); \
	mkdir -p $(BUILDDIR)/$(SPHINXLOGFOLDER); \
	$(DOXYGENBUILD) $(DOXYGENFILE); \
	cp $(DOXYGENLOG) $(DOXYGENLOGCPY);

#	@$(BREATHEBUILD) -o "$(SOURCEDIR)/_breathe" -f -g class -m -p longitudinal_emergency "$(SOURCEDIR)/_doxygen/xml/"

	make $@.sphinx