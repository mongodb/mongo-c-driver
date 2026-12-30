:man_page: mongoac_client_list_database_names

mongoac_client_list_database_names()
====================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client.h>

   mongoac_string_array_t mongoac_client_list_database_names(const mongoac_client_t *client,
                                                             mongoac_client_session_t *session,
                                                             const mongoac_list_databases_options_t *options,
                                                             mongoac_error_t *error);

.. important::

   This function is a :ref:`progress function <progress-functions>`.

Description
-----------

Gets the names of the databases present in the cluster via `Client::list_database_names() <https://docs.rs/mongodb/latest/mongodb/struct.Client.html#method.list_database_names>`_.

The returned :symbol:`mongoac_string_array_t` must be destroyed with :symbol:`mongoac_string_array_destroy()`.

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``client`` is null.
- Server-Side Error (server, rust): the server returned an error.
- Client-Side Error (rust): the requested operation failed.

.. seealso::

   | :symbol:`mongoac_client_list_database_names_async()`
   | :symbol:`mongoac_string_array_t`
