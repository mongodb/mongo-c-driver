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
use crate::client::ClientT;
use crate::cluster_time::ClusterTimeT;
use crate::error::ErrorT;
use crate::future::FutureT;
use crate::private::macros::*;
use crate::runtime::{RuntimeAware, RuntimeT};
use crate::transaction_options::TransactionOptionsT;

use mongodb::ClientSession;
use mongodb::bson::{Bson, RawBsonRef, RawDocumentBuf};
use mongodb::options::TransactionOptions;

use std::sync::Arc;
use tokio::sync::{Mutex, MutexGuard};

#[derive(Clone)]
pub struct ClientSessionT {
    state: ClientSessionState,
    runtime: RuntimeT,
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_destroy(session: *mut ClientSessionT) {
    safe_drop!(session);
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_clone(
    session: *const ClientSessionT,
) -> *mut ClientSessionT {
    safe_into_raw!(safe_as_ref!(session).clone())
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_get_client(
    session: *const ClientSessionT,
) -> *mut ClientT {
    safe_into_raw!(safe_as_ref!(session).get_client())
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_get_id(
    session: *const ClientSessionT,
    error: *mut ErrorT,
) -> BsonT {
    let error = safe_optional_error_as_mut!(error);
    let session = safe_as_ref_with_error!(session, error);

    safe_result!(session.get_id(), error).into()
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_abort_transaction(
    session: *mut ClientSessionT,
    error: *mut ErrorT,
) {
    let error = safe_optional_error_as_mut!(error);
    let session = safe_as_mut_with_error!(session, error);

    safe_result!(session.abort_transaction(), error);
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_abort_transaction_async(
    session: *mut ClientSessionT,
) -> *mut FutureT {
    safe_into_raw!(safe_as_mut!(session).abort_transaction_async())
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_advance_cluster_time(
    session: *mut ClientSessionT,
    v: *const ClusterTimeT,
) {
    let session = safe_as_mut!(session);
    let time = safe_as_ref!(v);

    session.quick_lock().advance_cluster_time(time.as_ref());
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_advance_operation_time_document(
    session: *mut ClientSessionT,
    v: BsonViewT,
    error: *mut ErrorT,
) {
    let error = safe_optional_error_as_mut!(error);
    let session = safe_as_mut_with_error!(session, error);

    let RawBsonRef::Timestamp(time) = safe_bvt_with_error!(v, error) else {
        crate::private::safety::invalid_argument(error, "v: must be a timestamp");
        return;
    };

    session.quick_lock().advance_operation_time(time);
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_commit_transaction(
    session: *mut ClientSessionT,
    error: *mut ErrorT,
) {
    let error = safe_optional_error_as_mut!(error);
    let session = safe_as_mut_with_error!(session, error);

    safe_result!(session.commit_transaction(), error);
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_commit_transaction_async(
    session: *mut ClientSessionT,
) -> *mut FutureT {
    safe_into_raw!(safe_as_mut!(session).commit_transaction_async())
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_get_cluster_time(
    session: *const ClientSessionT,
) -> *mut ClusterTimeT {
    let session = safe_as_ref!(session);

    let Some(time) = session.quick_lock().cluster_time().cloned() else {
        return std::ptr::null_mut();
    };

    safe_into_raw!(ClusterTimeT::from(time))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_get_operation_time_as_document(
    session: *const ClientSessionT,
    error: *mut ErrorT,
) -> BsonT {
    let error = safe_optional_error_as_mut!(error);
    let session = safe_as_ref_with_error!(session, error);

    let Some(v) = session.quick_lock().operation_time() else {
        return BsonT::default();
    };

    safe_result_bvt!(&Bson::Timestamp(v), error)
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_get_snapshot_time_as_document(
    session: *const ClientSessionT,
    error: *mut ErrorT,
) -> BsonT {
    let error = safe_optional_error_as_mut!(error);
    let session = safe_as_ref_with_error!(session, error);

    let Some(v) = session.quick_lock().snapshot_time() else {
        return BsonT::default();
    };

    safe_result_bvt!(&Bson::Timestamp(v), error)
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_start_transaction(
    session: *mut ClientSessionT,
    options: *const TransactionOptionsT,
    error: *mut ErrorT,
) {
    let error = safe_optional_error_as_mut!(error);
    let session = safe_as_mut_with_error!(session, error);
    let options = safe_optional_as_ref!(options);

    safe_result!(session.start_transaction(options), error);
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_start_transaction_async(
    session: *mut ClientSessionT,
    options: *const TransactionOptionsT,
) -> *mut FutureT {
    let session = safe_as_mut!(session);
    let options = safe_optional_as_ref!(options);

    safe_into_raw!(session.start_transaction_async(options))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_get_runtime(
    session: *const ClientSessionT,
) -> *mut RuntimeT {
    safe_into_raw!(safe_as_ref!(session).get_runtime())
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_session_get_runtime_address(
    session: *const ClientSessionT,
) -> usize {
    safe_as_ref!(session).get_runtime_address()
}

pub(crate) type ClientSessionState = Arc<Mutex<ClientSession>>;

impl ClientSessionT {
    #[must_use]
    pub(crate) fn new(session: ClientSession, runtime: RuntimeT) -> Self {
        Self {
            state: Arc::new(Mutex::new(session)),
            runtime,
        }
    }

    #[must_use]
    fn get_client(&self) -> ClientT {
        ClientT::new_from_client(self.quick_lock().client(), self.runtime.clone())
    }

    fn get_id(&self) -> mongodb::bson::error::Result<RawDocumentBuf> {
        RawDocumentBuf::try_from(self.quick_lock().id())
    }

    fn abort_transaction(&mut self) -> Result<(), ErrorT> {
        self.runtime.block_on(async {
            self.lock()
                .await
                .abort_transaction()
                .await
                .map_err(Into::into)
        })
    }

    fn abort_transaction_async(&mut self) -> FutureT {
        let state = self.state();

        self.spawn::<()>(async move {
            state
                .lock()
                .await
                .abort_transaction()
                .await
                .map_err(Into::into)
        })
    }

    fn commit_transaction(&mut self) -> Result<(), ErrorT> {
        self.runtime.block_on(async {
            self.lock()
                .await
                .commit_transaction()
                .await
                .map_err(Into::into)
        })
    }

    fn commit_transaction_async(&mut self) -> FutureT {
        let state = self.state();

        self.spawn::<()>(async move {
            state
                .lock()
                .await
                .commit_transaction()
                .await
                .map_err(Into::into)
        })
    }

    fn start_transaction(&mut self, options: Option<&TransactionOptionsT>) -> Result<(), ErrorT> {
        self.runtime.block_on(async {
            self.lock()
                .await
                .start_transaction()
                .with_options(options.map(Into::into))
                .await
                .map_err(Into::into)
        })
    }

    fn start_transaction_async(&mut self, options: Option<&TransactionOptionsT>) -> FutureT {
        let state = self.state();
        let options: Option<TransactionOptions> = options.map(Into::into);

        self.spawn::<()>(async move {
            state
                .lock()
                .await
                .start_transaction()
                .with_options(options)
                .await
                .map_err(Into::into)
        })
    }

    pub(crate) fn state(&self) -> ClientSessionState {
        self.state.clone()
    }

    /// This lock acquisition is unlikely to be contended given normal usage patterns.
    pub(crate) async fn lock(&self) -> MutexGuard<'_, ClientSession> {
        self.state.lock().await
    }

    /// Only block on the runtime when the lock cannot be immediately acquired.
    fn quick_lock(&self) -> MutexGuard<'_, ClientSession> {
        self.state
            .try_lock()
            .unwrap_or_else(|_| self.runtime.block_on(self.lock()))
    }
}

impl RuntimeAware for ClientSessionT {
    fn runtime(&self) -> &RuntimeT {
        &self.runtime
    }
}

#[macro_export]
macro_rules! session_op {
    ($op:expr, $session:expr) => {{
        let session = $session;
        let ret: Result<_, $crate::error::ErrorT> =
            match $crate::client_session::AsSessionMutex::as_session_mutex(&session) {
                Some(state) => $op
                    .session(&mut *state.lock().await)
                    .await
                    .map_err(Into::into),
                None => $op.await.map_err(Into::into),
            };
        ret
    }};
    ($op:expr, $session:expr, as_raw) => {{
        let session = $session;
        let ret: Result<mongodb::bson::RawDocumentBuf, $crate::error::ErrorT> =
            match $crate::client_session::AsSessionMutex::as_session_mutex(&session) {
                Some(state) => $op
                    .session(&mut *state.lock().await)
                    .as_raw()
                    .await
                    .map_err(Into::into),
                None => $op.as_raw().await.map_err(Into::into),
            };
        ret
    }};
}

pub(crate) trait AsSessionMutex {
    fn as_session_mutex(&self) -> Option<&Mutex<ClientSession>>;
}

impl AsSessionMutex for Option<&mut ClientSessionT> {
    fn as_session_mutex(&self) -> Option<&Mutex<ClientSession>> {
        self.as_deref().map(|session| session.state.as_ref())
    }
}

impl AsSessionMutex for Option<ClientSessionState> {
    fn as_session_mutex(&self) -> Option<&Mutex<ClientSession>> {
        self.as_deref()
    }
}
