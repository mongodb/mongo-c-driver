:man_page: mongoac_collection_aggregate

mongoac_collection_aggregate()
==============================

Synopsis
--------

.. code-block:: c

   #include <mongoac/collection.h>

   mongoac_cursor_t *mongoac_collection_aggregate(const mongoac_collection_t *collection,
                                                  mongoac_client_session_t *session,
                                                  mongoac_bson_view_array_t pipeline,
                                                  const mongoac_aggregate_options_t *options,
                                                  mongoac_error_t *error);

.. important::

   This function is a :ref:`progress function <progress-functions>`.

Description
-----------

Runs the given ``pipeline`` via `Collection::aggregate() <https://docs.rs/mongodb/latest/mongodb/struct.Collection.html#method.aggregate>`_.

The returned :symbol:`mongoac_cursor_t` must be destroyed with :symbol:`mongoac_cursor_destroy()`.

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``collection`` is null.
- Invalid Argument (mongoac): ``pipeline`` is null.
- Invalid Argument (mongoac): a document in ``pipeline`` is null or invalid BSON.
- Client-Side Error (bson): a document in ``pipeline`` could not be deserialized.
- Server-Side Error (server, rust): the server returned an error.
- Client-Side Error (rust): the requested operation failed.

.. seealso::

   | :symbol:`mongoac_collection_aggregate_async()`
   | :symbol:`mongoac_cursor_t`
