:man_page: mongoac_insert_one_model_clone

mongoac_insert_one_model_clone()
================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/insert_one_model.h>

   mongoac_insert_one_model_t *mongoac_insert_one_model_clone(const mongoac_insert_one_model_t *model);

Description
-----------

Returns a copy of the given :symbol:`mongoac_insert_one_model_t`.

When ``model`` is null, returns a null pointer.

The returned model must be destroyed with :symbol:`mongoac_insert_one_model_destroy()`.

.. seealso::

   | :symbol:`mongoac_insert_one_model_destroy`
   | :symbol:`mongoac_insert_one_model_new`
