/*
 * Copyright (c) 2010-2012 Oak Ridge National Labs.  All rights reserved.
 * Copyright (c) 2010-2023 The University of Tennessee and the University
 *                         of Tennessee research Foundation.  All rights
 *                         reserved.
 * Copyright (c) 2026      Yannik Ruefenacht.  All rights reserved.
 * $COPYRIGHT$
 *
 * Additional copyrights may follow
 *
 * $HEADER$
 * SPDX-License-Identifier: BSD-3-Clause-Open-MPI
 */

OMPI_DECLSPEC int MPIX_Comm_create_nccl(MPI_Comm parent, MPI_Comm *child);
OMPI_DECLSPEC int MPIX_Comm_create_nvshmem(MPI_Comm parent, MPI_Comm *child);
OMPI_DECLSPEC int MPIX_Comm_create_stream_ordered(MPI_Comm parent, MPI_Comm *child);

OMPI_DECLSPEC int PMPIX_Comm_create_nccl(MPI_Comm parent, MPI_Comm *child);
OMPI_DECLSPEC int PMPIX_Comm_create_nvshmem(MPI_Comm parent, MPI_Comm *child);
OMPI_DECLSPEC int PMPIX_Comm_create_stream_ordered(MPI_Comm parent, MPI_Comm *child);
