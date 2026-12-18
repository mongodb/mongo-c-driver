:man_page: mongoac_database_list_collection_names

mongoac_database_list_collection_names()
========================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/database.h>

   mongoac_string_array_t mongoac_database_list_collection_names(const mongoac_database_t *db,
                                                                 mongoac_client_session_t *session,
                                                                 const mongoac_list_collections_options_t *options,
                                                                 mongoac_error_t *error);

.. important::

   This function is a :ref:`progress function <progress-functions>`.

Description
-----------

Gets the names of the collections present in the database via `Database::list_collection_names() <https://docs.rs/mongodb/latest/mongodb/struct.Database.html#method.list_collection_names>`_.

The returned :symbol:`mongoac_string_array_t` must be destroyed with :symbol:`mongoac_string_array_destroy()`.

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``db`` is null.
- Server-Side Error (server, rust): the server returned an error.
- Client-Side Error (rust): the requested operation failed.

.. seealso::

   | :symbol:`mongoac_database_list_collection_names_async()`
   | :symbol:`mongoac_string_array_t`
