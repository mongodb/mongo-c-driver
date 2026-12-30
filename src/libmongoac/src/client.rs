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

use mongodb::Client;
use mongodb::options::{
    BulkWriteOptions,
    ClientOptions,
    DriverInfo,
    ListDatabasesOptions,
    SessionOptions,
    WriteModel,
};
use mongodb::results::SummaryBulkWriteResult;

use crate::bulk_write_options::BulkWriteOptionsT;
use crate::bulk_write_result::BulkWriteResultT;
use crate::client_options::ClientOptionsT;
use crate::client_session::ClientSessionT;
use crate::database::DatabaseT;
use crate::database_options::DatabaseOptionsT;
use crate::driver_info::DriverInfoT;
use crate::error::{ErrorCodeT, ErrorT};
use crate::future::FutureT;
use crate::list_databases_options::ListDatabasesOptionsT;
use crate::private::macros::*;
use crate::runtime::{RuntimeAware, RuntimeT};
use crate::session_options::SessionOptionsT;
use crate::string::{StringArrayT, StringViewT};
use crate::version::{MONGOAC_BUILD_PLATFORM, MONGOAC_VERSION_FULL};
use crate::write_model::WriteModelT;

/// Safely convert the array of `WriteModelT` pointers into a `Vec<&WriteModel>`.
///
/// When `models` is null, `count` is zero, or an element is null, set `error` and early-return
/// from the function via `return Default::default();`.
///
/// Usage:
///
/// ```rust
/// unsafe fn example(
///     models: *const *const WriteModelT,
///     count: usize,
///     error: Option<&mut ErrorT>,
/// ) -> R {
///     let models: Vec<&WriteModel> = safe_write_models_with_error!(models, count, error);
///     assert_eq!(models.len(), count);
/// }
/// ```
///
/// Preconditions:
///
/// - `models` must either be null or a valid pointer to an array of at least `count` elements.
/// - All not-null elements must be valid pointer to a `WriteModelT`.
/// - All not-null elements must not be mutably accessed concurrently by any other function.
/// - `error` must be null or in its default state (cleared).
macro_rules! safe_write_models_with_error {
    ($models:expr, $count:expr, $error:expr) => {{
        use crate::private::safety::{AsSafeRefs as _, invalid_argument};

        let models: *const *const WriteModelT = $models;
        let count: usize = $count;
        if models.is_null() {
            invalid_argument($error, "models array is null");
            return Default::default();
        }
        if count == 0 {
            invalid_argument($error, "models array is empty");
            return Default::default();
        }

        match unsafe { (models, count).as_safe_refs() } {
            Ok(models) => models,
            Err(error) => {
                invalid_argument($error, error.message(stringify!($models)));
                return Default::default();
            }
        }
    }};
}

/// Safely convert the array of `WriteModelT` pointers into a `Vec<WriteModel>`.
///
/// All not-null elements are unconditionally taken ownership of before any further validation.
///
/// When `models` is null, `count` is zero, or an element is null, set `error` and early-return
/// from the function via `return Default::default();`.
///
/// Usage:
///
/// ```rust
/// unsafe fn example(
///     models: *const *mut WriteModelT,
///     count: usize,
///     error: Option<&mut ErrorT>,
/// ) -> R {
///     let models: Vec<WriteModel> = safe_write_models_move_with_error!(models, count, error);
///     assert_eq!(models.len(), count);
/// }
/// ```
///
/// Preconditions:
///
/// - `models` must either be null or a valid pointer to an array of at least `count` elements.
/// - All elements must either be null or valid pointer obtained by `Box<T>::into_raw()` (e.g. via `safe_into_raw!`).
/// - All not-null elements must be exclusively owned by the current function.
/// - All not-null elements must be unique.
/// - `error` must be null or in its default state (cleared).
macro_rules! safe_write_models_move_with_error {
    ($models:expr, $count:expr, $error:expr) => {{
        use crate::private::safety::invalid_argument;

        let models: *const *mut WriteModelT = $models;
        if models.is_null() {
            invalid_argument($error, "models array is null");
            return Default::default();
        }

        let count: usize = $count;
        if count == 0 {
            invalid_argument($error, "models array is empty");
            return Default::default();
        }

        let models: &[*mut WriteModelT] = unsafe { std::slice::from_raw_parts(models, count) };
        let mut ret = Vec::<WriteModel>::with_capacity(count);

        let mut null_index = None;
        for (index, &ptr) in models.iter().enumerate() {
            if ptr.is_null() {
                // Must complete ownership transfer of all not-null elements before any further errors.
                null_index.get_or_insert(index);
            } else {
                // SAFETY: macro preconditions + `ptr.is_null()` check above.
                ret.push(unsafe { *Box::from_raw(ptr) }.into());
            }
        }
        if let Some(index) = null_index {
            invalid_argument(
                $error,
                format!("models array element at index {index}: must not be null"),
            );
            return Default::default();
        }

        ret
    }};
}

#[derive(Clone)]
pub struct ClientT {
    inner: Client,
    runtime: RuntimeT,
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_destroy(client: *mut ClientT) {
    safe_drop!(client);
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_clone(client: *const ClientT) -> *mut ClientT {
    safe_into_raw!(safe_as_ref!(client).clone())
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_new(
    options: *const ClientOptionsT,
    error: *mut ErrorT,
) -> *mut ClientT {
    let error = safe_optional_error_as_mut!(error);
    let options = safe_optional_as_ref!(options);

    safe_into_raw!(safe_result!(ClientT::new(options), error))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_new_with_uri_str(
    uri: StringViewT,
    error: *mut ErrorT,
) -> *mut ClientT {
    let error = safe_optional_error_as_mut!(error);
    let conn_str = safe_string_view_with_error!(uri, error);

    safe_into_raw!(safe_result!(ClientT::new_with_uri_str(conn_str), error))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_new_with_uri_str_async(
    uri: StringViewT,
    error: *mut ErrorT,
) -> *mut FutureT {
    let error = safe_optional_error_as_mut!(error);
    let conn_str = safe_string_view_with_error!(uri, error);

    safe_into_raw!(safe_result!(
        ClientT::new_with_uri_str_async(conn_str),
        error
    ))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_get_database(
    client: *const ClientT,
    name: StringViewT,
    options: *const DatabaseOptionsT,
) -> *mut DatabaseT {
    let client = safe_as_ref!(client);
    let name = safe_string_view!(name);
    let options = safe_optional_as_ref!(options);

    safe_into_raw!(client.get_database(name, options))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_get_default_database(client: *const ClientT) -> *mut DatabaseT {
    match safe_as_ref!(client).get_default_database() {
        Some(db) => safe_into_raw!(db),
        None => std::ptr::null_mut(),
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_append_metadata(
    client: *const ClientT,
    driver_info: DriverInfoT,
    error: *mut ErrorT,
) {
    let error = safe_optional_error_as_mut!(error);
    let client = safe_as_ref_with_error!(client, error);

    safe_result!(
        client.append_metadata_strings(
            safe_string_view_with_error!(driver_info.name, error),
            safe_optional_string_view_with_error!(driver_info.version, error),
            safe_optional_string_view_with_error!(driver_info.platform, error)
        ),
        error
    );
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_bulk_write(
    client: *const ClientT,
    session: *mut ClientSessionT,
    models: *const *const WriteModelT,
    count: usize,
    options: *const BulkWriteOptionsT,
    error: *mut ErrorT,
) -> *mut BulkWriteResultT {
    let error = safe_optional_error_as_mut!(error);
    let client = safe_as_ref_with_error!(client, error);
    let session = safe_optional_as_mut!(session);
    let models = safe_write_models_with_error!(models, count, error);
    let options = safe_optional_as_ref!(options);

    safe_into_raw!(
        safe_result!(
            client.bulk_write(session, models.into_iter().cloned().collect(), options),
            error
        )
        .into()
    )
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_bulk_write_async(
    client: *const ClientT,
    session: *mut ClientSessionT,
    models: *const *const WriteModelT,
    count: usize,
    options: *const BulkWriteOptionsT,
) -> *mut FutureT {
    let client = safe_as_ref!(client);
    let session = safe_optional_as_mut!(session);
    let models = safe_write_models_with_error!(models, count, None);
    let options = safe_optional_as_ref!(options);

    safe_into_raw!(client.bulk_write_async(session, models.into_iter().cloned().collect(), options))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_bulk_write_move(
    client: *const ClientT,
    session: *mut ClientSessionT,
    models: *const *mut WriteModelT,
    count: usize,
    options: *const BulkWriteOptionsT,
    error: *mut ErrorT,
) -> *mut BulkWriteResultT {
    let error = safe_optional_error_as_mut!(error);

    // This MUST come first to guarantee successful ownership transfer before any subsequent potential error.
    let models = safe_write_models_move_with_error!(models, count, error);

    let client = safe_as_ref_with_error!(client, error);
    let session = safe_optional_as_mut!(session);
    let options = safe_optional_as_ref!(options);

    safe_into_raw!(safe_result!(client.bulk_write(session, models, options), error).into())
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_bulk_write_move_async(
    client: *const ClientT,
    session: *mut ClientSessionT,
    models: *const *mut WriteModelT,
    count: usize,
    options: *const BulkWriteOptionsT,
) -> *mut FutureT {
    // This MUST come first to guarantee successful ownership transfer before any subsequent potential error.
    let models = safe_write_models_move_with_error!(models, count, None);

    let client = safe_as_ref!(client);
    let session = safe_optional_as_mut!(session);
    let options = safe_optional_as_ref!(options);

    safe_into_raw!(client.bulk_write_async(session, models, options))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_list_database_names(
    client: *const ClientT,
    session: *mut ClientSessionT,
    options: *const ListDatabasesOptionsT,
    error: *mut ErrorT,
) -> StringArrayT {
    let error = safe_optional_error_as_mut!(error);
    let client = safe_as_ref_with_error!(client, error);
    let session = safe_optional_as_mut!(session);
    let options = safe_optional_as_ref!(options);

    safe_result!(client.list_database_names(session, options), error).into()
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_list_database_names_async(
    client: *const ClientT,
    session: *mut ClientSessionT,
    options: *const ListDatabasesOptionsT,
) -> *mut FutureT {
    let client = safe_as_ref!(client);
    let session = safe_optional_as_mut!(session);
    let options = safe_optional_as_ref!(options);

    safe_into_raw!(client.list_database_names_async(session, options))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_shutdown(client: *mut ClientT) {
    safe_as_mut!(client).shutdown();
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_shutdown_async(client: *mut ClientT) -> *mut FutureT {
    safe_into_raw!(safe_as_mut!(client).shutdown_async())
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_start_session(
    client: *const ClientT,
    options: *const SessionOptionsT,
    error: *mut ErrorT,
) -> *mut ClientSessionT {
    let error = safe_optional_error_as_mut!(error);
    let client = safe_as_ref_with_error!(client, error);
    let options = safe_optional_as_ref!(options);

    safe_into_raw!(safe_result!(client.start_session(options), error))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_start_session_async(
    client: *const ClientT,
    options: *const SessionOptionsT,
) -> *mut FutureT {
    let client = safe_as_ref!(client);
    let options = safe_optional_as_ref!(options);

    safe_into_raw!(client.start_session_async(options))
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_get_runtime(client: *const ClientT) -> *mut RuntimeT {
    safe_into_raw!(safe_as_ref!(client).get_runtime())
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_get_runtime_address(client: *const ClientT) -> usize {
    safe_as_ref!(client).get_runtime_address()
}

impl ClientT {
    fn new(options: Option<&ClientOptionsT>) -> Result<ClientT, ErrorT> {
        // Runtime Error (mongoac)
        let runtime = RuntimeT::new().map_err(|e| ErrorT::MongoAC {
            code: ErrorCodeT::RuntimeError,
            message: Some(format!("runtime creation failed: {e}")),
        })?;

        // Ensure background task spawned by `Client::with_options()` are associated with this runtime.
        let _guard = runtime.enter();

        // Options Error (rust)
        let client = with_driver_info(
            options.map_or_else(ClientOptions::default, Into::into),
            Client::with_options,
        )?;

        Ok(ClientT {
            runtime,
            inner: client,
        })
    }

    fn new_with_uri_str(uri: &str) -> Result<ClientT, ErrorT> {
        // Runtime Error (mongoac)
        let rt = RuntimeT::new().map_err(|e| ErrorT::MongoAC {
            code: ErrorCodeT::RuntimeError,
            message: Some(format!("runtime creation failed: {e}")),
        })?;

        let runtime = rt.clone();

        rt.block_on(async {
            // Parsing Error (rust)
            let options = ClientOptions::parse(uri).await?;

            // Options Error (rust)
            let client = with_driver_info(options, Client::with_options)?;

            Ok(ClientT {
                runtime,
                inner: client,
            })
        })
    }

    fn new_with_uri_str_async(uri: &str) -> Result<FutureT, ErrorT> {
        // Runtime Error (mongoac)
        let rt = RuntimeT::new().map_err(|e| ErrorT::MongoAC {
            code: ErrorCodeT::RuntimeError,
            message: Some(format!("runtime creation failed: {e}")),
        })?;

        let runtime = rt.downgrade();
        let conn_str = uri.to_owned();

        let handle = rt.spawn(async move {
            // Parsing Error (rust)
            let options = ClientOptions::parse(conn_str).await?;

            // Options Error (rust)
            let client = with_driver_info(options, Client::with_options)?;

            Ok(ClientT {
                runtime: RuntimeT::upgrade(&runtime),
                inner: client,
            })
        });

        Ok(FutureT::new(rt, handle))
    }

    fn get_database(&self, name: &str, options: Option<&DatabaseOptionsT>) -> DatabaseT {
        DatabaseT::new(&self.inner, self.runtime.clone(), name, options)
    }

    #[must_use]
    fn get_default_database(&self) -> Option<DatabaseT> {
        self.inner
            .default_database()
            .map(|db| DatabaseT::new(&self.inner, self.runtime.clone(), db.name(), None))
    }

    fn append_metadata_strings(
        &self,
        name: &str,
        version: Option<&str>,
        platform: Option<&str>,
    ) -> Result<(), ErrorT> {
        let driver_info = DriverInfo::builder()
            .name(name.to_owned())
            .version(version.map(str::to_owned))
            .platform(platform.map(str::to_owned))
            .build();

        self.inner.append_metadata(driver_info).map_err(Into::into)
    }

    fn bulk_write(
        &self,
        session: Option<&mut ClientSessionT>,
        models: Vec<WriteModel>,
        options: Option<&BulkWriteOptionsT>,
    ) -> Result<SummaryBulkWriteResult, ErrorT> {
        self.runtime.block_on(async {
            session_op!(
                self.inner
                    .bulk_write(models)
                    .with_options(options.map(Into::into)),
                session
            )
        })
    }

    fn bulk_write_async(
        &self,
        session: Option<&mut ClientSessionT>,
        models: Vec<WriteModel>,
        options: Option<&BulkWriteOptionsT>,
    ) -> FutureT {
        let client = self.inner.clone();
        let session = session.map(|s| s.state());
        let options: Option<BulkWriteOptions> = options.map(Into::into);

        self.spawn::<SummaryBulkWriteResult>(async move {
            session_op!(client.bulk_write(models).with_options(options), session)
        })
    }

    fn list_database_names(
        &self,
        session: Option<&mut ClientSessionT>,
        options: Option<&ListDatabasesOptionsT>,
    ) -> Result<Vec<String>, ErrorT> {
        self.runtime.block_on(async {
            session_op!(
                self.inner
                    .list_database_names()
                    .with_options(options.map(Into::into)),
                session
            )
        })
    }

    fn list_database_names_async(
        &self,
        session: Option<&mut ClientSessionT>,
        options: Option<&ListDatabasesOptionsT>,
    ) -> FutureT {
        let client = self.inner.clone();
        let session = session.map(|s| s.state());
        let options: Option<ListDatabasesOptions> = options.map(Into::into);

        self.spawn::<Vec<String>>(async move {
            session_op!(client.list_database_names().with_options(options), session)
        })
    }

    fn shutdown(&mut self) {
        let client = self.inner.clone(); // Avoid consuming `self.inner`.

        self.runtime.block_on(async {
            client.shutdown().await;
        });
    }

    fn shutdown_async(&mut self) -> FutureT {
        let client = self.inner.clone();

        self.spawn::<()>(async move {
            client.shutdown().await;
            Ok(())
        })
    }

    fn start_session(&self, options: Option<&SessionOptionsT>) -> Result<ClientSessionT, ErrorT> {
        self.runtime.block_on(async {
            self.inner
                .start_session()
                .with_options(options.map(Into::into))
                .await
                .map_err(ErrorT::from)
                .map(|session| ClientSessionT::new(session, self.get_runtime()))
        })
    }

    fn start_session_async(&self, options: Option<&SessionOptionsT>) -> FutureT {
        let client = self.inner.clone();
        let runtime = self.runtime.downgrade();
        let options: Option<SessionOptions> = options.map(Into::into);

        self.spawn::<ClientSessionT>(async move {
            client
                .start_session()
                .with_options(options)
                .await
                .map_err(ErrorT::from)
                .map(|session| ClientSessionT::new(session, RuntimeT::upgrade(&runtime)))
        })
    }

    // TODO: list_databases
    // TODO: read_concern
    // TODO: selection_criteria
    // TODO: watch
    // TODO: write_concern

    pub(crate) fn new_from_client(client: Client, runtime: RuntimeT) -> Self {
        ClientT {
            inner: client,
            runtime,
        }
    }
}

impl RuntimeAware for ClientT {
    fn runtime(&self) -> &RuntimeT {
        &self.runtime
    }
}

fn with_driver_info<Fn>(
    mut opts: ClientOptions,
    new_with_options: Fn,
) -> mongodb::error::Result<Client>
where
    Fn: FnOnce(ClientOptions) -> mongodb::error::Result<Client>,
{
    // Save user driver info to append after mongoac's driver info.
    let user_driver_info = opts.driver_info.take();

    // Append mongoac's driver info before user driver info.
    opts.driver_info = Some(build_driver_info());

    // Construct the client with `opts`.
    let client = new_with_options(opts)?;

    // Append user driver info after mongoac's driver info.
    if let Some(user_driver_info) = user_driver_info {
        client.append_metadata(user_driver_info)?;
    }

    Ok(client)
}

fn build_driver_info() -> DriverInfo {
    DriverInfo::builder()
        .name("mongoac".to_string())
        .version(Some(MONGOAC_VERSION_FULL.into()))
        .platform(Some(MONGOAC_BUILD_PLATFORM.into()))
        .build()
}
