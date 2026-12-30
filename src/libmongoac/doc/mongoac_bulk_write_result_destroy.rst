:man_page: mongoac_bulk_write_result_destroy

mongoac_bulk_write_result_destroy()
===================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/bulk_write_result.h>

   void mongoac_bulk_write_result_destroy(mongoac_bulk_write_result_t *result);

Description
-----------

Destroys the given :symbol:`mongoac_bulk_write_result_t`.

When ``result`` is null, does nothing.

.. seealso::

   | :symbol:`mongoac_bulk_write_result_clone`
