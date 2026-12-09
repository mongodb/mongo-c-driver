:man_page: mongoac_client_session_commit_transaction

mongoac_client_session_commit_transaction()
===========================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client_session.h>

   void mongoac_client_session_commit_transaction(mongoac_client_session_t *session,
                                                  mongoac_error_t *error);

.. important::

   This function is a :ref:`progress function <progress-functions>`.

Description
-----------

Commits the transaction that is currently active on the given ``session`` via `ClientSession::commit_transaction() <https://docs.rs/mongodb/latest/mongodb/struct.ClientSession.html#method.commit_transaction>`_.

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``session`` is null.
- Server-Side Error (server, rust): the server returned an error.
- Client-Side Error (rust): the requested operation failed.

.. seealso::

   | :symbol:`mongoac_client_session_commit_transaction_async()`
   | :symbol:`mongoac_client_session_start_transaction()`
   | :symbol:`mongoac_client_session_abort_transaction()`
