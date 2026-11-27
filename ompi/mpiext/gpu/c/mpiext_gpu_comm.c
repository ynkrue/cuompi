/*
 * Copyright (c) 2010-2012 Oak Ridge National Labs.  All rights reserved.
 * Copyright (c) 2013-2018 The University of Tennessee and The University
 *                         of Tennessee Research Foundation.  All rights
 *                         reserved.
 * Copyright (c) 2026      Jeffrey M. Squyres.  All rights reserved.
 * Copyright (c) 2026      Yannik Ruefenacht.  All rights reserved.
 * $COPYRIGHT$
 *
 * Additional copyrights may follow
 *
 * $HEADER$
 * SPDX-License-Identifier: BSD-3-Clause-Open-MPI
 */
#include "ompi_config.h"

#include "ompi/communicator/communicator.h"
#include "ompi/errhandler/errhandler.h"
#include "ompi/mpiext/gpu/c/mpiext_gpu_c.h"
#include "ompi/runtime/params.h"

#if OMPI_BUILD_MPI_PROFILING
#if OPAL_HAVE_WEAK_ALIASES
#pragma weak MPIX_Comm_create_nccl = PMPIX_Comm_create_nccl
#pragma weak MPIX_Comm_create_nvshmem = PMPIX_Comm_create_nvshmem
#pragma weak MPIX_Comm_create_stream_ordered = PMPIX_Comm_create_stream_ordered
#endif
#define MPIX_Comm_create_nccl PMPIX_Comm_create_nccl
#define MPIX_Comm_create_nvshmem PMPIX_Comm_create_nvshmem
#define MPIX_Comm_create_stream_ordered PMPIX_Comm_create_stream_ordered
#endif

static int ompi_mpiext_gpu_comm_unavailable(MPI_Comm parent, MPI_Comm *child, const char *name)
{
    if (MPI_PARAM_CHECK) {
        // The initial error handler can return. Stop before inspecting the parent.
        if (OPAL_UNLIKELY(0 == ompi_instance_count)) {
            return OMPI_ERRHANDLER_NOHANDLE_INVOKE(MPI_ERR_ARG, name);
        }
        if (ompi_comm_invalid(parent)) {
            return OMPI_ERRHANDLER_NOHANDLE_INVOKE(MPI_ERR_COMM, name);
        }
        if (OMPI_COMM_IS_INTER(parent)) {
            return OMPI_ERRHANDLER_INVOKE(parent, MPI_ERR_COMM, name);
        }
        if (NULL == child) {
            return OMPI_ERRHANDLER_INVOKE(parent, MPI_ERR_ARG, name);
        }
    }

    *child = MPI_COMM_NULL;
    return OMPI_ERRHANDLER_INVOKE(parent, MPI_ERR_UNSUPPORTED_OPERATION, name);
}

int MPIX_Comm_create_nccl(MPI_Comm parent, MPI_Comm *child)
{
    return ompi_mpiext_gpu_comm_unavailable(parent, child, "MPIX_Comm_create_nccl");
}

int MPIX_Comm_create_nvshmem(MPI_Comm parent, MPI_Comm *child)
{
    return ompi_mpiext_gpu_comm_unavailable(parent, child, "MPIX_Comm_create_nvshmem");
}

int MPIX_Comm_create_stream_ordered(MPI_Comm parent, MPI_Comm *child)
{
    return ompi_mpiext_gpu_comm_unavailable(parent, child, "MPIX_Comm_create_stream_ordered");
}

#if OMPI_BUILD_MPI_PROFILING && !OPAL_HAVE_WEAK_ALIASES
#undef MPIX_Comm_create_nccl
#undef MPIX_Comm_create_nvshmem
#undef MPIX_Comm_create_stream_ordered

__opal_attribute_weak__ int MPIX_Comm_create_nccl(MPI_Comm parent, MPI_Comm *child)
{
    return PMPIX_Comm_create_nccl(parent, child);
}

__opal_attribute_weak__ int MPIX_Comm_create_nvshmem(MPI_Comm parent, MPI_Comm *child)
{
    return PMPIX_Comm_create_nvshmem(parent, child);
}

__opal_attribute_weak__ int MPIX_Comm_create_stream_ordered(MPI_Comm parent, MPI_Comm *child)
{
    return PMPIX_Comm_create_stream_ordered(parent, child);
}
#endif
