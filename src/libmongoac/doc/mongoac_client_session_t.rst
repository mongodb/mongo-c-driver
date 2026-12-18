:man_page: mongoac_client_session_t

mongoac_client_session_t
========================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client_session-fwd.h>

   typedef struct mongoac_client_session_t mongoac_client_session_t;

   #include <mongoac/client_session.h>

Description
-----------

Represents a `mongodb::ClientSession <https://docs.rs/mongodb/latest/mongodb/struct.ClientSession.html>`_ and its associated :symbol:`mongoac_runtime_t`.

All operations executed with a given session are spawned and driven with the associated runtime.
The associated runtime may be obtained with :symbol:`mongoac_client_session_get_runtime()`.

.. important::

  A client session represents a set of *sequential* operations. Operations using the same session SHOULD NOT be executed
  concurrently. Each :symbol:`mongoac_future_t` representing an async operation associated with a given session must be
  :ref:`driven to completion <readiness>` before the next async operation associated with the same session is spawned.
  When two or more async operations associated with the same session are spawned concurrently, the behavior is
  unspecified.

Fields
------

The following fields are supported:

- `client <https://docs.rs/mongodb/latest/mongodb/struct.ClientSession.html#method.client>`_
- `cluster time <https://docs.rs/mongodb/latest/mongodb/struct.ClientSession.html#method.cluster_time>`_
- `id <https://docs.rs/mongodb/latest/mongodb/struct.ClientSession.html#method.id>`_
- `operation time <https://docs.rs/mongodb/latest/mongodb/struct.ClientSession.html#method.operation_time>`_
- `snapshot time <https://docs.rs/mongodb/latest/mongodb/struct.ClientSession.html#method.snapshot_time>`_

.. only:: html

  Functions
  ---------

  .. toctree::
    :titlesonly:
    :maxdepth: 1

    mongoac_client_session_destroy
    mongoac_client_session_clone

    mongoac_client_session_get_client
    mongoac_client_session_get_cluster_time
    mongoac_client_session_get_id
    mongoac_client_session_get_operation_time_as_document
    mongoac_client_session_get_runtime
    mongoac_client_session_get_runtime_address
    mongoac_client_session_get_snapshot_time_as_document

    mongoac_client_session_abort_transaction
    mongoac_client_session_abort_transaction_async
    mongoac_client_session_advance_cluster_time
    mongoac_client_session_advance_operation_time_document
    mongoac_client_session_commit_transaction
    mongoac_client_session_commit_transaction_async
    mongoac_client_session_start_transaction
    mongoac_client_session_start_transaction_async
