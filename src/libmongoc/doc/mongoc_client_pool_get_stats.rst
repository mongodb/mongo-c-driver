:man_page: mongoc_client_pool_get_stats

mongoc_client_pool_get_stats()
==============================

Synopsis
--------

.. code-block:: c

  mongoc_client_pool_stats_t *
  mongoc_client_pool_get_stats (mongoc_client_pool_t *pool);

Get cumulative and current client counts for a pool.

Parameters
----------

* ``pool``: A :symbol:`mongoc_client_pool_t`.

Returns
-------

A new :symbol:`mongoc_client_pool_stats_t` snapshot taken while holding the pool
mutex. The snapshot remains valid after the pool is destroyed. Free it with
:symbol:`mongoc_client_pool_stats_destroy()`.
