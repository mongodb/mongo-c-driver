:man_page: mongoac_read_preference_set_tag_sets_push_document

mongoac_read_preference_set_tag_sets_push_document()
====================================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/read_preference.h>

   void mongoac_read_preference_set_tag_sets_push_document(mongoac_read_preference_t *read_preference,
                                                           mongoac_bson_view_t v,
                                                           mongoac_error_t *error);

Description
-----------

Appends ``v`` to the "tag sets" field of the given :symbol:`mongoac_read_preference_t`.

When ``v`` is null, an empty tag set ``{}`` is appended.

When the mode is "primary", validates ``v`` but does not append it.

The key-value pairs in ``v`` are first `inserted <https://docs.rs/mongodb/latest/mongodb/options/type.TagSet.html#method.insert>`_ into a `TagSet <https://docs.rs/mongodb/latest/mongodb/options/type.TagSet.html>`_ in sequential order.
The ``TagSet`` is then appended to the "tag sets" field.

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``read_preference`` is null.
- Invalid Argument (mongoac): ``v`` is invalid BSON.
- Invalid Argument (mongoac): a field value in ``v`` is not a BSON string.

.. seealso::

   | :symbol:`mongoac_read_preference_get_tag_sets_as_documents`
   | :symbol:`mongoac_read_preference_get_tag_sets_get_as_document`
   | :symbol:`mongoac_read_preference_set_tag_sets_none`
