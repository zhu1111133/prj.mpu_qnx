// REFWRAP.h
//

#ifndef INCLUDED_PRLGCC_REFWRAP_H
#define INCLUDED_PRLGCC_REFWRAP_H

#include <bits/prlgcc_c++config.h>

#if defined (__PRL_GLIBCXX__)

#  if (__PRL_GLIBCXX__ == 9)

#    include <bits/9.1/refwrap.h>

#  elif (__PRL_GLIBCXX__ == 10) || (__PRL_GLIBCXX__ == 11)

#    include <bits/10.1/refwrap.h>

#  else

#    include_next <bits/refwrap.h>

#  endif

#else

#  include_next <bits/refwrap.h>

#endif

#endif
