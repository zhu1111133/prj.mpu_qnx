.. _`Doxygen Guidelines`:
-------------------------
Doxygen guidelines
-------------------------

General info
***************

The ExM project uses *Doxygen* tool for source code documentation. Here we are no aiming to provide a comprehensive documentation for *Doxygen* as this can be found in the Doxygen Manual. Instead we are aiming this document as a short info about what is important for our project.

This project is aiming to implement software component specified by AUTOSAR, so everybody should be familiar with M2-7-1 rule and A2-7-* rules set from AUTOSAR_RS_CPP14Guidelines document.

Multi line (sometimes also called C style) comments shall not be used, i.e. the `/* ... */` construct. This decision has following consequences:

* Each documentation comment shall be started by 3 slashes sequence:

.. code:: c++

    /// I am documentation ;)

..

* If you need more than a single line for documentation, you need to use the following construct:

.. code:: c++

    /// I am the first line,
    /// I am the second line of the comment.
..



File documentation
**********************

The doxygen documentation shall be write in headers files only.

Header files should be documented using at least the following Doxygen Commands:

- @file --> Without this command Doxygen will treat this file as having no documentation inside (i.e. nothing will work)
- @brief --> Brief description of the module
- @copyright --> 
  
  - Year in which the work on the relevant file will be completed 

- In case of a revision the time period starting from the year of creation to the year of the last revision e.g. 2009 - 2017 (the US law actually requires the year of publication: however, this is unknown to the programmer).
- @author --> initial author of the file
  
  - adding her/his name an author irrevocably agrees that her/his name may be published, in particular by contribution as Open Source Software
  - Please note that the software may be amended by other authors without adding a notice regarding this to the original author's name. Thus, in an extreme case the name of the original author might appear in connection with software totally written by different persons.

- Please note that the above don't invalidate requirement that we should include standard Bosch/DENSO file header (i.e. the legal stuff)

Examples:

.. code:: c++

    ///=============================================================================
    /// C O P Y R I G H T
    ///-----------------------------------------------------------------------------
    /// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
    ///
    /// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
    /// distribution is an offensive act against international law and may be
    /// prosecuted under federal law. Its content is company confidential.
    ///=============================================================================
    ///
    /// @file   example_file.hpp
    /// @brief  example Doxygen documentation
    /// @copyright Robert Bosch GmbH 2022
    /// @author John Smith
    ///=============================================================================



    ///=============================================================================
    /// C O P Y R I G H T
    ///-----------------------------------------------------------------------------
    /// @copyright (c) 2022 by DENSO Corporation. All rights reserved.
    ///
    /// This file is property of DENSO Corporation. Any unauthorized copy, use or
    /// distribution is an offensive act against international law and may be
    /// prosecuted under federal law. Its content is company confidential.
    ///=============================================================================
    ///
    /// @file   example_file.hpp
    /// @brief  example Doxygen documentation
    /// @copyright DENSO Corporation 2022
    /// @author John Smith
    ///=============================================================================
..

.. warning:: 
    Source files are expected to not have Doxygen documentation inside, unless there is an reason for this.


Software unit
**********************

When documenting header files we need to follow AUTOSAR guidelines mentioned above. Apart of them the following apply:

- Class should have:
  - @brief --> Brief description.
  - @details --> Detail description. Please note that detail description is mandatory, but the "@details" command is optional. Doxygen will automatically assume it whenever brief description is followed by empty line and documentation text (see example).
- Function should have:
  - @param[in] --> Description of input parameters.
  - @param[out] --> Description of output parameters.
  - @return --> Description of return value.
  - Custom tags @min and @max shall be used whenever applicable to describe minimal and maximal expected values.
  - Custom tag @error shall be used to describe error handling.

Example:

.. code:: c++

    /// @brief Class that accelerate things.
    ///
    /// This class will help you accelerate anything you want.
    /// It's doing this by some spacial magic things.
    /// Essentially speaking this is all you will ever want...
    class accelerate_me
    {
    public:
        /// @param[in] speed Top speed in km/h up to what we need to accelerate
        /// @min 0 We will not try to accelerate in reverse direction
        /// @max 15 Safety team restricted us to 15 km/h, apparently above this bad things can happen
        /// @param[out] N.A.
        /// @return Returns 0 on success otherwise error number.
        /// @error 1 general error (e.g. there is no fuel)
        ///        2 speed > 15, but less than 30
        ///        3 speed >= 30, you will be reported!
        ///        4 speed < 0, as I said above we are not going back!
        int accelerate(int speed)
        {
..


Doxygen configuration file
*********************************

Project needs to ensure that the following custom commands will be defined here:
* @min
* @max
* @error

Example implementation could looks like this:

.. code::

    ALIASES = min="@par Minimum value:"  \
            max="@par Maximum value:"  \
            error="@par Error Handling:\n"
..

