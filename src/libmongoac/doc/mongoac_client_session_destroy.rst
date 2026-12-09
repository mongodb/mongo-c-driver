:man_page: mongoac_client_session_destroy

mongoac_client_session_destroy()
================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client_session.h>

   void mongoac_client_session_destroy(mongoac_client_session_t *session);

Description
-----------

Destroy the given :symbol:`mongoac_client_session_t` and decrement its shared state's reference counter.

When ``session`` is null, does nothing.

.. important::

   When the shared state is deallocated, if there is an active transaction, it will be `aborted automatically <https://docs.rs/mongodb/latest/mongodb/struct.ClientSession.html#method.abort_transaction>`_ via a background task spawned with the associated runtime.
   The background task must be :ref:`driven to completion <progress-functions>` for the transaction to be aborted.
   Use :symbol:`mongoac_client_session_abort_transaction()` to avoid spawning the background task.
   Alternatively, use :symbol:`mongoac_client_shutdown()` to ensure a `clean shutdown <https://docs.rs/mongodb/latest/mongodb/struct.Client.html#clean-shutdown>`_.

.. note::

   The shared state is refcounted: it is deallocated only when its reference count is reduced to zero.

.. seealso::

   | :symbol:`mongoac_client_session_t`
   | :symbol:`mongoac_client_session_abort_transaction()`
   | :symbol:`mongoac_client_shutdown()`
