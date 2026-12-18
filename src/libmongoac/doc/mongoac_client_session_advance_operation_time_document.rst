:man_page: mongoac_client_session_advance_operation_time_document

mongoac_client_session_advance_operation_time_document()
========================================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client_session.h>

   void mongoac_client_session_advance_operation_time_document(mongoac_client_session_t *session,
                                                               mongoac_bson_view_t v,
                                                               mongoac_error_t *error);

.. important::

   This function is *conditionally* a :ref:`progress function <progress-functions>`.
   When ``session`` is accessed exclusively, no runtime progress is required.

Description
-----------

Advances the "operation time" field of the given ``session`` via `ClientSession::advance_operation_time() <https://docs.rs/mongodb/latest/mongodb/struct.ClientSession.html#method.advance_operation_time>`_.

``v`` must be a BSON document of the form ``{"v": <value>}``, where ``<value>`` is a BSON Timestamp.

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``session`` is null.
- Invalid Argument (mongoac): ``v`` is null or invalid BSON.
- Invalid Argument (mongoac): ``v`` is missing the ``"v"`` field.
- Invalid Argument (mongoac): ``<value>`` is not a timestamp.
- Client-Side Error (bson): ``<value>`` could not be deserialized.

.. seealso::

   | :symbol:`mongoac_client_session_get_operation_time_as_document()`
