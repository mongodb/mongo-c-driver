:man_page: mongoac_client_session_get_operation_time_as_document

mongoac_client_session_get_operation_time_as_document()
=======================================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client_session.h>

   mongoac_bson_t mongoac_client_session_get_operation_time_as_document(const mongoac_client_session_t *session,
                                                                        mongoac_error_t *error);

.. important::

   This function is *conditionally* a :ref:`progress function <progress-functions>`.
   When ``session`` is accessed exclusively, no runtime progress is required.

Description
-----------

Returns the "operation time" field of the given ``session`` as a BSON document of the form ``{"v": <value>}``.

When the field is ``None``, returns a null :symbol:`mongoac_bson_t`.

The returned :symbol:`mongoac_bson_t` must be destroyed with :symbol:`mongoac_bson_destroy()`.

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``session`` is null.
- Client-Side Error (bson): ``<value>`` could not be serialized.

.. seealso::

   | :symbol:`mongoac_client_session_advance_operation_time_document()`
