:man_page: mongoac_client_warm_connection_pool

mongoac_client_warm_connection_pool()
=====================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client.h>

   void mongoac_client_warm_connection_pool(const mongoac_client_t *client);

.. important::

   This function is a :ref:`progress function <progress-functions>`.

Description
-----------

Add connections to the connection pool up to "minPoolSize" via `Client::warm_connection_pool() <https://docs.rs/mongodb/latest/mongodb/struct.Client.html#method.warm_connection_pool>`_.

When ``client`` is null, does nothing.

.. seealso::

   | :symbol:`mongoac_client_warm_connection_pool_async()`
