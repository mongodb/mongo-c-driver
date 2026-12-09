:man_page: mongoac_client_warm_connection_pool_async

mongoac_client_warm_connection_pool_async()
===========================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client.h>

   mongoac_future_t *mongoac_client_warm_connection_pool_async(const mongoac_client_t *client);

Description
-----------

Async equivalent to :symbol:`mongoac_client_warm_connection_pool()`.

When ``client`` is null, returns ``NULL``.

The returned :symbol:`mongoac_future_t` must be destroyed with :symbol:`mongoac_future_destroy()`.
