:man_page: mongoac_client_session_get_runtime_address

mongoac_client_session_get_runtime_address()
============================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client_session.h>

   uintptr_t mongoac_client_session_get_runtime_address(const mongoac_client_session_t *session);

Description
-----------

Returns the unique address of the shared state of the :symbol:`mongoac_runtime_t` associated with the given :symbol:`mongoac_client_session_t`.

When ``session`` is null, returns ``0``.

.. important::

   The address may only be equality-compared with other addresses returned by other ``*_runtime_address()`` functions.

.. seealso::

   | :symbol:`mongoac_client_session_get_runtime`
