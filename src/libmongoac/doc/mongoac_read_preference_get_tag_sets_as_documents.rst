:man_page: mongoac_read_preference_get_tag_sets_as_documents

mongoac_read_preference_get_tag_sets_as_documents()
===================================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/read_preference.h>

   mongoac_bson_array_t mongoac_read_preference_get_tag_sets_as_documents(const mongoac_read_preference_t *read_preference,
                                                                          mongoac_error_t *error);

Description
-----------

Returns the "tag sets" field of the given :symbol:`mongoac_read_preference_t` as an owning :symbol:`mongoac_bson_array_t`.

When the "tag sets" field is ``None``, returns a null :symbol:`mongoac_bson_array_t`.

The returned :symbol:`mongoac_bson_array_t` must be destroyed with :symbol:`mongoac_bson_array_destroy()`.

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``read_preference`` is null.

.. seealso::

   | :symbol:`mongoac_read_preference_get_tag_sets_get_as_document`
   | :symbol:`mongoac_read_preference_get_tag_sets_len`
   | :symbol:`mongoac_read_preference_set_tag_sets_push_document`
