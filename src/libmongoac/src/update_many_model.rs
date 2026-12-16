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

use mongodb::options::UpdateManyModel;
use mongodb::options::WriteModel;

#[derive(Clone)]
pub struct UpdateManyModelT(UpdateManyModel);

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_update_many_model_destroy(model: *mut UpdateManyModelT) {
    safe_drop!(model);
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_update_many_model_clone(
    model: *const UpdateManyModelT,
) -> *mut UpdateManyModelT {
    safe_into_raw!(safe_as_ref!(model).clone())
}

// TODO

impl From<UpdateManyModelT> for WriteModel {
    fn from(model: UpdateManyModelT) -> Self {
        model.0.into()
    }
}

impl From<&UpdateManyModelT> for WriteModel {
    fn from(model: &UpdateManyModelT) -> Self {
        model.0.clone().into()
    }
}
