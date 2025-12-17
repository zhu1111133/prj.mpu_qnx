    template<typename _Res, typename _T1 _GLIBCXX_NOEXCEPT_PARM>
      struct _Reference_wrapper_base<_Res(_T1) _GLIBCXX_NOEXCEPT_QUAL>
      : unary_function<_T1, _Res>
      { };
