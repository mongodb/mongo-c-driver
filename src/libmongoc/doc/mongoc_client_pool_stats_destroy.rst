:man_page: mongoc_client_pool_stats_destroy

mongoc_client_pool_stats_destroy()
==================================

Synopsis
--------

.. code-block:: c

  void
  mongoc_client_pool_stats_destroy (mongoc_client_pool_stats_t *stats);

Parameters
----------

* ``stats``: A :symbol:`mongoc_client_pool_stats_t`.

Description
-----------

Frees the statistics snapshot. Does nothing if ``stats`` is NULL.
