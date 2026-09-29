:man_page: mongoc_client_pool_stats_get_clients_destroyed

mongoc_client_pool_stats_get_clients_destroyed()
================================================

Synopsis
--------

.. code-block:: c

  uint64_t
  mongoc_client_pool_stats_get_clients_destroyed (const mongoc_client_pool_stats_t *stats);

Parameters
----------

* ``stats``: A :symbol:`mongoc_client_pool_stats_t`.

Returns
-------

The cumulative number of client objects destroyed by the pool at the time of the snapshot.
