# -*- coding: utf-8 -*-
# \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.

import re
from sphinx.directives.other import TocTree

## link config element from conf.py
def setup(app):
    app.add_config_value("toc_tree_remove_tags", [], "html")
    app.add_directive("toctree-filt", TocTreeWithFilter)

    return {
      'version': '1.0.0',
      'parallel_read_safe': True,
      'parallel_write_safe': True,
    }


## Toc Tree with possibility to filter/remove elements
#  If we set in conf.py
#    # add this extension
#    extensions.append( 'TocTreeWithFilter' )
#    # set the tags we want to filter out
#    toc_tree_remove_tags = ['Filter1', 'Filter2']
#
#  Usage:
#  .. toctree-filt::
#
#     :Filter1:File1
#     :Filter2:File2
#     :Filter3:File3
#
#  File3 will be part of the TOC but File1 and File2 will be filtered out because
#  we set the filter tags via toc_tree_remove_tags = ['Filter1', 'Filter2'] in conf.py file.
class TocTreeWithFilter(TocTree):

    # define pattern to filter out the tag enclosed by colons
    checkForTagPattern = re.compile("^\s*:(.+):(.+)$")

    # check if tag match the filter out list (print if tag does not match our filter list)
    # Remove tag from TOC entry line (we dont want to print the tag out)
    def filter_entries(self, f_AllTocElements):
        # TOC elements -- without tagged entries
        tocElements = []
        # get tags we want to filter out from conf.py
        filterTagList = self.state.document.settings.env.config.toc_tree_remove_tags

        for element in f_AllTocElements:
            # process TOC entry and separate tag and rest of the TOC entry
            m = self.checkForTagPattern.match(element)

            # we have a tag in front of the entry -- need to check further
            if m != None:
                # check if the separate tag matches an entry in our filterTagList
                if not m.groups()[0] in filterTagList:
                    # if we dont want to filter this tag out add TOC entry to our output elements list
                    tocElements.append(m.groups()[1])
            # new tag in front so we will add TOC entry to our output elements list
            else:
                tocElements.append(element)

        return tocElements

    # directive entry method
    def run(self):
        # Remove all TOC entries which match our tag filter list
        self.content = self.filter_entries(self.content)

        return super().run()
