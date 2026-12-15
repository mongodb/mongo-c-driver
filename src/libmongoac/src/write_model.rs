// Copyright 2009-present MongoDB, Inc.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
// http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

use crate::delete_many_model::DeleteManyModelT;
use crate::delete_one_model::DeleteOneModelT;
use crate::insert_one_model::InsertOneModelT;
use crate::private::macros::*;
use crate::private::safety::{AsSafeRef, AsSafeRefs};
use crate::replace_one_model::ReplaceOneModelT;
use crate::update_many_model::UpdateManyModelT;
use crate::update_one_model::UpdateOneModelT;

use mongodb::options::{
    DeleteManyModel, DeleteOneModel, InsertOneModel, ReplaceOneModel, UpdateManyModel,
    UpdateOneModel, WriteModel,
};

#[derive(Clone)]
pub struct WriteModelT(WriteModel);

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_destroy(model: *mut WriteModelT) {
    safe_drop!(model);
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_clone(model: *const WriteModelT) -> *mut WriteModelT {
    safe_into_raw!(safe_as_ref!(model).clone())
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_from_delete_many(
    model: *const DeleteManyModelT,
) -> *mut WriteModelT {
    safe_into_raw!(WriteModelT(safe_as_ref!(model).into()))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_from_delete_many_move(
    model: *mut DeleteManyModelT,
) -> *mut WriteModelT {
    safe_into_raw!(WriteModelT(safe_from_raw!(model).into()))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_from_delete_one(
    model: *const DeleteOneModelT,
) -> *mut WriteModelT {
    safe_into_raw!(WriteModelT(safe_as_ref!(model).into()))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_from_delete_one_move(
    model: *mut DeleteOneModelT,
) -> *mut WriteModelT {
    safe_into_raw!(WriteModelT(safe_from_raw!(model).into()))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_from_insert_one(
    model: *const InsertOneModelT,
) -> *mut WriteModelT {
    safe_into_raw!(WriteModelT(safe_as_ref!(model).into()))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_from_insert_one_move(
    model: *mut InsertOneModelT,
) -> *mut WriteModelT {
    safe_into_raw!(WriteModelT(safe_from_raw!(model).into()))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_from_replace_one(
    model: *const ReplaceOneModelT,
) -> *mut WriteModelT {
    safe_into_raw!(WriteModelT(safe_as_ref!(model).into()))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_from_replace_one_move(
    model: *mut ReplaceOneModelT,
) -> *mut WriteModelT {
    safe_into_raw!(WriteModelT(safe_from_raw!(model).into()))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_from_update_many(
    model: *const UpdateManyModelT,
) -> *mut WriteModelT {
    safe_into_raw!(WriteModelT(safe_as_ref!(model).into()))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_from_update_many_move(
    model: *mut UpdateManyModelT,
) -> *mut WriteModelT {
    safe_into_raw!(WriteModelT(safe_from_raw!(model).into()))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_from_update_one(
    model: *const UpdateOneModelT,
) -> *mut WriteModelT {
    safe_into_raw!(WriteModelT(safe_as_ref!(model).into()))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_from_update_one_move(
    model: *mut UpdateOneModelT,
) -> *mut WriteModelT {
    safe_into_raw!(WriteModelT(safe_from_raw!(model).into()))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_get_delete_many(
    model: *const WriteModelT,
) -> *const DeleteManyModelT {
    let WriteModel::DeleteMany(v) = &safe_as_ref!(model).0 else {
        return std::ptr::null_mut();
    };

    safe_ptr_from_ref!(v, DeleteManyModel)
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_get_delete_one(
    model: *const WriteModelT,
) -> *const DeleteOneModelT {
    let WriteModel::DeleteOne(v) = &safe_as_ref!(model).0 else {
        return std::ptr::null_mut();
    };

    safe_ptr_from_ref!(v, DeleteOneModel)
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_get_insert_one(
    model: *const WriteModelT,
) -> *const InsertOneModelT {
    let WriteModel::InsertOne(v) = &safe_as_ref!(model).0 else {
        return std::ptr::null_mut();
    };

    safe_ptr_from_ref!(v, InsertOneModel)
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_get_replace_one(
    model: *const WriteModelT,
) -> *const ReplaceOneModelT {
    let WriteModel::ReplaceOne(v) = &safe_as_ref!(model).0 else {
        return std::ptr::null_mut();
    };

    safe_ptr_from_ref!(v, ReplaceOneModel)
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_get_update_many(
    model: *const WriteModelT,
) -> *const UpdateManyModelT {
    let WriteModel::UpdateMany(v) = &safe_as_ref!(model).0 else {
        return std::ptr::null_mut();
    };

    safe_ptr_from_ref!(v, UpdateManyModel)
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_write_model_get_update_one(
    model: *const WriteModelT,
) -> *const UpdateOneModelT {
    let WriteModel::UpdateOne(v) = &safe_as_ref!(model).0 else {
        return std::ptr::null_mut();
    };

    safe_ptr_from_ref!(v, UpdateOneModel)
}

impl From<WriteModelT> for WriteModel {
    fn from(model: WriteModelT) -> Self {
        model.0
    }
}
impl AsRef<WriteModel> for WriteModelT {
    fn as_ref(&self) -> &WriteModel {
        &self.0
    }
}

impl AsSafeRef for *const WriteModelT {
    type Element = WriteModelT;
    type T = WriteModel;
    type Error = std::fmt::Error;

    const TYPE_NAME: &'static str = "write model";

    fn fields(&self) -> (*const Self::Element, usize) {
        (*self, usize::from(!self.is_null()))
    }

    fn validate(elements: &[Self::Element]) -> Result<&Self::T, Self::Error> {
        elements.first().map(AsRef::as_ref).ok_or(std::fmt::Error)
    }
}

impl AsSafeRefs for (*const *const WriteModelT, usize) {
    type T = *const WriteModelT;

    fn fields(&self) -> (*const Self::T, usize) {
        *self
    }
}
