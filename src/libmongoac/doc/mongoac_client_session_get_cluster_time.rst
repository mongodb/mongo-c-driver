:man_page: mongoac_client_session_get_cluster_time

mongoac_client_session_get_cluster_time()
=========================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client_session.h>

   mongoac_cluster_time_t *mongoac_client_session_get_cluster_time(const mongoac_client_session_t *session);

.. important::

   This function is *conditionally* a :ref:`progress function <progress-functions>`.
   When ``session`` is accessed exclusively, no runtime progress is required.

Description
-----------

Returns the "cluster time" field of the given ``session``.

When ``session`` is null or the field is ``None``, returns a null pointer.

The returned :symbol:`mongoac_cluster_time_t` must be destroyed with :symbol:`mongoac_cluster_time_destroy()`.

.. seealso::

   | :symbol:`mongoac_client_session_advance_cluster_time()`
