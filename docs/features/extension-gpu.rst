..
   Copyright (c) 2026 Yannik Ruefenacht.  All rights reserved.

   $COPYRIGHT$

   Additional copyrights may follow

   $HEADER$
   SPDX-License-Identifier: BSD-3-Clause-Open-MPI

.. _ompi-features-extension-gpu-label:

GPU communicator extension
==========================

.. important::

   The GPU features are currently unavailable. On a valid call, each
   constructor sets the output handle to ``MPI_COMM_NULL`` and invokes
   the parent communicator's error handler with
   ``MPI_ERR_UNSUPPORTED_OPERATION``. If the handler returns, the
   constructor returns that error code.

The ``gpu`` extension provides three collective constructors on
intracommunicators. Each is intended to duplicate the parent
communicator with its settings and enable one feature on the child.
The communicator implementation records feature requests as a set so
that a child can combine a new request with those inherited from its
parent.

* :ref:`MPIX_Comm_create_nccl` requests NCCL collectives.
* :ref:`MPIX_Comm_create_nvshmem` requests support for allocating MPI
  windows with NVSHMEM.
* :ref:`MPIX_Comm_create_stream_ordered` requests CUDA stream ordering.

When it is built
----------------

Open MPI builds the ``gpu`` extension by default, without requiring
CUDA, NCCL, or NVSHMEM. To omit it, use ``--disable-mpi-ext`` or
leave ``gpu`` out of an explicit ``--enable-mpi-ext=LIST``.

The constructors are available through the Open MPI C ABI only.
Include ``<mpi-ext.h>`` after ``<mpi.h>`` for the C declarations.
When the extension is built, ``<mpi-ext.h>`` defines
``OMPI_HAVE_MPI_EXT_GPU`` to ``1``, indicating that the entry points
are available.
