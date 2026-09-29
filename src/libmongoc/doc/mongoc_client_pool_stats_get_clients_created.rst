:man_page: mongoc_client_pool_stats_get_clients_created

mongoc_client_pool_stats_get_clients_created()
==============================================

Synopsis
--------

.. code-block:: c

  uint64_t
  mongoc_client_pool_stats_get_clients_created (const mongoc_client_pool_stats_t *stats);

Parameters
----------

* ``stats``: A :symbol:`mongoc_client_pool_stats_t`.

Returns
-------

The cumulative number of client objects created by the pool at the time of the snapshot.
