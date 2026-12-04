:man_page: mongoac_future_get_string_array

mongoac_future_get_string_array()
=================================

Synopsis
--------

.. code-block:: c

   #include <mongoac/future.h>

   mongoac_string_view_array_t mongoac_future_get_string_array(const mongoac_future_t *future,
                                                               mongoac_error_t *error);

Description
-----------

Obtain the :ref:`result <future-result>` of the given :symbol:`mongoac_future_t`.

The returned :symbol:`mongoac_string_view_array_t` must be destroyed with :symbol:`mongoac_string_view_array_destroy()`.

Lifetime
--------

Access to the data pointed to by each :symbol:`mongoac_string_view_t` in :symbol:`mongoac_string_view_array_t` MUST be within the lifetime of the associated future.

Errors
------

In addition to errors produced by the async operation, this function may also return the following errors:

- Invalid Argument (mongoac):
   - ``future`` is null.
   - ``future`` does not return the specified type.
   - ``future`` is not ready.

.. seealso::

   | :symbol:`mongoac_future_is_ready`
   | :symbol:`mongoac_error_t`
   | :symbol:`mongoac_string_view_array_t`
