:man_page: mongoac_client_bulk_write_async

mongoac_client_bulk_write_async()
=================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/client.h>

   mongoac_future_t *mongoac_client_bulk_write_async(const mongoac_client_t *client,
                                                     mongoac_client_session_t *session,
                                                     const mongoac_write_model_t *const *models,
                                                     uintptr_t count,
                                                     const mongoac_bulk_write_options_t *options);

Description
-----------

Async equivalent to :symbol:`mongoac_client_bulk_write()`.

When ``client`` is null, returns ``NULL``.

When ``models`` is null, ``count == 0``, or an element is null, returns ``NULL``.

The returned :symbol:`mongoac_future_t` must be destroyed with :symbol:`mongoac_future_destroy()`.

.. seealso::

   | :symbol:`mongoac_client_bulk_write_move_async`
   | :symbol:`mongoac_future_get_bulk_write_result`
   | :symbol:`mongoac_future_t`
