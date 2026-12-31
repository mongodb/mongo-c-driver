:man_page: mongoac_insert_one_model_new

mongoac_insert_one_model_new()
==============================

Synopsis
--------

.. code-block:: c

   #include <mongoac/insert_one_model.h>

   mongoac_insert_one_model_t *mongoac_insert_one_model_new(mongoac_namespace_view_t ns,
                                                            mongoac_bson_view_t document,
                                                            mongoac_error_t *error);

Description
-----------

Creates a new :symbol:`mongoac_insert_one_model_t`.

The returned model must be destroyed with :symbol:`mongoac_insert_one_model_destroy()`.

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``ns.db`` or ``ns.coll`` is null or invalid UTF-8.
- Invalid Argument (mongoac): ``document`` is null or invalid BSON.
- Client-Side Error (bson): ``document`` could not be deserialized.

.. seealso::

   | :symbol:`mongoac_insert_one_model_clone`
   | :symbol:`mongoac_insert_one_model_destroy`
