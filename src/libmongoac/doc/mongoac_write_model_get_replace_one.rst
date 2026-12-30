:man_page: mongoac_write_model_get_replace_one

mongoac_write_model_get_replace_one()
=====================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/write_model.h>

   const mongoac_replace_one_model_t *mongoac_write_model_get_replace_one(const mongoac_write_model_t *model);

Description
-----------

Obtain a pointer to the underlying :ref:`"replace one" <mongoac_write_model_t>` write model.

When ``model`` is null, returns a null pointer.

When ``model`` does not represent a "replace one" write model, returns a null pointer.

Lifetime
--------

Access to the pointed-to model MUST be within the lifetime of ``model``.

.. seealso::

   | :symbol:`mongoac_replace_one_model_t`
   | :symbol:`mongoac_replace_one_model_clone()`
   | :symbol:`mongoac_write_model_from_replace_one()`
   | :symbol:`mongoac_write_model_from_replace_one_move()`
