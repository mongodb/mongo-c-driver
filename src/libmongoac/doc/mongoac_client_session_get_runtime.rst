:man_page: mongoac_client_session_get_runtime

mongoac_client_session_get_runtime()
====================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client_session.h>

   mongoac_runtime_t *mongoac_client_session_get_runtime(const mongoac_client_session_t *session);

Description
-----------

Returns the :symbol:`mongoac_runtime_t` associated with the given :symbol:`mongoac_client_session_t`.

When ``session`` is null, returns a null pointer.

The returned handle may outlive the session and must be destroyed with :symbol:`mongoac_runtime_destroy()`.

.. seealso::

   | :symbol:`mongoac_client_session_get_runtime_address`
