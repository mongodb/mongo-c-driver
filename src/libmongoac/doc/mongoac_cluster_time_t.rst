:man_page: mongoac_cluster_time_t

mongoac_cluster_time_t
======================

Synopsis
--------

.. code-block:: c

   #include <mongoac/cluster_time-fwd.h>

   typedef struct mongoac_cluster_time_t mongoac_cluster_time_t;

   #include <mongoac/cluster_time.h>

Description
-----------

Represents a `mongodb::ClusterTime <https://docs.rs/mongodb/latest/mongodb/struct.ClusterTime.html>`_.

.. only:: html

   Functions
   ---------

   .. toctree::
      :titlesonly:
      :maxdepth: 1

      mongoac_cluster_time_destroy
      mongoac_cluster_time_clone

      mongoac_cluster_time_cmp
