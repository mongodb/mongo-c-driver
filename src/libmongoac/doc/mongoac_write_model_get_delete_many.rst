:man_page: mongoac_write_model_get_delete_many

mongoac_write_model_get_delete_many()
=====================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/write_model.h>

   const mongoac_delete_many_model_t *mongoac_write_model_get_delete_many(const mongoac_write_model_t *model);

Description
-----------

Obtain a pointer to the underlying :ref:`"delete many" <mongoac_write_model_t>` write model.

When ``model`` is null, returns a null pointer.

When ``model`` does not represent a "delete many" write model, returns a null pointer.

Lifetime
--------

Access to the pointed-to model MUST be within the lifetime of ``model``.

.. seealso::

   | :symbol:`mongoac_delete_many_model_t`
   | :symbol:`mongoac_delete_many_model_clone()`
   | :symbol:`mongoac_write_model_from_delete_many()`
   | :symbol:`mongoac_write_model_from_delete_many_move()`
