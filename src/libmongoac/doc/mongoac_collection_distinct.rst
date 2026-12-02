:man_page: mongoac_collection_distinct

mongoac_collection_distinct()
=============================

Synopsis
--------

.. code-block:: c

   #include <mongoac/collection.h>

   mongoac_bson_array_t mongoac_collection_distinct(const mongoac_collection_t *coll,
                                                    mongoac_client_session_t *session,
                                                    mongoac_string_view_t field_name,
                                                    mongoac_bson_view_t filter,
                                                    const mongoac_distinct_options_t *options,
                                                    mongoac_error_t *error);

.. important::

   This function is a :ref:`progress function <progress-functions>`.

Description
-----------

Finds the distinct values of the field specified by ``field_name`` among documents matching the given ``filter`` via `Collection::distinct() <https://docs.rs/mongodb/latest/mongodb/struct.Collection.html#method.distinct>`_.

Each element of the returned :symbol:`mongoac_bson_array_t` is a BSON document of the form ``{"v": <value>}``.

The returned :symbol:`mongoac_bson_array_t` must be destroyed with :symbol:`mongoac_bson_array_destroy()`.

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``coll`` is null.
- Invalid Argument (mongoac): ``field_name`` is null or invalid UTF-8.
- Invalid Argument (mongoac): ``filter`` is null or invalid BSON.
- Client-Side Error (bson): ``filter`` could not be deserialized.
- Client-Side Error (bson): ``<value>`` could not be serialized.
- Server-Side Error (server, rust): the server returned an error.
- Client-Side Error (rust): the requested operation failed.

.. seealso::

   | :symbol:`mongoac_collection_distinct_async()`
   | :symbol:`mongoac_bson_array_t`
   | :symbol:`mongoac_bson_t`
