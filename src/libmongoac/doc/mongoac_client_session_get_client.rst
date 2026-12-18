:man_page: mongoac_client_session_get_client

mongoac_client_session_get_client()
===================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client_session.h>

   mongoac_client_t *mongoac_client_session_get_client(const mongoac_client_session_t *session);

.. important::

   This function is *conditionally* a :ref:`progress function <progress-functions>`.
   When ``session`` is accessed exclusively, no runtime progress is required.

Description
-----------

Returns a new :symbol:`mongoac_client_t` with the same shared state as the client associated with :symbol:`mongoac_client_session_t`.

When ``session`` is null, returns a null pointer.

Must be destroyed with :symbol:`mongoac_client_destroy()`.

.. seealso::

   | :symbol:`mongoac_client_clone()`
