:man_page: mongoac_client_session_start_transaction_async

mongoac_client_session_start_transaction_async()
================================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client_session.h>

   mongoac_future_t *mongoac_client_session_start_transaction_async(mongoac_client_session_t *session,
                                                                    const mongoac_transaction_options_t *options);

Description
-----------

Async equivalent to :symbol:`mongoac_client_session_start_transaction()`.

When ``session`` is null, returns ``NULL``.

The returned :symbol:`mongoac_future_t` must be destroyed with :symbol:`mongoac_future_destroy()`.

.. seealso::

   | :symbol:`mongoac_client_session_start_transaction()`
   | :symbol:`mongoac_client_session_commit_transaction_async()`
   | :symbol:`mongoac_client_session_abort_transaction_async()`
