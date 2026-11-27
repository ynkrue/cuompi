# -*- shell-script -*-
#
# Copyright (c) 2004-2009 The Trustees of Indiana University.
#                         All rights reserved.
# Copyright (c) 2012-2015 Cisco Systems, Inc.  All rights reserved.
# Copyright (c) 2026      Yannik Ruefenacht.  All rights reserved.
# $COPYRIGHT$
#
# Additional copyrights may follow
#
# $HEADER$
# SPDX-License-Identifier: BSD-3-Clause-Open-MPI
#

# OMPI_MPIEXT_gpu_CONFIG([action-if-found], [action-if-not-found])
AC_DEFUN([OMPI_MPIEXT_gpu_CONFIG], [
    AC_CONFIG_FILES([ompi/mpiext/gpu/Makefile
                     ompi/mpiext/gpu/c/Makefile])

    # The C bindings can build without GPU support.
    $1
])

# The uninstalled communicator test includes the component header directly.
AC_DEFUN([OMPI_MPIEXT_gpu_POST_CONFIG], [
    AC_DEFINE_UNQUOTED([OMPI_BUILD_MPIEXT_GPU], [$1], [Whether the GPU MPI extension is built])
])
