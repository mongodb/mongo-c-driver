:man_page: mongoac_client_append_metadata

mongoac_client_append_metadata()
================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client.h>

   void mongoac_client_append_metadata(const mongoac_client_t *client,
                                       mongoac_driver_info_t driver_info,
                                       mongoac_error_t *error);

Description
-----------

Append new information to the metadata of the handshake with the server via `Client::append_metadata() <https://docs.rs/mongodb/latest/mongodb/struct.Client.html#method.append_metadata>`_.

``driver_info.name`` must not be null. ``driver_info.version`` and ``driver_info.platform`` may be null (equivalent to ``None``).

Errors
------

This function may return the following errors:

- Invalid Argument (mongoac): ``client`` or ``driver_info.name`` is null.
- Invalid Argument (mongoac): ``driver_info.name``, ``driver_info.version``, or ``driver_info.platform`` (when not null) is not valid UTF-8.
- Client-Side Error (rust): the requested operation failed.

.. seealso::

   | :symbol:`mongoac_driver_info_t`
