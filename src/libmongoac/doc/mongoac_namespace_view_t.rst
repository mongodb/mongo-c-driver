:man_page: mongoac_namespace_view_t

mongoac_namespace_view_t
========================

Synopsis
--------

.. code-block:: c

   #include <mongoac/namespace.h>

   typedef struct mongoac_namespace_view_t {
       mongoac_string_view_t db;
       mongoac_string_view_t coll;
   } mongoac_namespace_view_t;

Description
-----------

Represents a non-owning, read-only `mongodb::Namespace <https://docs.rs/mongodb/latest/mongodb/struct.Namespace.html>`_.

Lifetime
--------

The object from which the views are obtained MUST outlive any access to the pointed-to data.
