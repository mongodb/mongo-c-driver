:man_page: mongoac_collection_distinct_async

mongoac_collection_distinct_async()
===================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/collection.h>

   mongoac_future_t *mongoac_collection_distinct_async(const mongoac_collection_t *coll,
                                                       mongoac_client_session_t *session,
                                                       mongoac_string_view_t field_name,
                                                       mongoac_bson_view_t filter,
                                                       const mongoac_distinct_options_t *options);

Description
-----------

Async equivalent to :symbol:`mongoac_collection_distinct()`.

When ``coll`` is null, returns ``NULL``.

When ``field_name`` is null or invalid UTF-8, returns ``NULL``.

When ``filter`` is null or invalid BSON, returns ``NULL``.

The returned :symbol:`mongoac_future_t` must be destroyed with :symbol:`mongoac_future_destroy()`.

.. seealso::

   | :symbol:`mongoac_future_get_bson_array`
   | :symbol:`mongoac_bson_view_array_t`
