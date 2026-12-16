:man_page: mongoac_write_model_get_update_many

mongoac_write_model_get_update_many()
=====================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/write_model.h>

   const mongoac_update_many_model_t *mongoac_write_model_get_update_many(const mongoac_write_model_t *model);

Description
-----------

Obtain a pointer to the underlying :ref:`"update many" <mongoac_write_model_t>` write model.

When ``model`` is null, returns a null pointer.

When ``model`` does not represent an "update many" write model, returns a null pointer.

Lifetime
--------

Access to the pointed-to model MUST be within the lifetime of ``model``.

.. seealso::

   | :symbol:`mongoac_update_many_model_t`
   | :symbol:`mongoac_update_many_model_clone()`
   | :symbol:`mongoac_write_model_from_update_many()`
   | :symbol:`mongoac_write_model_from_update_many_move()`
