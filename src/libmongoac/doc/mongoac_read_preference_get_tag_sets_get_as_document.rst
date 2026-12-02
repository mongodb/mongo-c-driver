:man_page: mongoac_read_preference_get_tag_sets_get_as_document

mongoac_read_preference_get_tag_sets_get_as_document()
======================================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/read_preference.h>

   mongoac_bson_t mongoac_read_preference_get_tag_sets_get_as_document(const mongoac_read_preference_t *read_preference,
                                                                       uintptr_t index,
                                                                       mongoac_error_t *error);

Description
-----------

Returns the tag set at ``index`` in the "tag sets" field of the given :symbol:`mongoac_read_preference_t` as an owning :symbol:`mongoac_bson_t`.

When the "tag sets" field is ``None`` or ``index`` is out of bounds, returns a null :symbol:`mongoac_bson_t`.

The returned :symbol:`mongoac_bson_t` must be destroyed with :symbol:`mongoac_bson_destroy()`.

.. note::

   The order of elements in the tag set is unspecified.

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``read_preference`` is null.

.. seealso::

   | :symbol:`mongoac_read_preference_get_tag_sets_as_documents`
   | :symbol:`mongoac_read_preference_get_tag_sets_len`
   | :symbol:`mongoac_read_preference_set_tag_sets_push_document`
