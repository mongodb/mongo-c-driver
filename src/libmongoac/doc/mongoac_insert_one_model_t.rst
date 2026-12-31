:man_page: mongoac_insert_one_model_t

mongoac_insert_one_model_t
==========================

Synopsis
--------

.. code-block:: c

   #include <mongoac/insert_one_model-fwd.h>

   typedef struct mongoac_insert_one_model_t mongoac_insert_one_model_t;

   #include <mongoac/insert_one_model.h>

Description
-----------

Represents an `InsertOneModel <https://docs.rs/mongodb/latest/mongodb/options/struct.InsertOneModel.html>`_.

Fields
------

The following fields are supported:

- `namespace <https://docs.rs/mongodb/latest/mongodb/options/struct.InsertOneModel.html#structfield.namespace>`_
- `document <https://docs.rs/mongodb/latest/mongodb/options/struct.InsertOneModel.html#structfield.document>`_

.. only:: html

   Functions
   ---------

   .. toctree::
      :titlesonly:
      :maxdepth: 1

      mongoac_insert_one_model_destroy
      mongoac_insert_one_model_clone
      mongoac_insert_one_model_new

      mongoac_insert_one_model_get_document
      mongoac_insert_one_model_get_namespace

      mongoac_insert_one_model_set_document
      mongoac_insert_one_model_set_namespace
