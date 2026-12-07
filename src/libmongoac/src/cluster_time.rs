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

use mongodb::ClusterTime;

use std::cmp::Ordering;

#[derive(Clone)]
pub struct ClusterTimeT(ClusterTime);

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_cluster_time_destroy(cluster_time: *mut ClusterTimeT) {
    safe_drop!(cluster_time);
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_cluster_time_clone(
    cluster_time: *const ClusterTimeT,
) -> *mut ClusterTimeT {
    safe_into_raw!(safe_as_ref!(cluster_time).clone())
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_cluster_time_cmp(
    lhs: *const ClusterTimeT,
    rhs: *const ClusterTimeT,
) -> i32 {
    let lhs = safe_optional_as_ref!(lhs).map(|v| &v.0);
    let rhs = safe_optional_as_ref!(rhs).map(|v| &v.0);

    match lhs.cmp(&rhs) {
        Ordering::Less => -1,
        Ordering::Equal => 0,
        Ordering::Greater => 1,
    }
}

impl From<ClusterTime> for ClusterTimeT {
    fn from(value: ClusterTime) -> Self {
        Self(value)
    }
}

impl AsRef<ClusterTime> for ClusterTimeT {
    fn as_ref(&self) -> &ClusterTime {
        &self.0
    }
}
