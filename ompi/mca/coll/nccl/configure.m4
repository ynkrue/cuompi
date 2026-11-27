# -*- shell-script -*-
#
# Copyright (c) 2021      Mellanox Technologies. All rights reserved.
# Copyright (c) 2015      Research Organization for Information Science
#                         and Technology (RIST). All rights reserved.
# Copyright (c) 2022      Amazon.com, Inc. or its affiliates.  All Rights reserved.
# $COPYRIGHT$
#
# Additional copyrights may follow
#
# $HEADER$
# SPDX-License-Identifier: BSD-3-Clause-Open-MPI
#

AC_DEFUN([MCA_ompi_coll_nccl_CONFIG], [
    AC_CONFIG_FILES([ompi/mca/coll/nccl/Makefile])
    AC_ARG_WITH([nccl],
                [AS_HELP_STRING([--with-nccl(=DIR)],
                                [Build the NCCL collective component (requires CUDA support)])])

    coll_nccl_SUMMARY="no"
    AS_IF([test -n "$with_nccl" && test "$with_nccl" != "no"],
          [AS_CASE([" $MCA_opal_accelerator_STATIC_COMPONENTS $MCA_opal_accelerator_DSO_COMPONENTS "],
                   [*" cuda "*], [],
                   [AC_MSG_ERROR([NCCL support requires the Open MPI CUDA accelerator component])])

           OPAL_VAR_SCOPE_PUSH([coll_nccl_save_CPPFLAGS coll_nccl_save_LDFLAGS coll_nccl_save_LIBS coll_nccl_save_pkg_config])
           coll_nccl_save_CPPFLAGS="$CPPFLAGS"
           coll_nccl_save_LDFLAGS="$LDFLAGS"
           coll_nccl_save_LIBS="$LIBS"
           coll_nccl_save_pkg_config="$nccl_USE_PKG_CONFIG"

           # A relocated NCCL installation can ship a .pc file with its original prefix.
           AS_IF([test "$with_nccl" != "yes"], [nccl_USE_PKG_CONFIG=0])

           CPPFLAGS="$accelerator_cuda_CPPFLAGS $CPPFLAGS"
           LDFLAGS="$accelerator_cuda_LDFLAGS $LDFLAGS"
           LIBS="$accelerator_cuda_LIBS $LIBS"
           OAC_CHECK_PACKAGE([nccl], [coll_nccl], [nccl.h], [nccl], [ncclGetUniqueId],
                             [],
                             [AC_MSG_ERROR([NCCL support requested but the header or library check failed])])

           CPPFLAGS="$coll_nccl_save_CPPFLAGS"
           LDFLAGS="$coll_nccl_save_LDFLAGS"
           LIBS="$coll_nccl_save_LIBS"
           nccl_USE_PKG_CONFIG="$coll_nccl_save_pkg_config"
           OPAL_VAR_SCOPE_POP

           OPAL_FLAGS_APPEND_UNIQ([coll_nccl_CPPFLAGS], [$accelerator_cuda_CPPFLAGS])
           OPAL_FLAGS_APPEND_UNIQ([coll_nccl_LDFLAGS], [$accelerator_cuda_LDFLAGS])
           OPAL_FLAGS_APPEND_UNIQ([coll_nccl_LIBS], [$accelerator_cuda_LIBS])
           $1],
          [$2])

    OPAL_SUMMARY_ADD([Miscellaneous], [NCCL], [], [$coll_nccl_SUMMARY])
    AC_SUBST([coll_nccl_CPPFLAGS])
    AC_SUBST([coll_nccl_LDFLAGS])
    AC_SUBST([coll_nccl_LIBS])
])dnl
