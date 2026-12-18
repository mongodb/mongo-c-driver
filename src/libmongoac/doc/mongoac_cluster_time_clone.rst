:man_page: mongoac_cluster_time_clone

mongoac_cluster_time_clone()
============================

Synopsis
--------

.. code-block:: c

   #include <mongoac/cluster_time.h>

   mongoac_cluster_time_t *mongoac_cluster_time_clone(const mongoac_cluster_time_t *cluster_time);

Description
-----------

Returns a new :symbol:`mongoac_cluster_time_t` with the same state as ``cluster_time``.

When ``cluster_time`` is null, returns a null pointer.

Must be destroyed with :symbol:`mongoac_cluster_time_destroy()`.

.. seealso::

   | :symbol:`mongoac_cluster_time_destroy`
   | :symbol:`mongoac_cluster_time_t`
