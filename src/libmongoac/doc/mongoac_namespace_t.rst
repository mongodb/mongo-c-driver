:man_page: mongoac_namespace_t

mongoac_namespace_t
===================

Synopsis
--------

.. code-block:: c

   #include <mongoac/namespace.h>

   typedef struct mongoac_namespace_t {
       mongoac_string_t db;
       mongoac_string_t coll;
   } mongoac_namespace_t;

Description
-----------

Represents an owning, read-only `mongodb::Namespace <https://docs.rs/mongodb/latest/mongodb/struct.Namespace.html>`_.

All ``mongoac_namespace_t`` objects must be destroyed with :symbol:`mongoac_namespace_destroy()`.

.. only:: html

   Functions
   ---------

   .. toctree::
      :titlesonly:
      :maxdepth: 1

      mongoac_namespace_destroy
