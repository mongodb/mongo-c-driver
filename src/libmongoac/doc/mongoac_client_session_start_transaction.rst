:man_page: mongoac_client_session_start_transaction

mongoac_client_session_start_transaction()
==========================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client_session.h>

   void mongoac_client_session_start_transaction(mongoac_client_session_t *session,
                                                 const mongoac_transaction_options_t *options,
                                                 mongoac_error_t *error);

.. important::

   This function is a :ref:`progress function <progress-functions>`.

Description
-----------

Starts a new transaction on the given ``session`` via `ClientSession::start_transaction() <https://docs.rs/mongodb/latest/mongodb/struct.ClientSession.html#method.start_transaction>`_.

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``session`` is null.
- Client-Side Error (rust): the requested operation failed.

.. seealso::

   | :symbol:`mongoac_client_session_start_transaction_async()`
   | :symbol:`mongoac_client_session_commit_transaction()`
   | :symbol:`mongoac_client_session_abort_transaction()`
