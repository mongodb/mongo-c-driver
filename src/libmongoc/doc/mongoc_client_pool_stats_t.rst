:man_page: mongoc_client_pool_stats_t

mongoc_client_pool_stats_t
==========================

Synopsis
--------

.. code-block:: c

  typedef struct _mongoc_client_pool_stats_t mongoc_client_pool_stats_t;

An immutable snapshot of the pool's :symbol:`mongoc_client_t` object counts
returned by :symbol:`mongoc_client_pool_get_stats()`. Network connections are
excluded from these counts.

.. only:: html

  Functions
  ---------

  .. toctree::
    :titlesonly:
    :maxdepth: 1

    mongoc_client_pool_stats_destroy
    mongoc_client_pool_stats_get_clients_created
    mongoc_client_pool_stats_get_clients_destroyed
    mongoc_client_pool_stats_get_clients_in_pool
