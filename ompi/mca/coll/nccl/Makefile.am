# -*- makefile -*-
#
# Copyright (c) 2021 Mellanox Technologies. All rights reserved.
# Copyright (c) 2022 NVIDIA Corporation.  All rights reserved.
# $COPYRIGHT$
#
# Additional copyrights may follow
#
# $HEADER$
# SPDX-License-Identifier: BSD-3-Clause-Open-MPI
#

AM_CPPFLAGS = $(coll_nccl_CPPFLAGS)

coll_nccl_sources = coll_nccl_component.c

if MCA_BUILD_ompi_coll_nccl_DSO
component_noinst =
component_install = mca_coll_nccl.la
else
component_noinst = libmca_coll_nccl.la
component_install =
endif

mcacomponentdir = $(ompilibdir)
mcacomponent_LTLIBRARIES = $(component_install)
mca_coll_nccl_la_SOURCES = $(coll_nccl_sources)
mca_coll_nccl_la_LIBADD = $(top_builddir)/ompi/libopen_mpi.la $(coll_nccl_LIBS)
mca_coll_nccl_la_LDFLAGS = -module -avoid-version $(coll_nccl_LDFLAGS)

noinst_LTLIBRARIES = $(component_noinst)
libmca_coll_nccl_la_SOURCES = $(coll_nccl_sources)
libmca_coll_nccl_la_LIBADD = $(coll_nccl_LIBS)
libmca_coll_nccl_la_LDFLAGS = -module -avoid-version $(coll_nccl_LDFLAGS)
