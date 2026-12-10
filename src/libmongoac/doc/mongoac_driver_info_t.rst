:man_page: mongoac_driver_info_t

mongoac_driver_info_t
=====================

Synopsis
--------

.. code-block:: c

   #include <mongoac/driver_info.h>

   typedef struct mongoac_driver_info_t {
       mongoac_string_view_t name;
       mongoac_string_view_t version;
       mongoac_string_view_t platform;
   } mongoac_driver_info_t;

Description
-----------

Represents a `mongodb::options::DriverInfo <https://docs.rs/mongodb/latest/mongodb/options/struct.DriverInfo.html>`_.

``name`` must not be null. ``version`` and ``platform`` may be null (equivalent to ``None``).
