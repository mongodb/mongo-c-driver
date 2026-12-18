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

//! Re-exports exported macros in a single module for convenient import-all via `use crate::private::macros::*;`.

pub use crate::{
    cursor_session_op,
    safe_array_drop,
    safe_as_mut,
    safe_as_mut_with_error,
    safe_as_ref,
    safe_as_ref_with_error,
    safe_bson_view,
    safe_bson_view_array,
    safe_bson_view_array_with_error,
    safe_bson_view_with_error,
    safe_bvt_with_error,
    safe_drop,
    safe_from_raw,
    safe_into_raw,
    safe_namespace_view_with_error,
    safe_optional_as_mut,
    safe_optional_as_ref,
    safe_optional_error_as_mut,
    safe_optional_string_view_with_error,
    safe_ptr_from_ref,
    safe_result,
    safe_result_bvt,
    safe_slice_drop,
    safe_slice_into_raw,
    safe_string_view,
    safe_string_view_with_error,
    session_op,
};
