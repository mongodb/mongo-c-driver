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

use crate::string::{StringT, StringViewT, mongoac_string_destroy};

use mongodb::Namespace;

#[repr(C)]
#[derive(Default)]
pub struct NamespaceT {
    pub db: StringT,
    pub coll: StringT,
}

#[repr(C)]
#[derive(Default)]
pub struct NamespaceViewT {
    pub db: StringViewT,
    pub coll: StringViewT,
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_namespace_destroy(ns: NamespaceT) {
    mongoac_string_destroy(ns.db);
    mongoac_string_destroy(ns.coll);
}

impl From<Namespace> for NamespaceT {
    fn from(ns: Namespace) -> Self {
        Self {
            db: ns.db.into(),
            coll: ns.coll.into(),
        }
    }
}

impl From<&Namespace> for NamespaceViewT {
    fn from(ns: &Namespace) -> Self {
        Self {
            db: (&ns.db).into(),
            coll: (&ns.coll).into(),
        }
    }
}
