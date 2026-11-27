..
   Copyright (c) 2026 Yannik Ruefenacht.  All rights reserved.

   $COPYRIGHT$

   Additional copyrights may follow

   $HEADER$
   SPDX-License-Identifier: BSD-3-Clause-Open-MPI

.. _mpix_comm_create_stream_ordered:

MPIX_Comm_create_stream_ordered
===============================

.. include_body

:ref:`MPIX_Comm_create_stream_ordered` |mdash| Requests CUDA stream ordering
on a new communicator. Currently reports ``MPI_ERR_UNSUPPORTED_OPERATION``.

SYNTAX
------

C Syntax
^^^^^^^^

.. code-block:: c

   #include <mpi.h>
   #include <mpi-ext.h>

   int MPIX_Comm_create_stream_ordered(MPI_Comm parent, MPI_Comm *child);

INPUT PARAMETER
---------------

* ``parent`` is the parent intracommunicator (handle).

OUTPUT PARAMETER
----------------

* ``child`` points to storage for the child communicator handle.

DESCRIPTION
-----------

This :ref:`GPU extension <ompi-features-extension-gpu-label>` routine is
a collective constructor on ``parent``. Its intended operation is to
duplicate the parent communicator with its settings and add
CUDA stream ordering to the child.

ERRORS
------

On a valid call, the current implementation sets ``*child`` to
``MPI_COMM_NULL`` and invokes the error handler associated with
``parent`` with ``MPI_ERR_UNSUPPORTED_OPERATION``. If the handler
returns, the routine returns that error code.

.. include:: ./ERRORS.rst
