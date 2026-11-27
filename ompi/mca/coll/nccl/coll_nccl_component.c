/* -*- Mode: C; c-basic-offset:4 ; indent-tabs-mode:nil -*- */
/*
 * Copyright (c) 2021 Mellanox Technologies. All rights reserved.
 * Copyright (c) 2022 NVIDIA Corporation. All rights reserved.
 * $COPYRIGHT$
 *
 * Additional copyrights may follow
 *
 * $HEADER$
 * SPDX-License-Identifier: BSD-3-Clause-Open-MPI
 */

#include "ompi_config.h"
#include "ompi/constants.h"
#include "ompi/mca/coll/coll.h"

static int mca_coll_nccl_init_query(bool enable_progress_threads __opal_attribute_unused__,
                                   bool enable_mpi_threads __opal_attribute_unused__)
{
    return OMPI_SUCCESS;
}

static mca_coll_base_module_t *
mca_coll_nccl_comm_query(struct ompi_communicator_t *comm __opal_attribute_unused__,
                        int *priority __opal_attribute_unused__)
{
    return NULL;
}

OMPI_DECLSPEC const mca_coll_base_component_3_0_0_t mca_coll_nccl_component = {
    .collm_version = {
        MCA_COLL_BASE_VERSION_3_0_0,
        .mca_component_name = "nccl",
        MCA_BASE_MAKE_VERSION(component, OMPI_MAJOR_VERSION, OMPI_MINOR_VERSION,
                              OMPI_RELEASE_VERSION),
    },
    .collm_data = {MCA_BASE_METADATA_PARAM_NONE},
    .collm_init_query = mca_coll_nccl_init_query,
    .collm_comm_query = mca_coll_nccl_comm_query,
};
MCA_BASE_COMPONENT_INIT(ompi, coll, nccl)
