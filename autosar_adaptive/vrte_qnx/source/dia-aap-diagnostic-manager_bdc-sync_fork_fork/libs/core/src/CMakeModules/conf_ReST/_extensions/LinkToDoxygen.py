# -*- coding: utf-8 -*-
# @copyright 2022 Robert Bosch GmbH. All rights reserved.
# @copyright 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
from docutils import nodes
import pathlib
import os
from sphinx.util import logging
logger = logging.getLogger(__name__)

## Setup this extension
#  register role name
def setup(app):
   # register role
   app.add_role("linkdoxygen", linktofile(app, "%s"))

   # get path to doxygen output directory
   # needed to compute relative path to create a html link
   app.add_config_value("doxygen_root_path_html", "", "html")

   return {
      'version': '1.0.0',
      'parallel_read_safe': True,
      'parallel_write_safe': True,
    }


## role
#
# \param[in] app
# \param[in] pattern
def linktofile(app, pattern):
    def role(name, rawtext, text, lineno, inliner, options={}, content=[]):
        app = inliner.document.settings.env.app

        # get doxygen output directory
        doxy_output_path = app.config["doxygen_root_path_html"]

        # get relative path of the source file to the root
        file_path_rel = os.path.relpath(
            inliner.document.attributes["source"], app.srcdir
        )

        # append relative path to output dir --> here we will create the html file from rst
        linkTo = pathlib.Path(str(app.outdir) + "/" + file_path_rel)

        logger.debug("Link from " + str(linkTo.parents[0]))
        logger.debug("Link to   " + str(doxy_output_path))

        file_path_rel_to_doxy = os.path.relpath(
            doxy_output_path, str(linkTo.parents[0])
        )
        logger.debug("Relative path: " + str(file_path_rel_to_doxy))

        doxy_path_rel = os.path.relpath(
            doxy_output_path, app.outdir + "/" + str(file_path_rel)
        )
        logger.debug("Parameter: " + text)

        # default link text can be overwritten by the user
        linkText = "Doxygen documentation"
        fileName = ""
        if "<" in text and ">" in text:
          parameterList = text.split("<")
          logger.debug("parameterList length == " + str(len(parameterList)))
          logger.debug("parameterList        == " + str(parameterList))
          if 2 == len(parameterList):
            linkText = parameterList[0] #.strip()
            fileName = parameterList[1].replace('>', '')
          elif 1 == len(parameterList):
            fileName = parameterList[0].replace('>', '')
          else:
            logger.error("Error in parameter " + text)
        else:
          logger.error("No link is given in " + text)
          logger.error("Usage: :linkdoxygen:`Text <your filename>`")

        url = str(file_path_rel_to_doxy) + "/" + pattern % (fileName,)
        logger.debug("linktofile-role:  name      == " + name)
        logger.debug("linktofile-role:  url       == " + url)
        logger.debug("linktofile-role:  link text == " + linkText)

        node = nodes.reference(rawtext, linkText, refuri=url, **options)

        return [node], []

    return role
