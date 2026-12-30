:man_page: mongoac_write_model_from_replace_one

mongoac_write_model_from_replace_one()
======================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/write_model.h>

   mongoac_write_model_t *mongoac_write_model_from_replace_one(const mongoac_replace_one_model_t *model);

Description
-----------

Creates a new :symbol:`mongoac_write_model_t` with the given :symbol:`mongoac_replace_one_model_t`.

When ``model`` is null, returns a null pointer.

The returned model must be destroyed with :symbol:`mongoac_write_model_destroy()`.
