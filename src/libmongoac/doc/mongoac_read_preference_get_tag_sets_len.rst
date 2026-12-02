:man_page: mongoac_read_preference_get_tag_sets_len

mongoac_read_preference_get_tag_sets_len()
==========================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/read_preference.h>

   uintptr_t mongoac_read_preference_get_tag_sets_len(const mongoac_read_preference_t *read_preference);

Description
-----------

Returns the length of the "tag sets" field of the given :symbol:`mongoac_read_preference_t`.

When the field is ``None``, returns ``0``.

When ``read_preference`` is null, returns ``0``.

.. seealso::

   | :symbol:`mongoac_read_preference_get_tag_sets_as_documents`
   | :symbol:`mongoac_read_preference_get_tag_sets_get_as_document`
   | :symbol:`mongoac_read_preference_set_tag_sets_none`
