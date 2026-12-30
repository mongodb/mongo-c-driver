:man_page: mongoac_delete_many_model_clone

mongoac_delete_many_model_clone()
=================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/delete_many_model.h>

   mongoac_delete_many_model_t *mongoac_delete_many_model_clone(const mongoac_delete_many_model_t *model);

Description
-----------

Returns a copy of the given :symbol:`mongoac_delete_many_model_t`.

When ``model`` is null, returns a null pointer.

The returned model must be destroyed with :symbol:`mongoac_delete_many_model_destroy()`.

.. seealso::

   | :symbol:`mongoac_delete_many_model_destroy`
