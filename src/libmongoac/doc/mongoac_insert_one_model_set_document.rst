:man_page: mongoac_insert_one_model_set_document

mongoac_insert_one_model_set_document()
=======================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/insert_one_model.h>

   void mongoac_insert_one_model_set_document(mongoac_insert_one_model_t *model,
                                              mongoac_bson_view_t v,
                                              mongoac_error_t *error);

Description
-----------

Sets the "document" field of the given :symbol:`mongoac_insert_one_model_t` to ``v``.

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``model`` is null.
- Invalid Argument (mongoac): ``v`` is null or invalid BSON.
- Client-Side Error (bson): ``v`` could not be deserialized.

.. seealso::

   | :symbol:`mongoac_insert_one_model_get_document`
