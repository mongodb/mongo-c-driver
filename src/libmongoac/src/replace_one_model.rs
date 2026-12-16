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

use mongodb::options::ReplaceOneModel;
use mongodb::options::WriteModel;

#[derive(Clone)]
pub struct ReplaceOneModelT(ReplaceOneModel);

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_replace_one_model_destroy(model: *mut ReplaceOneModelT) {
    safe_drop!(model);
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_replace_one_model_clone(
    model: *const ReplaceOneModelT,
) -> *mut ReplaceOneModelT {
    safe_into_raw!(safe_as_ref!(model).clone())
}

// TODO

impl From<ReplaceOneModelT> for WriteModel {
    fn from(model: ReplaceOneModelT) -> Self {
        model.0.into()
    }
}

impl From<&ReplaceOneModelT> for WriteModel {
    fn from(model: &ReplaceOneModelT) -> Self {
        model.0.clone().into()
    }
}
