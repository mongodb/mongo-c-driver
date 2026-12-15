:man_page: mongoac_bulk_write_result_t

mongoac_bulk_write_result_t
===========================

Synopsis
--------

.. code-block:: c

   #include <mongoac/bulk_write_result-fwd.h>

   typedef struct mongoac_bulk_write_result_t mongoac_bulk_write_result_t;

   #include <mongoac/bulk_write_result.h>

Description
-----------

Represents a `mongodb::SummaryBulkWriteResult <https://docs.rs/mongodb/latest/mongodb/results/struct.SummaryBulkWriteResult.html>`_.

Fields
------

The following fields are supported:

- `deleted count <https://docs.rs/mongodb/latest/mongodb/results/struct.SummaryBulkWriteResult.html#structfield.deleted_count>`_
- `inserted count <https://docs.rs/mongodb/latest/mongodb/results/struct.SummaryBulkWriteResult.html#structfield.inserted_count>`_
- `matched count <https://docs.rs/mongodb/latest/mongodb/results/struct.SummaryBulkWriteResult.html#structfield.matched_count>`_
- `modified count <https://docs.rs/mongodb/latest/mongodb/results/struct.SummaryBulkWriteResult.html#structfield.modified_count>`_
- `upserted count <https://docs.rs/mongodb/latest/mongodb/results/struct.SummaryBulkWriteResult.html#structfield.upserted_count>`_

.. only:: html

  Functions
  ---------

  .. toctree::
    :titlesonly:
    :maxdepth: 1

    mongoac_bulk_write_result_destroy
    mongoac_bulk_write_result_clone

    mongoac_bulk_write_result_get_deleted_count
    mongoac_bulk_write_result_get_inserted_count
    mongoac_bulk_write_result_get_matched_count
    mongoac_bulk_write_result_get_modified_count
    mongoac_bulk_write_result_get_upserted_count
