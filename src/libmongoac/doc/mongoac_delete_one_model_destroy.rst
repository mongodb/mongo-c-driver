:man_page: mongoac_delete_one_model_destroy

mongoac_delete_one_model_destroy()
==================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/delete_one_model.h>

   void mongoac_delete_one_model_destroy(mongoac_delete_one_model_t *model);

Description
-----------

Destroys the given :symbol:`mongoac_delete_one_model_t`.

When ``model`` is null, does nothing.

.. seealso::

   | :symbol:`mongoac_delete_one_model_clone`
