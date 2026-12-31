:man_page: mongoac_write_model_destroy

mongoac_write_model_destroy()
=============================

Synopsis
--------

.. code-block:: c

   #include <mongoac/write_model.h>

   void mongoac_write_model_destroy(mongoac_write_model_t *model);

Description
-----------

Destroys the given :symbol:`mongoac_write_model_t`.

When ``model`` is null, does nothing.

.. seealso::

   | :symbol:`mongoac_write_model_clone`
