:man_page: mongoac_client_session_advance_cluster_time

mongoac_client_session_advance_cluster_time()
=============================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client_session.h>

   void mongoac_client_session_advance_cluster_time(mongoac_client_session_t *session,
                                                    const mongoac_cluster_time_t *v);

.. important::

   This function is *conditionally* a :ref:`progress function <progress-functions>`.
   When ``session`` is accessed exclusively, no runtime progress is required.

Description
-----------

Advances the "cluster time" field of the given ``session`` via `ClientSession::advance_cluster_time() <https://docs.rs/mongodb/latest/mongodb/struct.ClientSession.html#method.advance_cluster_time>`_.

When ``session`` or ``v`` is null, does nothing.

.. seealso::

   | :symbol:`mongoac_client_session_get_cluster_time()`
