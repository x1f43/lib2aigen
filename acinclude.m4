#   AX_GCC_BUILTIN(BUILTIN)
#
#   Copyright (c) 2013 Gabriele Svelto <gabriele.svelto@gmail.com>
#
#   Copying and distribution of this file, with or without modification, are
#   permitted in any medium without royalty provided the copyright notice
#   and this notice are preserved.  This file is offered as-is, without any
#   warranty.

AC_DEFUN([AX_GCC_BUILTIN], [
    AS_VAR_PUSHDEF([ac_var], [ax_cv_have_$1])

    AC_CACHE_CHECK([for $1], [ac_var], [
        AC_LINK_IFELSE([AC_LANG_PROGRAM([], [
            m4_case([$1],
                [__builtin_assume_aligned], [$1("", 0)],
                [__builtin_bswap16], [$1(0)],
                [__builtin_bswap32], [$1(0)],
                [__builtin_bswap64], [$1(0)],
                [__builtin_choose_expr], [$1(0, 0, 0)],
                [__builtin___clear_cache], [$1("", "")],
                [__builtin_clrsb], [$1(0)],
                [__builtin_clrsbl], [$1(0)],
                [__builtin_clrsbll], [$1(0)],
                [__builtin_clz], [$1(0)],
                [__builtin_clzl], [$1(0)],
                [__builtin_clzll], [$1(0)],
                [__builtin_complex], [$1(0.0, 0.0)],
                [__builtin_constant_p], [$1(0)],
                [__builtin_ctz], [$1(0)],
                [__builtin_ctzl], [$1(0)],
                [__builtin_ctzll], [$1(0)],
                [__builtin_expect], [$1(0, 0)],
                [__builtin_ffs], [$1(0)],
                [__builtin_ffsl], [$1(0)],
                [__builtin_ffsll], [$1(0)],
                [__builtin_fpclassify], [$1(0, 1, 2, 3, 4, 0.0)],
                [__builtin_huge_val], [$1()],
                [__builtin_huge_valf], [$1()],
                [__builtin_huge_vall], [$1()],
                [__builtin_inf], [$1()],
                [__builtin_infd128], [$1()],
                [__builtin_infd32], [$1()],
                [__builtin_infd64], [$1()],
                [__builtin_inff], [$1()],
                [__builtin_infl], [$1()],
                [__builtin_isinf_sign], [$1(0.0)],
                [__builtin_nan], [$1("")],
                [__builtin_nand128], [$1("")],
                [__builtin_nand32], [$1("")],
                [__builtin_nand64], [$1("")],
                [__builtin_nanf], [$1("")],
                [__builtin_nanl], [$1("")],
                [__builtin_nans], [$1("")],
                [__builtin_nansf], [$1("")],
                [__builtin_nansl], [$1("")],
                [__builtin_object_size], [$1("", 0)],
                [__builtin_parity], [$1(0)],
                [__builtin_parityl], [$1(0)],
                [__builtin_parityll], [$1(0)],
                [__builtin_popcount], [$1(0)],
                [__builtin_popcountl], [$1(0)],
                [__builtin_popcountll], [$1(0)],
                [__builtin_powi], [$1(0, 0)],
                [__builtin_powif], [$1(0, 0)],
                [__builtin_powil], [$1(0, 0)],
                [__builtin_prefetch], [$1("")],
                [__builtin_trap], [$1()],
                [__builtin_types_compatible_p], [$1(int, int)],
                [__builtin_unreachable], [$1()],
                [m4_warn([syntax], [Unsupported built-in $1, the test may fail])
                 $1()]
            )
            ])],
            [AS_VAR_SET([ac_var], [yes])],
            [AS_VAR_SET([ac_var], [no])])
    ])

    AS_IF([test yes = AS_VAR_GET([ac_var])],
        [AC_DEFINE_UNQUOTED(AS_TR_CPP(HAVE_$1), 1,
            [Define to 1 if the system has the `$1' built-in function])], [])

    AS_VAR_POPDEF([ac_var])
])

AC_DEFUN([L2_ATTRIBUTE_PACKED],
	 [AC_CACHE_CHECK([if $CC supports __attribute__ ((packed))],
			  AS_TR_SH([l2_cv_attribute_packed]),
			  [AC_COMPILE_IFELSE([AC_LANG_SOURCE([struct l2pr {
    char a;
    int b;
    long c;
    void *d;
} __attribute__((packed));
    char assert@<:@(sizeof(struct l2pr) == sizeof(char) + sizeof(int) + sizeof(long) + sizeof(void*)) - 1@:>@;])],
					     [eval "AS_TR_SH([l2_cv_attribute_packed])='yes'"],
					     [eval "AS_TR_SH([l2_cv_attribute_packed])='no'"])])
	  AS_IF([eval test x$]AS_TR_SH([l2_cv_attribute_packed])[ = xyes],
		[AC_DEFINE(AS_TR_CPP([HAVE___ATTRIBUTE_____PACKED__]), 1,
			   [Define to 1 if the compiler supports __attribute__ ((packed))])], [])])

AC_DEFUN([L2_CHECK_CFLAGS_Q],
	 [AC_CACHE_VAL(AS_TR_SH([l2_cv_cflags_$1]),
		       [l2_swap_CFLAGS="$CFLAGS"
		       CFLAGS="$CFLAGS $1"
		       AC_LINK_IFELSE([AC_LANG_SOURCE([int
main(void)
{
    return 0;
}])],
				      [eval "AS_TR_SH([l2_cv_cflags_$1])='yes'"],
				      [eval "AS_TR_SH([l2_cv_cflags_$1])='no'"])
		       CFLAGS="$l2_swap_CFLAGS"])
	  AS_IF([eval test x$]AS_TR_SH([cc_cv_cflags_$1])[ = xyes], [$2], [$3])])

AC_DEFUN([L2_APPEND_CFLAGS],
	 [AC_CACHE_CHECK([if $CC supports $1 flag(s)],
			 AS_TR_SH([l2_cv_cflags_$1]),
			 L2_CHECK_CFLAGS_Q([$1]))
	  AS_IF([eval test x$]AS_TR_SH([l2_cv_cflags_$1])[ = xyes],
		[CFLAGS="$CFLAGS $1"; $2], [$3])])
