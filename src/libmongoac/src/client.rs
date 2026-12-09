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

use mongodb::Client;
use mongodb::options::{ClientOptions, DriverInfo, ListDatabasesOptions, SessionOptions};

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
pub extern "C" fn mongoac_client_warm_connection_pool(client: *const ClientT) {
    safe_as_ref!(client).warm_connection_pool();
}

#[unsafe(no_mangle)]
pub extern "C" fn mongoac_client_warm_connection_pool_async(
    client: *const ClientT,
) -> *mut FutureT {
    safe_into_raw!(safe_as_ref!(client).warm_connection_pool_async())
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

    fn warm_connection_pool(&self) {
        let client = self.inner.clone();

        self.runtime.block_on(async {
            client.warm_connection_pool().await;
        });
    }

    fn warm_connection_pool_async(&self) -> FutureT {
        let client = self.inner.clone();

        self.spawn::<()>(async move {
            client.warm_connection_pool().await;
            Ok(())
        })
    }

    // TODO: bulk_write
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
