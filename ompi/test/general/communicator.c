/*
 * Copyright (c) 2026      Jeffrey M. Squyres.  All rights reserved.
 * Copyright (c) 2026      Yannik Ruefenacht.  All rights reserved.
 * $COPYRIGHT$
 *
 * Additional copyrights may follow
 *
 * $HEADER$
 * SPDX-License-Identifier: BSD-3-Clause-Open-MPI
 */

/*
 * Unit test for the ompi/communicator layer (comm.c, comm_init.c,
 * comm_cid.c, ...).  Exercises the public MPI communicator API and
 * internal GPU feature inheritance after MPI_Init. All operations are valid
 * for a size-1 (singleton) communicator, so no launcher is required.
 *
 * Note: the library is compiled with -DNDEBUG, so assert() is a no-op
 * here -- all verification must go through test_verify().
 */

#include "ompi_config.h"

#include <string.h>

#include "support.h"

#include "mpi.h"

#ifndef MPI_ABI
#include "ompi/communicator/communicator.h"
static void test_gpu_feature_inheritance(void);
#endif

#if !defined(MPI_ABI) && OMPI_BUILD_MPIEXT_GPU
#include "ompi/mpiext/gpu/c/mpiext_gpu_c.h"
#include "ompi/runtime/params.h"
static void test_gpu_constructors(void);
#endif

static void test_rank_size(void);
static void test_dup(void);
static void test_compare(void);
static void test_name(void);
static void test_group_roundtrip(void);
static void test_split(void);
static void test_split_type(void);
static void test_info(void);
static void test_attributes(void);
static void test_misc(void);

int main(int argc, char *argv[])
{
    test_init("ompi communicator");

    int rc = MPI_Init(&argc, &argv);
    test_verify("MPI_Init succeeds", MPI_SUCCESS == rc);

    test_rank_size();
    test_dup();
    test_compare();
    test_name();
    test_group_roundtrip();
    test_split();
    test_split_type();
    test_info();
    test_attributes();
    test_misc();
#ifndef MPI_ABI
    test_gpu_feature_inheritance();
#endif
#if !defined(MPI_ABI) && OMPI_BUILD_MPIEXT_GPU
    test_gpu_constructors();
#endif

    int r = test_finalize();
    MPI_Finalize();
    return r;
}

/* ------------------------------------------------------------------ */

static void test_rank_size(void)
{
    int rank = -1, size = -1;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    test_verify("WORLD rank is 0", 0 == rank);
    test_verify("WORLD size is 1", 1 == size);

    int srank = -1, ssize = -1;
    MPI_Comm_rank(MPI_COMM_SELF, &srank);
    MPI_Comm_size(MPI_COMM_SELF, &ssize);
    test_verify("SELF rank is 0", 0 == srank);
    test_verify("SELF size is 1", 1 == ssize);
}

/* ------------------------------------------------------------------ */

static void test_dup(void)
{
    MPI_Comm dup = MPI_COMM_NULL;
    int rc = MPI_Comm_dup(MPI_COMM_WORLD, &dup);
    test_verify("Comm_dup succeeds", MPI_SUCCESS == rc);
    test_verify("dup is not NULL", MPI_COMM_NULL != dup);
#ifndef MPI_ABI
    test_verify("ordinary Comm_dup has no GPU features",
                MPI_COMM_NULL != dup && 0 == dup->c_gpu_features);
#endif

    int size = -1;
    MPI_Comm_size(dup, &size);
    test_verify("dup has same size as WORLD", 1 == size);

    MPI_Comm dwi = MPI_COMM_NULL;
    rc = MPI_Comm_dup_with_info(MPI_COMM_WORLD, MPI_INFO_NULL, &dwi);
    test_verify("Comm_dup_with_info succeeds", MPI_SUCCESS == rc);
    test_verify("dup_with_info is not NULL", MPI_COMM_NULL != dwi);

    MPI_Comm_free(&dup);
    test_verify("free sets comm to NULL", MPI_COMM_NULL == dup);
    MPI_Comm_free(&dwi);
}

/* ------------------------------------------------------------------ */

static void test_compare(void)
{
    int result = -1;
    MPI_Comm_compare(MPI_COMM_WORLD, MPI_COMM_WORLD, &result);
    test_verify("WORLD vs WORLD is MPI_IDENT", MPI_IDENT == result);

    MPI_Comm dup = MPI_COMM_NULL;
    MPI_Comm_dup(MPI_COMM_WORLD, &dup);
    result = -1;
    MPI_Comm_compare(MPI_COMM_WORLD, dup, &result);
    test_verify("WORLD vs its dup is MPI_CONGRUENT", MPI_CONGRUENT == result);
    MPI_Comm_free(&dup);

    result = -1;
    MPI_Comm_compare(MPI_COMM_WORLD, MPI_COMM_SELF, &result);
    test_verify("WORLD vs SELF is not IDENT", MPI_IDENT != result);
}

/* ------------------------------------------------------------------ */

static void test_name(void)
{
    MPI_Comm dup = MPI_COMM_NULL;
    MPI_Comm_dup(MPI_COMM_WORLD, &dup);

    int rc = MPI_Comm_set_name(dup, "my_comm");
    test_verify("Comm_set_name succeeds", MPI_SUCCESS == rc);

    char name[MPI_MAX_OBJECT_NAME];
    int len = -1;
    memset(name, 0, sizeof(name));
    rc = MPI_Comm_get_name(dup, name, &len);
    test_verify("Comm_get_name succeeds", MPI_SUCCESS == rc);
    test_verify("retrieved name matches", 0 == strcmp(name, "my_comm"));
    test_verify("retrieved name length matches", (int) strlen("my_comm") == len);

    MPI_Comm_free(&dup);
}

/* ------------------------------------------------------------------ */

static void test_group_roundtrip(void)
{
    MPI_Group grp = MPI_GROUP_NULL;
    int rc = MPI_Comm_group(MPI_COMM_WORLD, &grp);
    test_verify("Comm_group succeeds", MPI_SUCCESS == rc);

    int gsize = -1, grank = -1;
    MPI_Group_size(grp, &gsize);
    MPI_Group_rank(grp, &grank);
    test_verify("group size matches comm size", 1 == gsize);
    test_verify("group rank matches comm rank", 0 == grank);

    /* Build a communicator back from the full group. */
    MPI_Comm newcomm = MPI_COMM_NULL;
    rc = MPI_Comm_create(MPI_COMM_WORLD, grp, &newcomm);
    test_verify("Comm_create from full group succeeds", MPI_SUCCESS == rc);
    test_verify("created comm is not NULL", MPI_COMM_NULL != newcomm);
    if (MPI_COMM_NULL != newcomm) {
        int ns = -1;
        MPI_Comm_size(newcomm, &ns);
        test_verify("created comm has expected size", 1 == ns);
        MPI_Comm_free(&newcomm);
    }

    MPI_Group_free(&grp);
}

/* ------------------------------------------------------------------ */

static void test_split(void)
{
    MPI_Comm sub = MPI_COMM_NULL;
    int rc = MPI_Comm_split(MPI_COMM_WORLD, 0, 0, &sub);
    test_verify("Comm_split succeeds", MPI_SUCCESS == rc);
    test_verify("split produced a communicator", MPI_COMM_NULL != sub);
    if (MPI_COMM_NULL != sub) {
        int s = -1;
        MPI_Comm_size(sub, &s);
        test_verify("split comm has size 1 (singleton)", 1 == s);
        MPI_Comm_free(&sub);
    }

    /* color = MPI_UNDEFINED must yield MPI_COMM_NULL */
    MPI_Comm none = (MPI_Comm) 0xdeadbeef;
    rc = MPI_Comm_split(MPI_COMM_WORLD, MPI_UNDEFINED, 0, &none);
    test_verify("split with MPI_UNDEFINED color succeeds", MPI_SUCCESS == rc);
    test_verify("split with MPI_UNDEFINED yields MPI_COMM_NULL", MPI_COMM_NULL == none);
}

/* ------------------------------------------------------------------ */

static void test_split_type(void)
{
    MPI_Comm shared = MPI_COMM_NULL;
    int rc = MPI_Comm_split_type(MPI_COMM_WORLD, MPI_COMM_TYPE_SHARED, 0,
                                 MPI_INFO_NULL, &shared);
    test_verify("Comm_split_type(SHARED) succeeds", MPI_SUCCESS == rc);
    if (MPI_COMM_NULL != shared) {
        int ssize = -1;
        MPI_Comm_size(shared, &ssize);
        test_verify("shared-split comm has size 1 (singleton)", 1 == ssize);
        MPI_Comm_free(&shared);
    }
}

/* ------------------------------------------------------------------ */

static void test_info(void)
{
    MPI_Comm dup = MPI_COMM_NULL;
    MPI_Comm_dup(MPI_COMM_WORLD, &dup);

    MPI_Info info = MPI_INFO_NULL;
    MPI_Info_create(&info);
    MPI_Info_set(info, "mpi_assert_no_any_tag", "true");

    int rc = MPI_Comm_set_info(dup, info);
    test_verify("Comm_set_info succeeds", MPI_SUCCESS == rc);

    MPI_Info got = MPI_INFO_NULL;
    rc = MPI_Comm_get_info(dup, &got);
    test_verify("Comm_get_info succeeds", MPI_SUCCESS == rc);
    test_verify("Comm_get_info returns an info object", MPI_INFO_NULL != got);
    if (MPI_INFO_NULL != got) {
        MPI_Info_free(&got);
    }

    MPI_Info_free(&info);
    MPI_Comm_free(&dup);
}

/* ------------------------------------------------------------------ */

static int delete_called = 0;

static int copy_fn(MPI_Comm comm, int keyval, void *extra, void *attr_in,
                   void *attr_out, int *flag)
{
    (void) comm; (void) keyval; (void) extra; (void) attr_in;
    *(void **) attr_out = attr_in;
    *flag = 1;
    return MPI_SUCCESS;
}

static int delete_fn(MPI_Comm comm, int keyval, void *attr, void *extra)
{
    (void) comm; (void) keyval; (void) attr; (void) extra;
    delete_called = 1;
    return MPI_SUCCESS;
}

/* Light exercise of communicator-attached attributes (the attribute
 * engine itself gets a dedicated test). */
static void test_attributes(void)
{
    int keyval = MPI_KEYVAL_INVALID;
    int rc = MPI_Comm_create_keyval(copy_fn, delete_fn, &keyval, NULL);
    test_verify("Comm_create_keyval succeeds", MPI_SUCCESS == rc);

    int val = 42;
    rc = MPI_Comm_set_attr(MPI_COMM_SELF, keyval, &val);
    test_verify("Comm_set_attr succeeds", MPI_SUCCESS == rc);

    void *got = NULL;
    int flag = 0;
    rc = MPI_Comm_get_attr(MPI_COMM_SELF, keyval, &got, &flag);
    test_verify("Comm_get_attr succeeds", MPI_SUCCESS == rc);
    test_verify("attr flag set", 1 == flag);
    test_verify("attr value round-trips", got == &val);

    delete_called = 0;
    rc = MPI_Comm_delete_attr(MPI_COMM_SELF, keyval);
    test_verify("Comm_delete_attr succeeds", MPI_SUCCESS == rc);
    test_verify("delete callback fired", 1 == delete_called);

    rc = MPI_Comm_free_keyval(&keyval);
    test_verify("Comm_free_keyval succeeds", MPI_SUCCESS == rc);
}

/* ------------------------------------------------------------------ */

static void test_misc(void)
{
    int flag = -1;
    MPI_Comm_test_inter(MPI_COMM_WORLD, &flag);
    test_verify("WORLD is not an inter-communicator", 0 == flag);

    MPI_Comm parent = (MPI_Comm) 0xdeadbeef;
    int rc = MPI_Comm_get_parent(&parent);
    test_verify("Comm_get_parent succeeds", MPI_SUCCESS == rc);
    test_verify("singleton has no parent (MPI_COMM_NULL)", MPI_COMM_NULL == parent);
}

#ifndef MPI_ABI
static void test_gpu_feature_inheritance(void)
{
    test_verify("WORLD has no GPU features", 0 == MPI_COMM_WORLD->c_gpu_features);
    test_verify("SELF has no GPU features", 0 == MPI_COMM_SELF->c_gpu_features);

    MPI_Comm parent = MPI_COMM_NULL, nccl = MPI_COMM_NULL, stream = MPI_COMM_NULL;
    MPI_Comm nvshmem = MPI_COMM_NULL;
    int dims[] = {1}, periods[] = {0};
    int rc = MPI_Cart_create(MPI_COMM_SELF, 1, dims, periods, 0, &parent);
    test_verify("create a Cartesian GPU feature parent", MPI_SUCCESS == rc);
    if (MPI_SUCCESS != rc) {
        return;
    }

    MPI_Info info = MPI_INFO_NULL;
    MPI_Info_create(&info);
    MPI_Info_set(info, "ompi_assert_lazy_barrier", "true");
    rc = MPI_Comm_set_info(parent, info);
    test_verify("set GPU feature parent info", MPI_SUCCESS == rc);
    MPI_Info_free(&info);

    int keyval = MPI_KEYVAL_INVALID, value = 42;
    MPI_Comm_create_keyval(copy_fn, delete_fn, &keyval, NULL);
    MPI_Comm_set_attr(parent, keyval, &value);
    MPI_Comm_set_errhandler(parent, MPI_ERRORS_RETURN);

    rc = ompi_comm_dup_with_gpu_feature(parent, OMPI_COMM_GPU_FEATURE_NCCL, &nccl);
    test_verify("derive NCCL feature communicator", MPI_SUCCESS == rc);
    if (MPI_SUCCESS == rc) {
        rc = ompi_comm_dup_with_gpu_feature(nccl, OMPI_COMM_GPU_FEATURE_STREAM_ORDERED, &stream);
        test_verify("derive stream-ordered NCCL feature communicator", MPI_SUCCESS == rc);
        rc = ompi_comm_dup_with_gpu_feature(nccl, OMPI_COMM_GPU_FEATURE_NVSHMEM, &nvshmem);
        test_verify("derive NVSHMEM NCCL feature communicator", MPI_SUCCESS == rc);
    }
    test_verify("Cartesian parent has no GPU features", 0 == parent->c_gpu_features);
    if (MPI_COMM_NULL != nccl) {
        test_verify("NCCL parent retains only NCCL",
                    OMPI_COMM_GPU_FEATURE_NCCL == nccl->c_gpu_features);
        MPI_Comm dup = MPI_COMM_NULL;
        rc = MPI_Comm_dup(nccl, &dup);
        test_verify("Comm_dup copies GPU features",
                    MPI_SUCCESS == rc && MPI_COMM_NULL != dup
                    && nccl->c_gpu_features == dup->c_gpu_features);
        if (MPI_COMM_NULL != dup) {
            MPI_Comm_free(&dup);
        }
        MPI_Request request = MPI_REQUEST_NULL;
        rc = MPI_Comm_idup(nccl, &dup, &request);
        if (MPI_SUCCESS == rc) {
            rc = MPI_Wait(&request, MPI_STATUS_IGNORE);
        }
        test_verify("Comm_idup copies GPU features",
                    MPI_SUCCESS == rc && MPI_COMM_NULL != dup
                    && nccl->c_gpu_features == dup->c_gpu_features);
        if (MPI_COMM_NULL != dup && MPI_SUCCESS == rc) {
            MPI_Comm_free(&dup);
        }
    }
    if (MPI_COMM_NULL != stream) {
        test_verify("stream child combines features", (OMPI_COMM_GPU_FEATURE_NCCL
                    | OMPI_COMM_GPU_FEATURE_STREAM_ORDERED) == stream->c_gpu_features);

        int topo = MPI_UNDEFINED;
        rc = MPI_Topo_test(stream, &topo);
        test_verify("stream child retains Cartesian topology",
                    MPI_SUCCESS == rc && MPI_CART == topo);

        MPI_Errhandler handler = MPI_ERRHANDLER_NULL;
        rc = MPI_Comm_get_errhandler(stream, &handler);
        test_verify("stream child retains parent error handler",
                    MPI_SUCCESS == rc && MPI_ERRORS_RETURN == handler);
        if (MPI_ERRHANDLER_NULL != handler) {
            MPI_Errhandler_free(&handler);
        }

        void *attr = NULL;
        int flag = 0;
        rc = MPI_Comm_get_attr(stream, keyval, &attr, &flag);
        test_verify("stream child retains parent attribute",
                    MPI_SUCCESS == rc && flag && &value == attr);

        test_verify("stream child applies inherited info",
                    OMPI_COMM_CHECK_ASSERT_LAZY_BARRIER(stream));
        MPI_Comm_free(&stream);
    }
    if (MPI_COMM_NULL != nvshmem) {
        test_verify("NVSHMEM child combines features", (OMPI_COMM_GPU_FEATURE_NCCL
                    | OMPI_COMM_GPU_FEATURE_NVSHMEM) == nvshmem->c_gpu_features);
        MPI_Comm_free(&nvshmem);
    }
    if (MPI_COMM_NULL != nccl) {
        MPI_Comm_free(&nccl);
    }
    MPI_Comm_free(&parent);
    MPI_Comm_free_keyval(&keyval);
}
#endif

#if !defined(MPI_ABI) && OMPI_BUILD_MPIEXT_GPU
static MPI_Comm gpu_error_comm;
static int gpu_error_code;

static void test_gpu_error_handler(MPI_Comm *comm, int *code, ...)
{
    gpu_error_comm = *comm;
    gpu_error_code = *code;
}

static void test_gpu_constructors(void)
{
    int (*const constructors[])(MPI_Comm, MPI_Comm *) = {
        MPIX_Comm_create_nccl, MPIX_Comm_create_nvshmem, MPIX_Comm_create_stream_ordered
    };
    MPI_Comm parent = MPI_COMM_NULL;
    int rc = MPI_Comm_dup(MPI_COMM_SELF, &parent);
    test_verify("duplicate parent for GPU extension errors", MPI_SUCCESS == rc);
    if (MPI_SUCCESS != rc) {
        return;
    }

    MPI_Errhandler handler = MPI_ERRHANDLER_NULL;
    rc = MPI_Comm_create_errhandler(test_gpu_error_handler, &handler);
    test_verify("create GPU extension error handler", MPI_SUCCESS == rc);
    if (MPI_SUCCESS != rc) {
        MPI_Comm_free(&parent);
        return;
    }
    rc = MPI_Comm_set_errhandler(parent, handler);
    test_verify("set GPU extension error handler", MPI_SUCCESS == rc);
    MPI_Errhandler_free(&handler);
    if (MPI_SUCCESS != rc) {
        MPI_Comm_free(&parent);
        return;
    }

    for (size_t i = 0; i < sizeof(constructors) / sizeof(constructors[0]); ++i) {
        MPI_Comm child = MPI_COMM_SELF;
        gpu_error_comm = MPI_COMM_NULL;
        gpu_error_code = MPI_SUCCESS;

        rc = constructors[i](parent, &child);
        test_verify("GPU constructor rejects unavailable feature",
                    MPI_ERR_UNSUPPORTED_OPERATION == rc);
        test_verify("GPU constructor clears output handle", MPI_COMM_NULL == child);
        test_verify("GPU constructor reports error to parent handler",
                    parent == gpu_error_comm && MPI_ERR_UNSUPPORTED_OPERATION == gpu_error_code);
        test_verify("GPU constructor leaves parent feature state clear",
                    0 == parent->c_gpu_features);
    }

    if (MPI_PARAM_CHECK) {
        gpu_error_comm = MPI_COMM_NULL;
        gpu_error_code = MPI_SUCCESS;
        rc = MPIX_Comm_create_nccl(parent, NULL);
        test_verify("GPU constructor rejects null output pointer", MPI_ERR_ARG == rc);
        test_verify("GPU constructor reports null output error to parent handler",
                    parent == gpu_error_comm && MPI_ERR_ARG == gpu_error_code);
    }

    MPI_Comm_free(&parent);
}
#endif
