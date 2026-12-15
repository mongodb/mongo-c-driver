:man_page: mongoac_client_bulk_write_move

mongoac_client_bulk_write_move()
================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client.h>

   mongoac_bulk_write_result_t *mongoac_client_bulk_write_move(const mongoac_client_t *client,
                                                               mongoac_client_session_t *session,
                                                               mongoac_write_model_t *const *models,
                                                               uintptr_t count,
                                                               const mongoac_bulk_write_options_t *options,
                                                               mongoac_error_t *error);

.. important::

   This function is a :ref:`progress function <progress-functions>`.

Description
-----------

Executes the provided list of write operations via `Client::bulk_write() <https://docs.rs/mongodb/latest/mongodb/struct.Client.html#method.bulk_write>`_ by taking ownership of the elements of ``models``.

.. important::

   This function unconditionally takes ownership of all non-null elements in ``models`` regardless of any errors which may occur.

.. caution::

   Accessing not-null elements in ``models`` after they are passed to this function is undefined behavior!

The returned :symbol:`mongoac_bulk_write_result_t` must be destroyed with :symbol:`mongoac_bulk_write_result_destroy()`.

Preconditions
-------------

The following preconditions must be satisfied:

- When ``models`` is not null:
   - ``models`` must point to a valid array of at least ``count`` elements.
   - All not-null elements must point to a unique :symbol:`mongoac_write_model_t`.
   - All not-null elements must be exclusively owned by the caller.

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``client`` is null.
- Invalid Argument (mongoac): ``models`` is null or ``count == 0``.
- Invalid Argument (mongoac): an element in ``models`` is null.
- Server-Side Error (server, rust): the server returned an error.
- Client-Side Error (rust): the requested operation failed.

.. seealso::

   | :symbol:`mongoac_client_bulk_write()`
   | :symbol:`mongoac_client_bulk_write_move_async()`
   | :symbol:`mongoac_bulk_write_result_t`
