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

#include <mongoac/client_session.h>

//

#include <mongoac/test/bson.hh>
#include <mongoac/test/client.hh>
#include <mongoac/test/error.hh>
#include <mongoac/test/memory.hh>
#include <mongoac/test/string.hh>

#include <mongoac/client.h>
#include <mongoac/cluster_time.h>
#include <mongoac/collection.h>
#include <mongoac/database.h>
#include <mongoac/error.h>
#include <mongoac/future.h>
#include <mongoac/insert_one_result.h>
#include <mongoac/runtime.h>

#include <bson/bson.h>

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <cstdint>

using mongoac::test::default_uri;
using mongoac::test::doesnotexist_uri;
using mongoac::test::from_mongoac;
using mongoac::test::make_unique;
using mongoac::test::to_bson;
using mongoac::test::to_mongoac;
using mongoac::test::operator""_bson;
using mongoac::test::as_json;
using mongoac::test::operator""_sv;

TEST_CASE("destroy", "[mongoac][client_session]") {
    SECTION("null") {
        mongoac_client_session_destroy(nullptr);
        SUCCEED();
    }
}

TEST_CASE("clone", "[mongoac][client_session]") {
    SECTION("null") {
        CHECK(mongoac_client_session_clone(nullptr) == nullptr);
    }
}

TEST_CASE("get_client", "[mongoac][client_session]") {
    SECTION("null") {
        CHECK(mongoac_client_session_get_client(nullptr) == nullptr);
    }

    SECTION("basic") {
        auto const error = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
        auto const c1 =
            REQUIRE_MAKE_UNIQUE(mongoac_client_new_with_uri_str(doesnotexist_uri(), nullptr), &mongoac_client_destroy);
        auto const session =
            make_unique(mongoac_client_start_session(c1.get(), nullptr, error.get()), &mongoac_client_session_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error.get());

        auto const c2 = REQUIRE_MAKE_UNIQUE(mongoac_client_session_get_client(session.get()), &mongoac_client_destroy);
        CHECK(c2 != nullptr);
        CHECK(c2 != c1);
        CHECK(mongoac_client_get_runtime_address(c2.get()) == mongoac_client_get_runtime_address(c1.get()));
    }
}

TEST_CASE("get_id", "[mongoac][client_session]") {
    SECTION("null") {
        auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
        auto const error = error_owner.get();

        auto const bson = from_mongoac(mongoac_client_session_get_id(nullptr, error));
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK(bson == nullptr);
    }
}

TEST_CASE("get_runtime", "[mongoac][client_session]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null") {
        auto const runtime = make_unique(mongoac_client_session_get_runtime(nullptr), &mongoac_runtime_destroy);
        CHECK(runtime == nullptr);
    }

    SECTION("basic") {
        auto const client =
            REQUIRE_MAKE_UNIQUE(mongoac_client_new_with_uri_str(doesnotexist_uri(), nullptr), &mongoac_client_destroy);
        auto const session = REQUIRE_MAKE_UNIQUE(
            mongoac_client_start_session(client.get(), nullptr, error), &mongoac_client_session_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        auto const address = mongoac_client_get_runtime_address(client.get());
        REQUIRE(address != std::uintptr_t{});

        auto const runtime =
            REQUIRE_MAKE_UNIQUE(mongoac_client_session_get_runtime(session.get()), &mongoac_runtime_destroy);
        CHECK(mongoac_runtime_address(runtime.get()) == address);
    }

    SECTION("unique") {
        auto const c1 =
            REQUIRE_MAKE_UNIQUE(mongoac_client_new_with_uri_str(doesnotexist_uri(), nullptr), &mongoac_client_destroy);
        auto const c2 =
            REQUIRE_MAKE_UNIQUE(mongoac_client_new_with_uri_str(doesnotexist_uri(), nullptr), &mongoac_client_destroy);
        auto const s1 = REQUIRE_MAKE_UNIQUE(
            mongoac_client_start_session(c1.get(), nullptr, error), &mongoac_client_session_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        auto const s2 = REQUIRE_MAKE_UNIQUE(
            mongoac_client_start_session(c2.get(), nullptr, error), &mongoac_client_session_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const r1 = REQUIRE_MAKE_UNIQUE(mongoac_client_session_get_runtime(s1.get()), &mongoac_runtime_destroy);
        auto const r2 = REQUIRE_MAKE_UNIQUE(mongoac_client_session_get_runtime(s2.get()), &mongoac_runtime_destroy);

        CHECK(mongoac_runtime_address(r1.get()) != mongoac_runtime_address(r2.get()));
    }

    SECTION("shared") {
        auto const client =
            REQUIRE_MAKE_UNIQUE(mongoac_client_new_with_uri_str(doesnotexist_uri(), nullptr), &mongoac_client_destroy);
        auto const s1 = REQUIRE_MAKE_UNIQUE(
            mongoac_client_start_session(client.get(), nullptr, error), &mongoac_client_session_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        auto const s2 = REQUIRE_MAKE_UNIQUE(mongoac_client_session_clone(s1.get()), &mongoac_client_session_destroy);

        auto const r1 = REQUIRE_MAKE_UNIQUE(mongoac_client_session_get_runtime(s1.get()), &mongoac_runtime_destroy);
        auto const r2 = REQUIRE_MAKE_UNIQUE(mongoac_client_session_get_runtime(s2.get()), &mongoac_runtime_destroy);

        CHECK(mongoac_runtime_address(r1.get()) == mongoac_runtime_address(r2.get()));
    }
}

TEST_CASE("get_runtime_address", "[mongoac][client_session]") {
    SECTION("null") {
        CHECK(mongoac_client_session_get_runtime_address(nullptr) == std::uintptr_t{});
    }

    SECTION("basic") {
        auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
        auto const error = error_owner.get();
        auto const client =
            REQUIRE_MAKE_UNIQUE(mongoac_client_new_with_uri_str(doesnotexist_uri(), nullptr), &mongoac_client_destroy);
        auto const session = REQUIRE_MAKE_UNIQUE(
            mongoac_client_start_session(client.get(), nullptr, error), &mongoac_client_session_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const address = mongoac_client_get_runtime_address(client.get());
        CHECK(mongoac_client_session_get_runtime_address(session.get()) == address);
    }
}

TEST_CASE("abort_transaction", "[mongoac][client_session]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null") {
        mongoac_client_session_abort_transaction(nullptr, error);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
    }

    SECTION("no transaction") {
        auto const session_owner = make_unique(
            mongoac_client_start_session(
                make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy).get(),
                nullptr,
                error),
            &mongoac_client_session_destroy);
        auto const session = session_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);

        mongoac_client_session_abort_transaction(session, error);

        CHECK_MONGOAC_ERROR_CATEGORY(error, MONGOAC_ERROR_CATEGORY_RUST);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "no transaction started");
    }
}

TEST_CASE("abort_transaction_async", "[mongoac][client_session]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null") {
        CHECK(mongoac_client_session_abort_transaction_async(nullptr) == nullptr);
    }

    SECTION("no transaction") {
        auto const session_owner = make_unique(
            mongoac_client_start_session(
                make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy).get(),
                nullptr,
                error),
            &mongoac_client_session_destroy);
        auto const session = session_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        auto const runtime_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_client_session_get_runtime(session), &mongoac_runtime_destroy);
        auto const runtime = runtime_owner.get();

        auto const future =
            REQUIRE_MAKE_UNIQUE(mongoac_client_session_abort_transaction_async(session), &mongoac_future_destroy);

        mongoac_runtime_block_on(runtime, future.get(), error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        mongoac_future_get_void(future.get(), error);

        CHECK_MONGOAC_ERROR_CATEGORY(error, MONGOAC_ERROR_CATEGORY_RUST);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "no transaction started");
    }
}

TEST_CASE("commit_transaction", "[mongoac][client_session]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null") {
        mongoac_client_session_commit_transaction(nullptr, error);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
    }

    SECTION("no transaction") {
        auto const session_owner = REQUIRE_MAKE_UNIQUE(
            mongoac_client_start_session(
                make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy).get(),
                nullptr,
                error),
            &mongoac_client_session_destroy);
        auto const session = session_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);

        mongoac_client_session_commit_transaction(session, error);

        CHECK_MONGOAC_ERROR_CATEGORY(error, MONGOAC_ERROR_CATEGORY_RUST);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "no transaction started");
    }
}

TEST_CASE("commit_transaction_async", "[mongoac][client_session]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null") {
        CHECK(mongoac_client_session_commit_transaction_async(nullptr) == nullptr);
    }

    SECTION("no transaction") {
        auto const session_owner = REQUIRE_MAKE_UNIQUE(
            mongoac_client_start_session(
                make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy).get(),
                nullptr,
                error),
            &mongoac_client_session_destroy);
        auto const session = session_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        auto const runtime_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_client_session_get_runtime(session), &mongoac_runtime_destroy);
        auto const runtime = runtime_owner.get();

        auto const future =
            REQUIRE_MAKE_UNIQUE(mongoac_client_session_commit_transaction_async(session), &mongoac_future_destroy);

        mongoac_runtime_block_on(runtime, future.get(), error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        mongoac_future_get_void(future.get(), error);

        CHECK_MONGOAC_ERROR_CATEGORY(error, MONGOAC_ERROR_CATEGORY_RUST);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "no transaction started");
    }
}

TEST_CASE("start_transaction", "[mongoac][client_session]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null") {
        mongoac_client_session_start_transaction(nullptr, nullptr, error);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
    }

    SECTION("basic") {
        auto const session_owner = REQUIRE_MAKE_UNIQUE(
            mongoac_client_start_session(
                make_unique(mongoac_client_new_with_uri_str(default_uri(), error), &mongoac_client_destroy).get(),
                nullptr,
                error),
            &mongoac_client_session_destroy);
        auto const session = session_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);

        mongoac_client_session_start_transaction(session, nullptr, error);
        CHECK_MONGOAC_ERROR_OK(error);

        auto const cluster_time =
            make_unique(mongoac_client_session_get_cluster_time(session), &mongoac_cluster_time_destroy);
        auto const operation_time = from_mongoac(mongoac_client_session_get_operation_time_as_document(session, error));
        CHECK_MONGOAC_ERROR_OK(error);
        auto const snapshot_time = from_mongoac(mongoac_client_session_get_snapshot_time_as_document(session, error));
        CHECK_MONGOAC_ERROR_OK(error);

        CHECK(cluster_time == nullptr);
        CHECK(operation_time == nullptr);
        CHECK(snapshot_time == nullptr);
    }
}

TEST_CASE("start_transaction_async", "[mongoac][client_session]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null") {
        CHECK(mongoac_client_session_start_transaction_async(nullptr, nullptr) == nullptr);
    }

    SECTION("basic") {
        auto const session_owner = REQUIRE_MAKE_UNIQUE(
            mongoac_client_start_session(
                make_unique(mongoac_client_new_with_uri_str(default_uri(), error), &mongoac_client_destroy).get(),
                nullptr,
                error),
            &mongoac_client_session_destroy);
        auto const session = session_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        auto const runtime_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_client_session_get_runtime(session), &mongoac_runtime_destroy);
        auto const runtime = runtime_owner.get();

        auto const future = REQUIRE_MAKE_UNIQUE(
            mongoac_client_session_start_transaction_async(session, nullptr), &mongoac_future_destroy);

        mongoac_runtime_block_on(runtime, future.get(), error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        mongoac_future_get_void(future.get(), error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const cluster_time =
            make_unique(mongoac_client_session_get_cluster_time(session), &mongoac_cluster_time_destroy);
        auto const operation_time = from_mongoac(mongoac_client_session_get_operation_time_as_document(session, error));
        CHECK_MONGOAC_ERROR_OK(error);
        auto const snapshot_time = from_mongoac(mongoac_client_session_get_snapshot_time_as_document(session, error));
        CHECK_MONGOAC_ERROR_OK(error);

        CHECK(cluster_time == nullptr);
        CHECK(operation_time == nullptr);
        CHECK(snapshot_time == nullptr);
    }
}

TEST_CASE("get_operation_time_as_document", "[mongoac][client_session]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null") {
        auto const v = from_mongoac(mongoac_client_session_get_operation_time_as_document(nullptr, error));
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK(v == nullptr);
    }

    SECTION("none") {
        auto const session_owner = REQUIRE_MAKE_UNIQUE(
            mongoac_client_start_session(
                make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy).get(),
                nullptr,
                error),
            &mongoac_client_session_destroy);
        auto const session = session_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const v = from_mongoac(mongoac_client_session_get_operation_time_as_document(session, error));
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(v == nullptr);
    }
}

TEST_CASE("get_cluster_time", "[mongoac][client_session]") {
    SECTION("null") {
        CHECK(mongoac_client_session_get_cluster_time(nullptr) == nullptr);
    }

    SECTION("none") {
        auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
        auto const error = error_owner.get();
        auto const session_owner = REQUIRE_MAKE_UNIQUE(
            mongoac_client_start_session(
                make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy).get(),
                nullptr,
                error),
            &mongoac_client_session_destroy);
        auto const session = session_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const v = make_unique(mongoac_client_session_get_cluster_time(session), &mongoac_cluster_time_destroy);
        CHECK(v == nullptr);
    }
}

TEST_CASE("advance_cluster_time", "[mongoac][client_session]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null session") {
        mongoac_client_session_advance_cluster_time(nullptr, nullptr);
        SUCCEED();
    }

    SECTION("null value") {
        auto const session_owner = REQUIRE_MAKE_UNIQUE(
            mongoac_client_start_session(
                make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy).get(),
                nullptr,
                error),
            &mongoac_client_session_destroy);
        auto const session = session_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);

        mongoac_client_session_advance_cluster_time(session, nullptr);
        SUCCEED();
    }

    SECTION("basic") {
        auto const client_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_client_new_with_uri_str(default_uri(), error), &mongoac_client_destroy);
        auto const client = client_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        auto const db_owner = REQUIRE_MAKE_UNIQUE(
            mongoac_client_get_database(client, to_mongoac("mongoac_client_session_advance_cluster_time"), nullptr),
            &mongoac_database_destroy);
        auto const db = db_owner.get();

        auto const coll_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_database_get_collection(db, "coll"_sv, nullptr), &mongoac_collection_destroy);
        auto const coll = coll_owner.get();

        mongoac_database_drop(db, nullptr, nullptr, error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const s1_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_client_start_session(client, nullptr, error), &mongoac_client_session_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        auto const s2_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_client_start_session(client, nullptr, error), &mongoac_client_session_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const s1 = s1_owner.get();
        auto const s2 = s2_owner.get();

        auto const empty_doc = REQUIRE_MAKE_UNIQUE("{}"_bson, &bson_destroy);

        (void)make_unique(
            mongoac_collection_insert_one(coll, s1, to_mongoac(empty_doc.get()), nullptr, error),
            &mongoac_insert_one_result_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        auto const v1 = make_unique(mongoac_client_session_get_cluster_time(s1), &mongoac_cluster_time_destroy);

        (void)make_unique(
            mongoac_collection_insert_one(coll, s1, to_mongoac(empty_doc.get()), nullptr, error),
            &mongoac_insert_one_result_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        auto const v2 = make_unique(mongoac_client_session_get_cluster_time(s1), &mongoac_cluster_time_destroy);

        auto const topology_type = mongoac::test::get_topology_type(client, error);
        REQUIRE_MONGOAC_ERROR_OK(error);
        CHECKED_IF(topology_type == mongoac::test::topology_type::sharded) {
            REQUIRE(v1 != nullptr);
            REQUIRE(v2 != nullptr);
            CHECK(mongoac_cluster_time_cmp(v1.get(), v2.get()) < 0);

            auto const t0 = make_unique(mongoac_client_session_get_cluster_time(s2), &mongoac_cluster_time_destroy);
            REQUIRE(t0 == nullptr);

            mongoac_client_session_advance_cluster_time(s2, v1.get());
            auto const t1 = make_unique(mongoac_client_session_get_cluster_time(s2), &mongoac_cluster_time_destroy);
            mongoac_client_session_advance_cluster_time(s2, v2.get());
            auto const t2 = make_unique(mongoac_client_session_get_cluster_time(s2), &mongoac_cluster_time_destroy);

            CHECK(t1 != nullptr);
            CHECK(t2 != nullptr);

            CHECK(mongoac_cluster_time_cmp(t1.get(), v1.get()) == 0);
            CHECK(mongoac_cluster_time_cmp(t2.get(), v2.get()) == 0);
        }
    }
}

TEST_CASE("get_snapshot_time_as_document", "[mongoac][client_session]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null") {
        auto const bson = from_mongoac(mongoac_client_session_get_snapshot_time_as_document(nullptr, error));
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK(bson == nullptr);
    }

    SECTION("none") {
        auto const session_owner = REQUIRE_MAKE_UNIQUE(
            mongoac_client_start_session(
                make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy).get(),
                nullptr,
                error),
            &mongoac_client_session_destroy);
        auto const session = session_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const v = from_mongoac(mongoac_client_session_get_snapshot_time_as_document(session, error));
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(v == nullptr);
    }
}

TEST_CASE("advance_operation_time_document", "[mongoac][client_session]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null session") {
        auto const value = REQUIRE_MAKE_UNIQUE(R"({"v":{"$timestamp":{"t":123,"i":1}}})"_bson, &bson_destroy);
        mongoac_client_session_advance_operation_time_document(nullptr, to_mongoac(value.get()), error);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
    }

    SECTION("invalid argument") {
        auto const session_owner = REQUIRE_MAKE_UNIQUE(
            mongoac_client_start_session(
                make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy).get(),
                nullptr,
                error),
            &mongoac_client_session_destroy);
        auto const session = session_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const before = REQUIRE_MAKE_UNIQUE(BCON_NEW("v", BCON_TIMESTAMP(123, 456)), &bson_destroy);
        mongoac_client_session_advance_operation_time_document(session, to_mongoac(before.get()), error);
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(before != nullptr);

        SECTION("null value") {
            mongoac_client_session_advance_operation_time_document(session, {}, error);
            CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);

            auto const after = from_mongoac(mongoac_client_session_get_operation_time_as_document(session, error));
            CHECK_MONGOAC_ERROR_OK(error);
            REQUIRE(after != nullptr);
            CHECK(as_json(*before) == as_json(*after));
        }

        SECTION("missing v") {
            auto const invalid = REQUIRE_MAKE_UNIQUE(R"({})"_bson, &bson_destroy);
            mongoac_client_session_advance_operation_time_document(session, to_mongoac(invalid.get()), error);
            CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);

            auto const after = from_mongoac(mongoac_client_session_get_operation_time_as_document(session, error));
            CHECK_MONGOAC_ERROR_OK(error);
            REQUIRE(after != nullptr);
            CHECK(as_json(*before) == as_json(*after));
        }

        SECTION("incorrect BSON value type") {
            auto const invalid = REQUIRE_MAKE_UNIQUE(R"({"v": 123})"_bson, &bson_destroy);
            mongoac_client_session_advance_operation_time_document(session, to_mongoac(invalid.get()), error);
            CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);

            auto const after = from_mongoac(mongoac_client_session_get_operation_time_as_document(session, error));
            CHECK_MONGOAC_ERROR_OK(error);
            REQUIRE(after != nullptr);
            CHECK(as_json(*before) == as_json(*after));
        }
    }

    SECTION("basic") {
        auto const client_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_client_new_with_uri_str(default_uri(), error), &mongoac_client_destroy);
        auto const client = client_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        auto const db_owner = REQUIRE_MAKE_UNIQUE(
            mongoac_client_get_database(
                client, to_mongoac("mongoac_client_session_advance_operation_time_document"), nullptr),
            &mongoac_database_destroy);
        auto const db = db_owner.get();

        auto const coll_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_database_get_collection(db, "coll"_sv, nullptr), &mongoac_collection_destroy);
        auto const coll = coll_owner.get();

        mongoac_database_drop(db, nullptr, nullptr, error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const s1_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_client_start_session(client, nullptr, error), &mongoac_client_session_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        auto const s2_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_client_start_session(client, nullptr, error), &mongoac_client_session_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const s1 = s1_owner.get();
        auto const s2 = s2_owner.get();

        auto const empty_doc = REQUIRE_MAKE_UNIQUE("{}"_bson, &bson_destroy);

        (void)make_unique(
            mongoac_collection_insert_one(coll, s1, to_mongoac(empty_doc.get()), nullptr, error),
            &mongoac_insert_one_result_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        auto const v1 = from_mongoac(mongoac_client_session_get_operation_time_as_document(s1, error));
        REQUIRE_MONGOAC_ERROR_OK(error);

        (void)make_unique(
            mongoac_collection_insert_one(coll, s1, to_mongoac(empty_doc.get()), nullptr, error),
            &mongoac_insert_one_result_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        auto const v2 = from_mongoac(mongoac_client_session_get_operation_time_as_document(s1, error));
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const topology_type = mongoac::test::get_topology_type(client, error);
        REQUIRE_MONGOAC_ERROR_OK(error);
        CHECKED_IF(topology_type == mongoac::test::topology_type::sharded) {
            REQUIRE(v1 != nullptr);
            REQUIRE(v2 != nullptr);
            REQUIRE_FALSE(bson_equal(v1.get(), v2.get()));

            auto const t0 = from_mongoac(mongoac_client_session_get_operation_time_as_document(s2, error));
            REQUIRE_MONGOAC_ERROR_OK(error);
            REQUIRE(t0 == nullptr);

            mongoac_client_session_advance_operation_time_document(s2, to_mongoac(v1.get()), error);
            REQUIRE_MONGOAC_ERROR_OK(error);
            auto const t1 = from_mongoac(mongoac_client_session_get_operation_time_as_document(s2, error));
            REQUIRE_MONGOAC_ERROR_OK(error);
            REQUIRE(t1 != nullptr);
            CHECK(as_json(*t1) == as_json(*v1));

            mongoac_client_session_advance_operation_time_document(s2, to_mongoac(v2.get()), error);
            REQUIRE_MONGOAC_ERROR_OK(error);
            auto const t2 = from_mongoac(mongoac_client_session_get_operation_time_as_document(s2, error));
            REQUIRE_MONGOAC_ERROR_OK(error);
            REQUIRE(t2 != nullptr);
            CHECK(as_json(*t2) == as_json(*v2));

            mongoac_client_session_advance_operation_time_document(s2, to_mongoac(v1.get()), error);
            REQUIRE_MONGOAC_ERROR_OK(error);
            auto const t3 = from_mongoac(mongoac_client_session_get_operation_time_as_document(s2, error));
            REQUIRE_MONGOAC_ERROR_OK(error);
            REQUIRE(t3 != nullptr);
            CHECK(as_json(*t3) == as_json(*v2));
        }
    }
}
