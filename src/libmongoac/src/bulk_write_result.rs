// Copyright 2009-present MongoDB, Inc.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
// http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

use crate::private::macros::*;

use mongodb::results::SummaryBulkWriteResult;

#[derive(Clone)]
pub struct BulkWriteResultT(SummaryBulkWriteResult);

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_bulk_write_result_destroy(result: *mut BulkWriteResultT) {
    safe_drop!(result);
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_bulk_write_result_clone(
    result: *const BulkWriteResultT,
) -> *mut BulkWriteResultT {
    safe_into_raw!(safe_as_ref!(result).clone())
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_bulk_write_result_get_inserted_count(
    result: *const BulkWriteResultT,
) -> i64 {
    safe_as_ref!(result).0.inserted_count
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_bulk_write_result_get_matched_count(
    result: *const BulkWriteResultT,
) -> i64 {
    safe_as_ref!(result).0.matched_count
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_bulk_write_result_get_modified_count(
    result: *const BulkWriteResultT,
) -> i64 {
    safe_as_ref!(result).0.modified_count
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_bulk_write_result_get_upserted_count(
    result: *const BulkWriteResultT,
) -> i64 {
    safe_as_ref!(result).0.upserted_count
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_bulk_write_result_get_deleted_count(
    result: *const BulkWriteResultT,
) -> i64 {
    safe_as_ref!(result).0.deleted_count
}

impl From<SummaryBulkWriteResult> for BulkWriteResultT {
    fn from(result: SummaryBulkWriteResult) -> Self {
        Self(result)
    }
}
