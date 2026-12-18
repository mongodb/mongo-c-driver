:man_page: mongoac_namespace_destroy

mongoac_namespace_destroy()
===========================

Synopsis
--------

.. code-block:: c

   #include <mongoac/namespace.h>

   void mongoac_namespace_destroy(mongoac_namespace_t ns);

Description
-----------

Destroys the :symbol:`mongoac_namespace_t` and its fields.

.. important::

   When not null, ``ns.db`` and ``ns.coll`` MUST equal the original values that were returned by the mongoac library when they were allocated.
