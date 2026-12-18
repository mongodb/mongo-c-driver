:man_page: mongoac_insert_one_model_get_document

mongoac_insert_one_model_get_document()
=======================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/insert_one_model.h>

   mongoac_bson_t mongoac_insert_one_model_get_document(const mongoac_insert_one_model_t *model,
                                                        mongoac_error_t *error);

Description
-----------

Returns the "document" field of the given :symbol:`mongoac_insert_one_model_t` as an owning :symbol:`mongoac_bson_t`.

When ``model`` is null, returns a null :symbol:`mongoac_bson_t`.

The returned document must be destroyed with :symbol:`mongoac_bson_destroy()`.

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``model`` is null.
- Client-Side Error (bson): the "document" field could not be serialized.

.. seealso::

   | :symbol:`mongoac_insert_one_model_set_document`
