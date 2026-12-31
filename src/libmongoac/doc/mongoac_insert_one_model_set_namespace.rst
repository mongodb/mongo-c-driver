:man_page: mongoac_insert_one_model_set_namespace

mongoac_insert_one_model_set_namespace()
========================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/insert_one_model.h>

   void mongoac_insert_one_model_set_namespace(mongoac_insert_one_model_t *model,
                                               mongoac_namespace_view_t v);

Description
-----------

Sets the "namespace" field of the given :symbol:`mongoac_insert_one_model_t`.

When ``model`` is null, does nothing.

When ``v.db`` or ``v.coll`` is null or invalid UTF-8, does nothing.

.. seealso::

   | :symbol:`mongoac_insert_one_model_get_namespace`
