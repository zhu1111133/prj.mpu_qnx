.. 
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Code -- Contribution
====================


(Code-) Documentation
---------------------

New source code must be understandable and documented with `Doxygen <https://www.doxygen.nl/index.html>`_. 
For diagrams (e.g. class/sequence/component/... diagram) we are using `PlantUML <https://plantuml.com/>`_.


Code Formatter
--------------

.. note::
   Clang Code beautifier was sufficiently considered and excluded due to missing features.

In the future we will run the code formatter on each commit, thus the developer does not need to format the code locally.
But until this is realized on our GIT server every developer is forced to use the formatter with the configuration file 
provided inside of our repository.


Uncrustify
~~~~~~~~~~

Diagnostic Team use a C++ code beautifier called Uncrustify To ensure that a consistent style is used throughout 
the project. This tool can be downloaded from `here <http://uncrustify.sourceforge.net/>`_.
A configuration file (``libs/core/src/uncrustify.cfg``) is provided within our Code-Repository. This file shall be used.


Ubuntu -- 20.04 or OSD6
^^^^^^^^^^^^^^^^^^^^^^^

Install Uncrustify on OSD or Ubuntu.

.. code-block:: bash

   sudo apt-get install uncrustify


Windows
^^^^^^^

Binary can be download from Uncrustify `website <https://sourceforge.net/projects/uncrustify/files/>`_.


Plugins For IDEs
~~~~~~~~~~~~~~~~


Visual Studio Code
^^^^^^^^^^^^^^^^^^

* Use Plugin -- https://marketplace.visualstudio.com/items?itemName=LaurentTreguier.uncrustify
* Configure the Plugin

.. image:: images/VSCode_Uncrustify_1.png
  :width: 400
  :alt: Alternative text

* Afterwards we can you can set the executable and select our configuration file from our Repository. 
  For Linux select the blue marked configuration section, for windows the red ones

.. image:: images/VSCode_Uncrustify_2.png
  :width: 400
  :alt: Alternative text

* The configuration will be made within a JSON file

.. image:: images/VSCode_Uncrustify_3.png
  :width: 400
  :alt: Alternative text

* The Code beautifier Plugin is now configured and can be used.


Coding Style Rules
------------------

Our entire source code must conform to the Autosar C++14 standards (AUTOSAR C++14, MISRA CPP 2008). 
Additionally, we are using CC/DA Coding Guideline (`Link <https://sourcecode.socialcoding.bosch.com/projects/CDF/repos/cdf/browse/release?at=release_1.9>`_).


Descriptive and Consistent Naming
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


Distinguish Private Object Data (see CC/DA Code `Guideline <https://sourcecode.socialcoding.bosch.com/projects/CDF/repos/cdf/browse/release?at=release_1.9>`_
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Name private data with a :code:`m_` prefix to distinguish it from public data.


Distinguish Function Parameters (see CC/DA Code `Guideline <https://sourcecode.socialcoding.bosch.com/projects/CDF/repos/cdf/browse/release?at=release_1.9>`_
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Name function parameters with an :code:`f_` prefix.

.. code-block:: c++
   :caption: MyClass.h

   class MyClass
   {
   public:
      //! My Class
      //!
      //! \param[in] f_Data -- give value
      MyClass( int32_t const f_Data )
         : m_Data{ f_Data }
      {
      }

      //! Getter for m_Data
      //!
      //! \return my Data
      int32_t getData() const
      {
         return m_Data;
      }

      private:
         const uint32_t           m_cData{ 0u };             //!< I'm a const unsigned integer
         int32_t                  m_Data{ 0 };               //!< I'm an integer
         int8_t*                  m_pDataField{ nullptr };   //!< I'm a pointer but we should use shared_ptr/unique_ptr
         std::shared_ptr<int16_t> m_spDataField{ nullptr };  //!< I'm a shared pointer
   };


Include Folder
~~~~~~~~~~~~~~

In a cpp file (Test.cpp) we order the includes as follows (see CC-DA NAMECPP.3.8: Layout of include directives):


* Header of this source file 
* A blank line
* Your project's .h files.
* A blank line
* Other libraries' .h files.
* A blank line
* C system headers (more precisely: headers in angle brackets with the .h extension), e.g., <unistd.h>, <stdlib.h> and C++ standard library headers (without file extension), e.g., <algorithm>, <cstddef>.
* A blank line


Here you can see an example file.

.. code-block:: c++
   :caption: Test.cpp
   
   #include "Test.h"

   // project headers
   #include <...>

   // 3rd library headers
   #include <...>

   // System and C/C++ standard library headers
   #include <...>


Old Code Parts -- Deprecated Code
---------------------------------

To mark methods or parts of an :code:`interface` as *deprecated* we use the
`C++ attribute: deprecated (since C++14)<https://en.cppreference.com/w/cpp/language/attributes/deprecated>`.

To help developers with migration, the replacement method should be specified in the comment if possible.

.. code-block:: c++
   :caption: Mark method as deprecated

   [[deprecated("Use isRequestInternal() instead.")]]
   bool bIsInternalRequest() const
   {
      return( mState == holds_request_internal );
   }
