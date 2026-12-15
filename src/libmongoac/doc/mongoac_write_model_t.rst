:man_page: mongoac_write_model_t

mongoac_write_model_t
=====================

Synopsis
--------

.. code-block:: c

   #include <mongoac/write_model-fwd.h>

   typedef struct mongoac_write_model_t mongoac_write_model_t;

   #include <mongoac/write_model.h>

Description
-----------

Represents a `mongodb::WriteModel <https://docs.rs/mongodb/latest/mongodb/options/enum.WriteModel.html>`_.

Must be destroyed with :symbol:`mongoac_write_model_destroy()`.

.. _mongoac_write_model_t:

Models
------

The following write models are supported:

- :symbol:`mongoac_delete_many_model_t` ("delete many"): `mongodb::DeleteManyModel <https://docs.rs/mongodb/latest/mongodb/options/struct.DeleteManyModel.html>`_
- :symbol:`mongoac_delete_one_model_t` ("delete one"): `mongodb::DeleteOneModel <https://docs.rs/mongodb/latest/mongodb/options/struct.DeleteOneModel.html>`_
- :symbol:`mongoac_insert_one_model_t` ("insert one"): `mongodb::InsertOneModel <https://docs.rs/mongodb/latest/mongodb/options/struct.InsertOneModel.html>`_
- :symbol:`mongoac_replace_one_model_t` ("replace one"): `mongodb::ReplaceOneModel <https://docs.rs/mongodb/latest/mongodb/options/struct.ReplaceOneModel.html>`_
- :symbol:`mongoac_update_many_model_t` ("update many"): `mongodb::UpdateManyModel <https://docs.rs/mongodb/latest/mongodb/options/struct.UpdateManyModel.html>`_
- :symbol:`mongoac_update_one_model_t` ("update one"): `mongodb::UpdateOneModel <https://docs.rs/mongodb/latest/mongodb/options/struct.UpdateOneModel.html>`_

.. only:: html

   Functions
   ---------

   .. toctree::
      :titlesonly:
      :maxdepth: 1

      mongoac_write_model_destroy
      mongoac_write_model_clone
      mongoac_write_model_from_delete_many
      mongoac_write_model_from_delete_many_move
      mongoac_write_model_from_delete_one
      mongoac_write_model_from_delete_one_move
      mongoac_write_model_from_insert_one
      mongoac_write_model_from_insert_one_move
      mongoac_write_model_from_replace_one
      mongoac_write_model_from_replace_one_move
      mongoac_write_model_from_update_many
      mongoac_write_model_from_update_many_move
      mongoac_write_model_from_update_one
      mongoac_write_model_from_update_one_move

      mongoac_write_model_get_delete_many
      mongoac_write_model_get_delete_one
      mongoac_write_model_get_insert_one
      mongoac_write_model_get_replace_one
      mongoac_write_model_get_update_many
      mongoac_write_model_get_update_one
