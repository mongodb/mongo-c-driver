:man_page: mongoac_write_model_clone

mongoac_write_model_clone()
===========================

Synopsis
--------

.. code-block:: c

   #include <mongoac/write_model.h>

   mongoac_write_model_t *mongoac_write_model_clone(const mongoac_write_model_t *model);

Description
-----------

Returns a copy of the given :symbol:`mongoac_write_model_t`, including the typed model it contains.

When ``model`` is null, returns a null pointer.

The returned model must be destroyed with :symbol:`mongoac_write_model_destroy()`.
