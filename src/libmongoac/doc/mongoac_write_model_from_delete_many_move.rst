:man_page: mongoac_write_model_from_delete_many_move

mongoac_write_model_from_delete_many_move()
===========================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/write_model.h>

   mongoac_write_model_t *mongoac_write_model_from_delete_many_move(mongoac_delete_many_model_t *model);

Description
-----------

Creates a new :symbol:`mongoac_write_model_t` by taking ownership of the given :symbol:`mongoac_delete_many_model_t`.

.. warning::

  Accessing ``model`` after it is passed to this function is undefined behavior!

When ``model`` is null, returns a null pointer.

The returned model must be destroyed with :symbol:`mongoac_write_model_destroy()`.
