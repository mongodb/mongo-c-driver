:man_page: mongoac_insert_one_model_destroy

mongoac_insert_one_model_destroy()
==================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/insert_one_model.h>

   void mongoac_insert_one_model_destroy(mongoac_insert_one_model_t *model);

Description
-----------

Destroys the given :symbol:`mongoac_insert_one_model_t`.

When ``model`` is null, does nothing.

.. seealso::

   | :symbol:`mongoac_insert_one_model_clone`
   | :symbol:`mongoac_insert_one_model_new`
