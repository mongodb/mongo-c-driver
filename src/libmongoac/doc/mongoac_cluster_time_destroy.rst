:man_page: mongoac_cluster_time_destroy

mongoac_cluster_time_destroy()
==============================

Synopsis
--------

.. code-block:: c

   #include <mongoac/cluster_time.h>

   void mongoac_cluster_time_destroy(mongoac_cluster_time_t *cluster_time);

Description
-----------

Destroys the given :symbol:`mongoac_cluster_time_t`.

When ``cluster_time`` is null, does nothing.

.. seealso::

   | :symbol:`mongoac_cluster_time_clone`
   | :symbol:`mongoac_cluster_time_t`
