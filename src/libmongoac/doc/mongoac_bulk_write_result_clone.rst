:man_page: mongoac_bulk_write_result_clone

mongoac_bulk_write_result_clone()
=================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/bulk_write_result.h>

   mongoac_bulk_write_result_t *mongoac_bulk_write_result_clone(const mongoac_bulk_write_result_t *result);

Description
-----------

Returns a copy of the given :symbol:`mongoac_bulk_write_result_t`.

When ``result`` is null, returns a null pointer.

Must be destroyed with :symbol:`mongoac_bulk_write_result_destroy()`.

.. seealso::

   | :symbol:`mongoac_bulk_write_result_destroy`
