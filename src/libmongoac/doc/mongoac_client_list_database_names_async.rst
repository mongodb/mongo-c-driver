:man_page: mongoac_client_list_database_names_async

mongoac_client_list_database_names_async()
==========================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client.h>

   mongoac_future_t *mongoac_client_list_database_names_async(const mongoac_client_t *client,
                                                              mongoac_client_session_t *session,
                                                              const mongoac_list_databases_options_t *options);

Description
-----------

Async equivalent to :symbol:`mongoac_client_list_database_names()`.

When ``client`` is null, returns ``NULL``.

The returned :symbol:`mongoac_future_t` must be destroyed with :symbol:`mongoac_future_destroy()`.

.. seealso::

   | :symbol:`mongoac_future_get_string_array`
   | :symbol:`mongoac_string_view_array_t`
