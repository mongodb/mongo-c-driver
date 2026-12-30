:man_page: mongoac_cluster_time_cmp

mongoac_cluster_time_cmp()
==============================

Synopsis
--------

.. code-block:: c

   #include <mongoac/cluster_time.h>

   int32_t mongoac_cluster_time_cmp(const mongoac_cluster_time_t *lhs,
                                    const mongoac_cluster_time_t *rhs);

Description
-----------

Returns the `ordering <https://docs.rs/mongodb/latest/mongodb/struct.ClusterTime.html#impl-Ord-for-ClusterTime>`_ between ``lhs`` and ``rhs``.

When ``lhs`` or ``rhs`` is null, the ordering is equivalent to that of `Option<T> <https://doc.rust-lang.org/std/option/#comparison-operators>`_ (a null pointer compares as less than any not-null pointer).

When ``lhs`` is less than ``rhs``, returns a negative value.
When ``lhs`` is equal to ``rhs``, returns zero.
When ``lhs`` is greater than ``rhs``, returns a positive value.

.. seealso::

   | :symbol:`mongoac_cluster_time_t`
