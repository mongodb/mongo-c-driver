:man_page: mongoac_insert_one_model_get_namespace

mongoac_insert_one_model_get_namespace()
========================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/insert_one_model.h>

   mongoac_namespace_view_t mongoac_insert_one_model_get_namespace(const mongoac_insert_one_model_t *model);

Description
-----------

Returns the "namespace" field of the given :symbol:`mongoac_insert_one_model_t` as a :symbol:`mongoac_namespace_view_t`.

When ``model`` is null, returns a null :symbol:`mongoac_namespace_view_t`.

.. seealso::

   | :symbol:`mongoac_insert_one_model_set_namespace`
