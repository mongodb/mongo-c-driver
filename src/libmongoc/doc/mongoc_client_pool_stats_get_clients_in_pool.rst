:man_page: mongoc_client_pool_stats_get_clients_in_pool

mongoc_client_pool_stats_get_clients_in_pool()
==============================================

Synopsis
--------

.. code-block:: c

  uint64_t
  mongoc_client_pool_stats_get_clients_in_pool (const mongoc_client_pool_stats_t *stats);

Parameters
----------

* ``stats``: A :symbol:`mongoc_client_pool_stats_t`.

Returns
-------

The number of client objects owned by the pool at the time of the snapshot, including checked-out clients.
