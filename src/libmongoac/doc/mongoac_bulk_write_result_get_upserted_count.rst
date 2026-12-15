:man_page: mongoac_bulk_write_result_get_upserted_count

mongoac_bulk_write_result_get_upserted_count()
==============================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/bulk_write_result.h>

   int64_t mongoac_bulk_write_result_get_upserted_count(const mongoac_bulk_write_result_t *result);

Description
-----------

Returns the value of the "upserted count" field of the given :symbol:`mongoac_bulk_write_result_t`.

When ``result`` is null, returns zero.

.. seealso::

   | :symbol:`mongoac_bulk_write_result_t`
