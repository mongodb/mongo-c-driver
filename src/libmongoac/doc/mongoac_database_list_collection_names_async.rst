:man_page: mongoac_database_list_collection_names_async

mongoac_database_list_collection_names_async()
==============================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/database.h>

   mongoac_future_t *mongoac_database_list_collection_names_async(const mongoac_database_t *db,
                                                                  mongoac_client_session_t *session,
                                                                  const mongoac_list_collections_options_t *options);

Description
-----------

Async equivalent to :symbol:`mongoac_database_list_collection_names()`.

When ``db`` is null, returns ``NULL``.

The returned :symbol:`mongoac_future_t` must be destroyed with :symbol:`mongoac_future_destroy()`.

.. seealso::

   | :symbol:`mongoac_future_get_string_array`
   | :symbol:`mongoac_string_view_array_t`
