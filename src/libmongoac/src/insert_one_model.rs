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

use crate::bson::{BsonT, BsonViewT};
use crate::error::ErrorT;
use crate::namespace::NamespaceViewT;
use crate::private::macros::*;

use mongodb::Namespace;
use mongodb::bson::{Document, RawDocument, RawDocumentBuf};
use mongodb::options::InsertOneModel;
use mongodb::options::WriteModel;

#[derive(Clone)]
pub struct InsertOneModelT(InsertOneModel);

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_insert_one_model_destroy(model: *mut InsertOneModelT) {
    safe_drop!(model);
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_insert_one_model_clone(
    model: *const InsertOneModelT,
) -> *mut InsertOneModelT {
    safe_into_raw!(safe_as_ref!(model).clone())
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_insert_one_model_new(
    ns: NamespaceViewT,
    document: BsonViewT,
    error: *mut ErrorT,
) -> *mut InsertOneModelT {
    let error = safe_optional_error_as_mut!(error);
    let namespace = safe_namespace_view_with_error!(ns, error);
    let document = safe_bson_view_with_error!(document, error);

    safe_into_raw!(safe_result!(
        InsertOneModelT::new(namespace, document),
        error
    ))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_insert_one_model_get_document(
    model: *const InsertOneModelT,
    error: *mut ErrorT,
) -> BsonT {
    let error = safe_optional_error_as_mut!(error);
    let model = safe_as_ref_with_error!(model, error);

    safe_result!(model.get_document(), error).into()
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_insert_one_model_get_namespace(
    model: *const InsertOneModelT,
) -> NamespaceViewT {
    (&safe_as_ref!(model).0.namespace).into()
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_insert_one_model_set_document(
    model: *mut InsertOneModelT,
    v: BsonViewT,
    error: *mut ErrorT,
) {
    let error = safe_optional_error_as_mut!(error);
    let model = safe_as_mut_with_error!(model, error);
    let v = safe_bson_view_with_error!(v, error);

    safe_result!(model.set_document(v), error);
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_insert_one_model_set_namespace(
    model: *mut InsertOneModelT,
    v: NamespaceViewT,
) {
    safe_as_mut!(model).0.namespace =
        mongodb::Namespace::new(safe_string_view!(v.db), safe_string_view!(v.coll));
}

impl InsertOneModelT {
    fn new(namespace: Namespace, document: &RawDocument) -> Result<Self, ErrorT> {
        let document = Document::try_from(document)?;

        Ok(InsertOneModelT(
            InsertOneModel::builder()
                .namespace(namespace)
                .document(document)
                .build(),
        ))
    }

    fn get_document(&self) -> Result<RawDocumentBuf, ErrorT> {
        Ok(RawDocumentBuf::try_from(&self.0.document)?)
    }

    fn set_document(&mut self, v: &RawDocument) -> Result<(), ErrorT> {
        self.0.document = Document::try_from(v)?;
        Ok(())
    }
}

impl From<InsertOneModelT> for WriteModel {
    fn from(model: InsertOneModelT) -> Self {
        model.0.into()
    }
}

impl From<&InsertOneModelT> for WriteModel {
    fn from(model: &InsertOneModelT) -> Self {
        model.0.clone().into()
    }
}
