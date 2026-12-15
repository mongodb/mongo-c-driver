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

#include <mongoac/client.h>

//

#include <mongoac/test/array.hh>
#include <mongoac/test/bson.hh>
#include <mongoac/test/client.hh>
#include <mongoac/test/error.hh>
#include <mongoac/test/memory.hh>
#include <mongoac/test/string.hh>

#include <mongoac/bulk_write_result.h>
#include <mongoac/collection.h>
#include <mongoac/database.h>
#include <mongoac/error.h>
#include <mongoac/future.h>
#include <mongoac/insert_one_model.h>
#include <mongoac/namespace.h>
#include <mongoac/runtime.h>
#include <mongoac/write_model.h>

#include <bson/bson.h>

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators_range.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

using mongoac::test::default_uri;
using mongoac::test::make_unique;
using mongoac::test::operator""_bson;
using mongoac::test::operator""_sv;
using mongoac::test::doesnotexist_uri;
using mongoac::test::from_mongoac;
using mongoac::test::to_array;
using mongoac::test::to_mongoac;

TEST_CASE("bulk_write", "[mongoac][client]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();
    auto const ns = mongoac_namespace_view_t{"mongoac_client_bulk_write"_sv, "coll"_sv};
    auto const ns_str = std::string(from_mongoac(ns.db)) + '.' + std::string(from_mongoac(ns.coll));
    auto const id1 = REQUIRE_MAKE_UNIQUE(R"({"_id": 1})"_bson, &bson_destroy);
    auto const id2 = REQUIRE_MAKE_UNIQUE(R"({"_id": 2})"_bson, &bson_destroy);
    auto const id3 = REQUIRE_MAKE_UNIQUE(R"({"_id": 3})"_bson, &bson_destroy);

    auto const insert_one = REQUIRE_MAKE_UNIQUE(
        mongoac_insert_one_model_new(ns, to_mongoac(id1.get()), error), &mongoac_insert_one_model_destroy);
    REQUIRE_MONGOAC_ERROR_OK(error);
    REQUIRE(insert_one != nullptr);

    SECTION("null client") {
        auto const model_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_write_model_from_insert_one(insert_one.get()), &mongoac_write_model_destroy);
        auto const model = model_owner.get();
        auto const result = make_unique(
            mongoac_client_bulk_write(nullptr, nullptr, &model, 1u, nullptr, error),
            &mongoac_bulk_write_result_destroy);

        CHECK(result == nullptr);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "client: must not be null");
    }

    SECTION("null models") {
        auto const client =
            make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        auto const result = make_unique(
            mongoac_client_bulk_write(client.get(), nullptr, nullptr, 1u, nullptr, error),
            &mongoac_bulk_write_result_destroy);

        CHECK(result == nullptr);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "models array is null");
    }

    SECTION("empty models") {
        auto const client =
            make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        mongoac_write_model_t const* const model = nullptr;
        auto const result = make_unique(
            mongoac_client_bulk_write(client.get(), nullptr, &model, 0u, nullptr, error),
            &mongoac_bulk_write_result_destroy);

        CHECK(result == nullptr);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "models array is empty");
    }

    SECTION("null element") {
        auto const client =
            make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        auto const model =
            REQUIRE_MAKE_UNIQUE(mongoac_write_model_from_insert_one(insert_one.get()), &mongoac_write_model_destroy);
        auto models = to_array<mongoac_write_model_t const*>({model.get(), model.get(), model.get()});

        auto const idx = GENERATE_REF(range<std::size_t>(0u, models.size()));
        CAPTURE(idx);
        models[idx] = nullptr;

        auto const result = make_unique(
            mongoac_client_bulk_write(client.get(), nullptr, models.data(), models.size(), nullptr, error),
            &mongoac_bulk_write_result_destroy);

        CHECK(result == nullptr);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(
            error, "models element at index " + std::to_string(idx) + ": must not be null");
    }

    SECTION("basic") {
        auto const client_owner =
            make_unique(mongoac_client_new_with_uri_str(default_uri(), error), &mongoac_client_destroy);
        auto const client = client_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client_owner);

        mongoac_database_drop(
            REQUIRE_MAKE_UNIQUE(mongoac_client_get_database(client, ns.db, nullptr), &mongoac_database_destroy).get(),
            nullptr,
            nullptr,
            error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const result_owner = [&] {
            auto insert_id1 = REQUIRE_MAKE_UNIQUE(
                mongoac_insert_one_model_new(ns, to_mongoac(id1.get()), nullptr), &mongoac_insert_one_model_destroy);
            auto insert_id2 = REQUIRE_MAKE_UNIQUE(
                mongoac_insert_one_model_new(ns, to_mongoac(id2.get()), nullptr), &mongoac_insert_one_model_destroy);
            auto insert_id3 = REQUIRE_MAKE_UNIQUE(
                mongoac_insert_one_model_new(ns, to_mongoac(id3.get()), nullptr), &mongoac_insert_one_model_destroy);

            auto const models_owner = to_array({
                REQUIRE_MAKE_UNIQUE(
                    mongoac_write_model_from_insert_one_move(insert_id1.release()), &mongoac_write_model_destroy),
                REQUIRE_MAKE_UNIQUE(
                    mongoac_write_model_from_insert_one_move(insert_id2.release()), &mongoac_write_model_destroy),
                REQUIRE_MAKE_UNIQUE(
                    mongoac_write_model_from_insert_one_move(insert_id3.release()), &mongoac_write_model_destroy),
            });
            auto const models = to_array({models_owner[0].get(), models_owner[1].get(), models_owner[2].get()});

            return make_unique(
                mongoac_client_bulk_write(client, nullptr, models.data(), models.size(), nullptr, error),
                &mongoac_bulk_write_result_destroy);
        }();
        auto const result = result_owner.get();
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(result != nullptr);

        CHECK(mongoac_bulk_write_result_get_inserted_count(result) == 3);
        CHECK(mongoac_bulk_write_result_get_deleted_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_matched_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_modified_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_upserted_count(result) == 0);
    }

    SECTION("duplicate") {
        auto const client_owner =
            make_unique(mongoac_client_new_with_uri_str(default_uri(), error), &mongoac_client_destroy);
        auto const client = client_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client_owner);

        auto const db_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_client_get_database(client, ns.db, nullptr), &mongoac_database_destroy);
        auto const db = db_owner.get();
        mongoac_database_drop(db, nullptr, nullptr, error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const result_owner = [&] {
            auto insert_id1 = REQUIRE_MAKE_UNIQUE(
                mongoac_insert_one_model_new(ns, to_mongoac(id1.get()), nullptr), &mongoac_insert_one_model_destroy);
            auto insert_id2 = REQUIRE_MAKE_UNIQUE(
                mongoac_insert_one_model_new(ns, to_mongoac(id2.get()), nullptr), &mongoac_insert_one_model_destroy);
            auto insert_id3 = REQUIRE_MAKE_UNIQUE(
                mongoac_insert_one_model_new(ns, to_mongoac(id3.get()), nullptr), &mongoac_insert_one_model_destroy);

            auto const models_owner = to_array({
                REQUIRE_MAKE_UNIQUE(
                    mongoac_write_model_from_insert_one(insert_id1.get()), &mongoac_write_model_destroy),
                REQUIRE_MAKE_UNIQUE(
                    mongoac_write_model_from_insert_one(insert_id2.get()), &mongoac_write_model_destroy),
                REQUIRE_MAKE_UNIQUE(
                    mongoac_write_model_from_insert_one(insert_id2.get()), &mongoac_write_model_destroy),
                REQUIRE_MAKE_UNIQUE(
                    mongoac_write_model_from_insert_one(insert_id3.get()), &mongoac_write_model_destroy),
                REQUIRE_MAKE_UNIQUE(
                    mongoac_write_model_from_insert_one(insert_id3.get()), &mongoac_write_model_destroy),
            });

            std::vector<mongoac_write_model_t const*> models;
            models.reserve(models_owner.size());
            for (auto const& model : models_owner) {
                models.push_back(model.get());
            }

            return make_unique(
                mongoac_client_bulk_write(client, nullptr, models.data(), models.size(), nullptr, error),
                &mongoac_bulk_write_result_destroy);
        }();
        auto const result = result_owner.get();
        CHECK(result == nullptr);

        CHECK(mongoac_error_category(error) == MONGOAC_ERROR_CATEGORY_RUST); // mongodb::error::Error::BulkWrite
        CHECK(mongoac_error_code(error) == MONGOAC_ERROR_CODE_UNKNOWN);      // No unique server error code.

        // CDRIVER-6625: assert using `BulkWriteErrorT` API.
        using Catch::Matchers::ContainsSubstring;
        CHECK_THAT_MONGOAC_ERROR_MESSAGE(
            error,
            ContainsSubstring("An error occurred when executing Client::bulk_write") &&
                ContainsSubstring("E11000 duplicate key error") && ContainsSubstring("collection: " + ns_str) &&
                ContainsSubstring("index: _id_ dup key: { _id: 2 }") && ContainsSubstring("inserted_count: 2"));

        {
            auto const coll_owner =
                REQUIRE_MAKE_UNIQUE(mongoac_database_get_collection(db, ns.coll, nullptr), &mongoac_collection_destroy);
            auto const coll = coll_owner.get();

            auto const count_id1 =
                mongoac_collection_count_documents(coll, nullptr, to_mongoac(id1.get()), nullptr, error);
            CHECK_MONGOAC_ERROR_OK(error);
            auto const count_id2 =
                mongoac_collection_count_documents(coll, nullptr, to_mongoac(id2.get()), nullptr, error);
            CHECK_MONGOAC_ERROR_OK(error);
            auto const count_id3 =
                mongoac_collection_count_documents(coll, nullptr, to_mongoac(id3.get()), nullptr, error);
            CHECK_MONGOAC_ERROR_OK(error);

            CHECK(count_id1 == 1u);
            CHECK(count_id2 == 1u);
            CHECK(count_id3 == 0u);
        }
    }
}

TEST_CASE("bulk_write_async", "[mongoac][client]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();
    auto const ns = mongoac_namespace_view_t{"mongoac_client_bulk_write_async"_sv, "coll"_sv};
    auto const ns_str = std::string(from_mongoac(ns.db)) + '.' + std::string(from_mongoac(ns.coll));
    auto const id1 = REQUIRE_MAKE_UNIQUE(R"({"_id": 1})"_bson, &bson_destroy);
    auto const id2 = REQUIRE_MAKE_UNIQUE(R"({"_id": 2})"_bson, &bson_destroy);
    auto const id3 = REQUIRE_MAKE_UNIQUE(R"({"_id": 3})"_bson, &bson_destroy);

    auto const insert_one =
        make_unique(mongoac_insert_one_model_new(ns, to_mongoac(id1.get()), error), &mongoac_insert_one_model_destroy);
    REQUIRE_MONGOAC_ERROR_OK(error);
    REQUIRE(insert_one != nullptr);

    SECTION("null client") {
        auto const model_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_write_model_from_insert_one(insert_one.get()), &mongoac_write_model_destroy);
        auto const model = model_owner.get();
        auto const future = make_unique(
            mongoac_client_bulk_write_async(nullptr, nullptr, &model, 1u, nullptr), &mongoac_future_destroy);

        CHECK(future == nullptr);
    }

    SECTION("null models") {
        auto const client =
            make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        auto const future = make_unique(
            mongoac_client_bulk_write_async(client.get(), nullptr, nullptr, 1u, nullptr), &mongoac_future_destroy);

        CHECK(future == nullptr);
    }

    SECTION("empty models") {
        auto const client =
            make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        mongoac_write_model_t const* const model = nullptr;
        auto const future = make_unique(
            mongoac_client_bulk_write_async(client.get(), nullptr, &model, 0u, nullptr), &mongoac_future_destroy);

        CHECK(future == nullptr);
    }

    SECTION("null element") {
        auto const client =
            make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        auto const model =
            REQUIRE_MAKE_UNIQUE(mongoac_write_model_from_insert_one(insert_one.get()), &mongoac_write_model_destroy);
        auto models = to_array<mongoac_write_model_t const*>({model.get(), model.get(), model.get()});

        auto const idx = GENERATE_REF(range<std::size_t>(0u, models.size()));
        CAPTURE(idx);
        models[idx] = nullptr;

        auto const future = make_unique(
            mongoac_client_bulk_write_async(client.get(), nullptr, models.data(), models.size(), nullptr),
            &mongoac_future_destroy);

        CHECK(future == nullptr);
    }

    SECTION("basic") {
        auto const client_owner =
            make_unique(mongoac_client_new_with_uri_str(default_uri(), error), &mongoac_client_destroy);
        auto const client = client_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        mongoac_database_drop(
            REQUIRE_MAKE_UNIQUE(
                mongoac_client_get_database(client_owner.get(), ns.db, nullptr), &mongoac_database_destroy)
                .get(),
            nullptr,
            nullptr,
            error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const future_owner = [&] {
            auto insert_id1 = make_unique(
                mongoac_insert_one_model_new(ns, to_mongoac(id1.get()), error), &mongoac_insert_one_model_destroy);
            REQUIRE_MONGOAC_ERROR_OK(error);
            auto insert_id2 = make_unique(
                mongoac_insert_one_model_new(ns, to_mongoac(id2.get()), error), &mongoac_insert_one_model_destroy);
            REQUIRE_MONGOAC_ERROR_OK(error);
            auto insert_id3 = make_unique(
                mongoac_insert_one_model_new(ns, to_mongoac(id3.get()), error), &mongoac_insert_one_model_destroy);
            REQUIRE_MONGOAC_ERROR_OK(error);

            auto const models_owner = to_array({
                REQUIRE_MAKE_UNIQUE(
                    mongoac_write_model_from_insert_one_move(insert_id1.release()), &mongoac_write_model_destroy),
                REQUIRE_MAKE_UNIQUE(
                    mongoac_write_model_from_insert_one_move(insert_id2.release()), &mongoac_write_model_destroy),
                REQUIRE_MAKE_UNIQUE(
                    mongoac_write_model_from_insert_one_move(insert_id3.release()), &mongoac_write_model_destroy),
            });
            auto const models = to_array({models_owner[0].get(), models_owner[1].get(), models_owner[2].get()});

            return make_unique(
                mongoac_client_bulk_write_async(client, nullptr, models.data(), models.size(), nullptr),
                &mongoac_future_destroy);
        }();
        auto const future = future_owner.get();
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(future != nullptr);

        mongoac_runtime_block_on(
            REQUIRE_MAKE_UNIQUE(mongoac_client_get_runtime(client), &mongoac_runtime_destroy).get(), future, error);
        CHECK_MONGOAC_ERROR_OK(error);

        auto const result = mongoac_future_get_bulk_write_result(future, error);
        CHECK(result != nullptr);

        CHECK(mongoac_bulk_write_result_get_inserted_count(result) == 3);
        CHECK(mongoac_bulk_write_result_get_deleted_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_matched_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_modified_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_upserted_count(result) == 0);
    }

    SECTION("duplicate") {
        auto const client_owner =
            make_unique(mongoac_client_new_with_uri_str(default_uri(), error), &mongoac_client_destroy);
        auto const client = client_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        auto const db_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_client_get_database(client, ns.db, nullptr), &mongoac_database_destroy);
        auto const db = db_owner.get();
        mongoac_database_drop(db, nullptr, nullptr, error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const future_owner = [&] {
            auto insert_id1 = make_unique(
                mongoac_insert_one_model_new(ns, to_mongoac(id1.get()), error), &mongoac_insert_one_model_destroy);
            REQUIRE_MONGOAC_ERROR_OK(error);
            auto insert_id2 = make_unique(
                mongoac_insert_one_model_new(ns, to_mongoac(id2.get()), error), &mongoac_insert_one_model_destroy);
            REQUIRE_MONGOAC_ERROR_OK(error);
            auto insert_id3 = make_unique(
                mongoac_insert_one_model_new(ns, to_mongoac(id3.get()), error), &mongoac_insert_one_model_destroy);
            REQUIRE_MONGOAC_ERROR_OK(error);

            auto const models_owner = to_array({
                REQUIRE_MAKE_UNIQUE(
                    mongoac_write_model_from_insert_one(insert_id1.get()), &mongoac_write_model_destroy),
                REQUIRE_MAKE_UNIQUE(
                    mongoac_write_model_from_insert_one(insert_id2.get()), &mongoac_write_model_destroy),
                REQUIRE_MAKE_UNIQUE(
                    mongoac_write_model_from_insert_one(insert_id2.get()), &mongoac_write_model_destroy),
                REQUIRE_MAKE_UNIQUE(
                    mongoac_write_model_from_insert_one(insert_id3.get()), &mongoac_write_model_destroy),
            });

            std::vector<mongoac_write_model_t const*> models;
            models.reserve(models_owner.size());
            for (auto const& model : models_owner) {
                models.push_back(model.get());
            }

            return make_unique(
                mongoac_client_bulk_write_async(client, nullptr, models.data(), models.size(), nullptr),
                &mongoac_future_destroy);
        }();
        auto const future = future_owner.get();
        CHECK(future != nullptr);

        mongoac_runtime_block_on(
            REQUIRE_MAKE_UNIQUE(mongoac_client_get_runtime(client), &mongoac_runtime_destroy).get(), future, error);
        CHECK_MONGOAC_ERROR_OK(error);

        auto const result = mongoac_future_get_bulk_write_result(future, error);
        CHECK(result == nullptr);

        CHECK(mongoac_error_category(error) == MONGOAC_ERROR_CATEGORY_RUST); // mongodb::error::Error::BulkWrite
        CHECK(mongoac_error_code(error) == MONGOAC_ERROR_CODE_UNKNOWN);      // No unique server error code.

        // CDRIVER-6625: assert using `BulkWriteErrorT` API.
        using Catch::Matchers::ContainsSubstring;
        CHECK_THAT_MONGOAC_ERROR_MESSAGE(
            error,
            ContainsSubstring("An error occurred when executing Client::bulk_write") &&
                ContainsSubstring("E11000 duplicate key error") && ContainsSubstring("collection: " + ns_str) &&
                ContainsSubstring("index: _id_ dup key: { _id: 2 }"));

        {
            auto const coll_owner =
                REQUIRE_MAKE_UNIQUE(mongoac_database_get_collection(db, ns.coll, nullptr), &mongoac_collection_destroy);
            auto const coll = coll_owner.get();

            auto const count_id1 =
                mongoac_collection_count_documents(coll, nullptr, to_mongoac(id1.get()), nullptr, error);
            CHECK_MONGOAC_ERROR_OK(error);
            auto const count_id2 =
                mongoac_collection_count_documents(coll, nullptr, to_mongoac(id2.get()), nullptr, error);
            CHECK_MONGOAC_ERROR_OK(error);
            auto const count_id3 =
                mongoac_collection_count_documents(coll, nullptr, to_mongoac(id3.get()), nullptr, error);
            CHECK_MONGOAC_ERROR_OK(error);

            CHECK(count_id1 == 1u);
            CHECK(count_id2 == 1u);
            CHECK(count_id3 == 0u);
        }
    }
}

TEST_CASE("bulk_write_move", "[mongoac][client]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();
    auto const ns = mongoac_namespace_view_t{"mongoac_client_bulk_write_move"_sv, "coll"_sv};
    auto const ns_str = std::string(from_mongoac(ns.db)) + '.' + std::string(from_mongoac(ns.coll));
    auto const id1 = REQUIRE_MAKE_UNIQUE(R"({"_id": 1})"_bson, &bson_destroy);
    auto const id2 = REQUIRE_MAKE_UNIQUE(R"({"_id": 2})"_bson, &bson_destroy);
    auto const id3 = REQUIRE_MAKE_UNIQUE(R"({"_id": 3})"_bson, &bson_destroy);

    auto const insert_one = REQUIRE_MAKE_UNIQUE(
        mongoac_insert_one_model_new(ns, to_mongoac(id1.get()), error), &mongoac_insert_one_model_destroy);
    REQUIRE_MONGOAC_ERROR_OK(error);
    REQUIRE(insert_one != nullptr);

    // Validated before `client`.
    SECTION("null models") {
        auto const result = make_unique(
            mongoac_client_bulk_write_move(nullptr, nullptr, nullptr, 1u, nullptr, error),
            &mongoac_bulk_write_result_destroy);

        CHECK(result == nullptr);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "models array is null");
    }

    // Validated before `client`.
    SECTION("empty models") {
        mongoac_write_model_t* const model = nullptr;
        auto const result = make_unique(
            mongoac_client_bulk_write_move(nullptr, nullptr, &model, 0u, nullptr, error),
            &mongoac_bulk_write_result_destroy);

        CHECK(result == nullptr);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "models array is empty");
    }

    SECTION("null element") {
        auto const client_owner =
            make_unique(mongoac_client_new_with_uri_str(default_uri(), error), &mongoac_client_destroy);
        auto const client = client_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client_owner);

        mongoac_database_drop(
            REQUIRE_MAKE_UNIQUE(mongoac_client_get_database(client, ns.db, nullptr), &mongoac_database_destroy).get(),
            nullptr,
            nullptr,
            error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        static constexpr auto models_len = std::size_t{3};
        auto const idx = GENERATE(range<std::size_t>(0u, models_len));
        CAPTURE(idx);

        auto const result_owner = [&] {
            auto models = to_array({
                mongoac_write_model_from_insert_one_move(
                    mongoac_insert_one_model_new(ns, to_mongoac(id1.get()), nullptr)),
                mongoac_write_model_from_insert_one_move(
                    mongoac_insert_one_model_new(ns, to_mongoac(id2.get()), nullptr)),
                mongoac_write_model_from_insert_one_move(
                    mongoac_insert_one_model_new(ns, to_mongoac(id3.get()), nullptr)),
            });
            static_assert(models.size() == models_len);

            mongoac_write_model_destroy(std::exchange(models[idx], nullptr));

            return make_unique(
                mongoac_client_bulk_write_move(client, nullptr, models.data(), models.size(), nullptr, error),
                &mongoac_bulk_write_result_destroy);
        }();
        auto const result = result_owner.get();
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(result_owner != nullptr);

        CHECK(mongoac_bulk_write_result_get_inserted_count(result) == 2);
        CHECK(mongoac_bulk_write_result_get_deleted_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_matched_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_modified_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_upserted_count(result) == 0);
    }

    SECTION("all null elements") {
        auto const client_owner =
            make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy);
        auto const client = client_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        auto const models = to_array<mongoac_write_model_t*>({nullptr, nullptr, nullptr});

        auto const result = make_unique(
            mongoac_client_bulk_write_move(client, nullptr, models.data(), models.size(), nullptr, error),
            &mongoac_bulk_write_result_destroy);

        CHECK(result == nullptr);
        CHECK(mongoac_error_category(error) == MONGOAC_ERROR_CATEGORY_RUST); // mongodb::error::Error::InvalidArgument
        CHECK(mongoac_error_code(error) == MONGOAC_ERROR_CODE_UNKNOWN);      // No unique error code.
        CHECK_THAT_MONGOAC_ERROR_MESSAGE(
            error, Catch::Matchers::ContainsSubstring("bulk_write must be provided at least one write operation"));
    }

    SECTION("null client") {
        auto const result = [&] {
            auto const model = mongoac_write_model_from_insert_one(insert_one.get());
            return make_unique(
                mongoac_client_bulk_write_move(nullptr, nullptr, &model, 1u, nullptr, error),
                &mongoac_bulk_write_result_destroy);
        }();

        CHECK(result == nullptr);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "client: must not be null");
    }

    SECTION("basic") {
        auto const client_owner =
            make_unique(mongoac_client_new_with_uri_str(default_uri(), error), &mongoac_client_destroy);
        auto const client = client_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        mongoac_database_drop(
            REQUIRE_MAKE_UNIQUE(mongoac_client_get_database(client, ns.db, nullptr), &mongoac_database_destroy).get(),
            nullptr,
            nullptr,
            error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const result_owner = [&] {
            auto const models = to_array({
                mongoac_write_model_from_insert_one_move(
                    mongoac_insert_one_model_new(ns, to_mongoac(id1.get()), nullptr)),
                mongoac_write_model_from_insert_one_move(
                    mongoac_insert_one_model_new(ns, to_mongoac(id2.get()), nullptr)),
                mongoac_write_model_from_insert_one_move(
                    mongoac_insert_one_model_new(ns, to_mongoac(id3.get()), nullptr)),
            });

            return make_unique(
                mongoac_client_bulk_write_move(client, nullptr, models.data(), models.size(), nullptr, error),
                &mongoac_bulk_write_result_destroy);
        }();
        auto const result = result_owner.get();
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(result != nullptr);

        CHECK(mongoac_bulk_write_result_get_inserted_count(result) == 3);
        CHECK(mongoac_bulk_write_result_get_deleted_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_matched_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_modified_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_upserted_count(result) == 0);
    }

    SECTION("duplicate") {
        auto const client_owner =
            make_unique(mongoac_client_new_with_uri_str(default_uri(), error), &mongoac_client_destroy);
        auto const client = client_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        auto const db_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_client_get_database(client, ns.db, nullptr), &mongoac_database_destroy);
        auto const db = db_owner.get();
        mongoac_database_drop(db, nullptr, nullptr, error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const result_owner = [&] {
            auto insert_id1 = REQUIRE_MAKE_UNIQUE(
                mongoac_insert_one_model_new(ns, to_mongoac(id1.get()), nullptr), &mongoac_insert_one_model_destroy);
            auto insert_id2 = REQUIRE_MAKE_UNIQUE(
                mongoac_insert_one_model_new(ns, to_mongoac(id2.get()), nullptr), &mongoac_insert_one_model_destroy);
            auto insert_id3 = REQUIRE_MAKE_UNIQUE(
                mongoac_insert_one_model_new(ns, to_mongoac(id3.get()), nullptr), &mongoac_insert_one_model_destroy);

            auto const models = to_array({
                mongoac_write_model_from_insert_one(insert_id1.get()),
                mongoac_write_model_from_insert_one(insert_id2.get()),
                mongoac_write_model_from_insert_one(insert_id2.get()),
                mongoac_write_model_from_insert_one(insert_id3.get()),
                mongoac_write_model_from_insert_one(insert_id3.get()),
            });

            return make_unique(
                mongoac_client_bulk_write_move(client, nullptr, models.data(), models.size(), nullptr, error),
                &mongoac_bulk_write_result_destroy);
        }();
        auto const result = result_owner.get();
        CHECK(result == nullptr);

        CHECK(mongoac_error_category(error) == MONGOAC_ERROR_CATEGORY_RUST); // mongodb::error::Error::BulkWrite
        CHECK(mongoac_error_code(error) == MONGOAC_ERROR_CODE_UNKNOWN);      // No unique server error code.

        // CDRIVER-6625: assert using `BulkWriteErrorT` API.
        using Catch::Matchers::ContainsSubstring;
        CHECK_THAT_MONGOAC_ERROR_MESSAGE(
            error,
            ContainsSubstring("An error occurred when executing Client::bulk_write") &&
                ContainsSubstring("E11000 duplicate key error") && ContainsSubstring("collection: " + ns_str) &&
                ContainsSubstring("index: _id_ dup key: { _id: 2 }") && ContainsSubstring("inserted_count: 2"));

        {
            auto const coll_owner =
                REQUIRE_MAKE_UNIQUE(mongoac_database_get_collection(db, ns.coll, nullptr), &mongoac_collection_destroy);
            auto const coll = coll_owner.get();

            auto const count_id1 =
                mongoac_collection_count_documents(coll, nullptr, to_mongoac(id1.get()), nullptr, error);
            CHECK_MONGOAC_ERROR_OK(error);
            auto const count_id2 =
                mongoac_collection_count_documents(coll, nullptr, to_mongoac(id2.get()), nullptr, error);
            CHECK_MONGOAC_ERROR_OK(error);
            auto const count_id3 =
                mongoac_collection_count_documents(coll, nullptr, to_mongoac(id3.get()), nullptr, error);
            CHECK_MONGOAC_ERROR_OK(error);

            CHECK(count_id1 == 1u);
            CHECK(count_id2 == 1u);
            CHECK(count_id3 == 0u);
        }
    }
}

TEST_CASE("bulk_write_move_async", "[mongoac][client]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();
    auto const ns = mongoac_namespace_view_t{"mongoac_client_bulk_write_move_async"_sv, "coll"_sv};
    auto const ns_str = std::string(from_mongoac(ns.db)) + '.' + std::string(from_mongoac(ns.coll));
    auto const id1 = REQUIRE_MAKE_UNIQUE(R"({"_id": 1})"_bson, &bson_destroy);
    auto const id2 = REQUIRE_MAKE_UNIQUE(R"({"_id": 2})"_bson, &bson_destroy);
    auto const id3 = REQUIRE_MAKE_UNIQUE(R"({"_id": 3})"_bson, &bson_destroy);

    auto const insert_one = REQUIRE_MAKE_UNIQUE(
        mongoac_insert_one_model_new(ns, to_mongoac(id1.get()), error), &mongoac_insert_one_model_destroy);
    REQUIRE_MONGOAC_ERROR_OK(error);
    REQUIRE(insert_one != nullptr);

    // Validated before `client`.
    SECTION("null models") {
        auto const client =
            make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        auto const future = make_unique(
            mongoac_client_bulk_write_move_async(client.get(), nullptr, nullptr, 1u, nullptr), &mongoac_future_destroy);

        CHECK(future == nullptr);
    }

    // Validated before `client`.
    SECTION("empty models") {
        auto const client =
            make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        mongoac_write_model_t* const model = nullptr;
        auto const future = make_unique(
            mongoac_client_bulk_write_move_async(client.get(), nullptr, &model, 0u, nullptr), &mongoac_future_destroy);

        CHECK(future == nullptr);
    }

    SECTION("null element") {
        auto const client_owner =
            make_unique(mongoac_client_new_with_uri_str(default_uri(), error), &mongoac_client_destroy);
        auto const client = client_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        mongoac_database_drop(
            REQUIRE_MAKE_UNIQUE(mongoac_client_get_database(client, ns.db, nullptr), &mongoac_database_destroy).get(),
            nullptr,
            nullptr,
            error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        static constexpr auto models_len = std::size_t{3};
        auto const idx = GENERATE(range<std::size_t>(0u, models_len));
        CAPTURE(idx);

        auto const future_owner = [&] {
            auto models = to_array({
                mongoac_write_model_from_insert_one_move(
                    mongoac_insert_one_model_new(ns, to_mongoac(id1.get()), nullptr)),
                mongoac_write_model_from_insert_one_move(
                    mongoac_insert_one_model_new(ns, to_mongoac(id2.get()), nullptr)),
                mongoac_write_model_from_insert_one_move(
                    mongoac_insert_one_model_new(ns, to_mongoac(id3.get()), nullptr)),
            });
            static_assert(models.size() == models_len);

            mongoac_write_model_destroy(std::exchange(models[idx], nullptr));

            return make_unique(
                mongoac_client_bulk_write_move_async(client, nullptr, models.data(), models.size(), nullptr),
                &mongoac_future_destroy);
        }();
        auto const future = future_owner.get();
        CHECK(future != nullptr);

        mongoac_runtime_block_on(
            REQUIRE_MAKE_UNIQUE(mongoac_client_get_runtime(client), &mongoac_runtime_destroy).get(), future, error);
        CHECK_MONGOAC_ERROR_OK(error);

        auto const result = mongoac_future_get_bulk_write_result(future, error);
        CHECK(result != nullptr);

        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(result != nullptr);

        CHECK(mongoac_bulk_write_result_get_inserted_count(result) == 2);
        CHECK(mongoac_bulk_write_result_get_deleted_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_matched_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_modified_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_upserted_count(result) == 0);
    }

    SECTION("all null elements") {
        auto const client_owner =
            make_unique(mongoac_client_new_with_uri_str(doesnotexist_uri(), error), &mongoac_client_destroy);
        auto const client = client_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        auto const future_owner = [&] {
            auto const models = to_array<mongoac_write_model_t*>({nullptr, nullptr, nullptr});
            return make_unique(
                mongoac_client_bulk_write_move_async(client, nullptr, models.data(), models.size(), nullptr),
                &mongoac_future_destroy);
        }();
        auto const future = future_owner.get();
        CHECK(future != nullptr);

        mongoac_runtime_block_on(
            REQUIRE_MAKE_UNIQUE(mongoac_client_get_runtime(client), &mongoac_runtime_destroy).get(), future, error);
        CHECK_MONGOAC_ERROR_OK(error);

        auto const result = mongoac_future_get_bulk_write_result(future, error);
        CHECK(result == nullptr);

        CHECK(mongoac_error_category(error) == MONGOAC_ERROR_CATEGORY_RUST); // mongodb::error::Error::InvalidArgument
        CHECK(mongoac_error_code(error) == MONGOAC_ERROR_CODE_UNKNOWN);      // No unique error code.
        CHECK_THAT_MONGOAC_ERROR_MESSAGE(
            error, Catch::Matchers::ContainsSubstring("bulk_write must be provided at least one write operation"));
    }

    SECTION("null client") {
        auto const future = [&] {
            auto const model = mongoac_write_model_from_insert_one(insert_one.get());
            return make_unique(
                mongoac_client_bulk_write_move_async(nullptr, nullptr, &model, 1u, nullptr), &mongoac_future_destroy);
        }();

        CHECK(future == nullptr);
    }

    SECTION("basic") {
        auto const client_owner =
            make_unique(mongoac_client_new_with_uri_str(default_uri(), error), &mongoac_client_destroy);
        auto const client = client_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        mongoac_database_drop(
            REQUIRE_MAKE_UNIQUE(mongoac_client_get_database(client, ns.db, nullptr), &mongoac_database_destroy).get(),
            nullptr,
            nullptr,
            error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const future_owner = [&] {
            auto const models = to_array({
                mongoac_write_model_from_insert_one_move(
                    mongoac_insert_one_model_new(ns, to_mongoac(id1.get()), nullptr)),
                mongoac_write_model_from_insert_one_move(
                    mongoac_insert_one_model_new(ns, to_mongoac(id2.get()), nullptr)),
                mongoac_write_model_from_insert_one_move(
                    mongoac_insert_one_model_new(ns, to_mongoac(id3.get()), nullptr)),
            });

            return make_unique(
                mongoac_client_bulk_write_move_async(client, nullptr, models.data(), models.size(), nullptr),
                &mongoac_future_destroy);
        }();
        auto const future = future_owner.get();
        CHECK(future != nullptr);

        mongoac_runtime_block_on(
            REQUIRE_MAKE_UNIQUE(mongoac_client_get_runtime(client), &mongoac_runtime_destroy).get(), future, error);
        CHECK_MONGOAC_ERROR_OK(error);

        auto const result = mongoac_future_get_bulk_write_result(future, error);
        CHECK(result != nullptr);

        CHECK(mongoac_bulk_write_result_get_inserted_count(result) == 3);
        CHECK(mongoac_bulk_write_result_get_deleted_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_matched_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_modified_count(result) == 0);
        CHECK(mongoac_bulk_write_result_get_upserted_count(result) == 0);
    }

    SECTION("duplicate") {
        auto const client_owner =
            make_unique(mongoac_client_new_with_uri_str(default_uri(), error), &mongoac_client_destroy);
        auto const client = client_owner.get();
        REQUIRE_MONGOAC_ERROR_OK(error);
        REQUIRE(client != nullptr);

        auto const db_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_client_get_database(client, ns.db, nullptr), &mongoac_database_destroy);
        auto const db = db_owner.get();
        mongoac_database_drop(db, nullptr, nullptr, error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        auto const future_owner = [&] {
            auto const insert_id1 = REQUIRE_MAKE_UNIQUE(
                mongoac_insert_one_model_new(ns, to_mongoac(id1.get()), nullptr), &mongoac_insert_one_model_destroy);
            auto const insert_id2 = REQUIRE_MAKE_UNIQUE(
                mongoac_insert_one_model_new(ns, to_mongoac(id2.get()), nullptr), &mongoac_insert_one_model_destroy);
            auto const insert_id3 = REQUIRE_MAKE_UNIQUE(
                mongoac_insert_one_model_new(ns, to_mongoac(id3.get()), nullptr), &mongoac_insert_one_model_destroy);

            auto const models = to_array({
                mongoac_write_model_from_insert_one(insert_id1.get()),
                mongoac_write_model_from_insert_one(insert_id2.get()),
                mongoac_write_model_from_insert_one(insert_id2.get()),
                mongoac_write_model_from_insert_one(insert_id3.get()),
                mongoac_write_model_from_insert_one(insert_id3.get()),
            });

            return make_unique(
                mongoac_client_bulk_write_move_async(client, nullptr, models.data(), models.size(), nullptr),
                &mongoac_future_destroy);
        }();
        auto const future = future_owner.get();
        CHECK(future != nullptr);

        mongoac_runtime_block_on(
            REQUIRE_MAKE_UNIQUE(mongoac_client_get_runtime(client), &mongoac_runtime_destroy).get(), future, error);
        CHECK_MONGOAC_ERROR_OK(error);

        auto const result = mongoac_future_get_bulk_write_result(future, error);
        CHECK(result == nullptr);

        CHECK(mongoac_error_category(error) == MONGOAC_ERROR_CATEGORY_RUST); // mongodb::error::Error::BulkWrite
        CHECK(mongoac_error_code(error) == MONGOAC_ERROR_CODE_UNKNOWN);      // No unique server error code.

        // CDRIVER-6625: assert using `BulkWriteErrorT` API.
        using Catch::Matchers::ContainsSubstring;
        CHECK_THAT_MONGOAC_ERROR_MESSAGE(
            error,
            ContainsSubstring("An error occurred when executing Client::bulk_write") &&
                ContainsSubstring("E11000 duplicate key error") && ContainsSubstring("collection: " + ns_str) &&
                ContainsSubstring("index: _id_ dup key: { _id: 2 }") && ContainsSubstring("inserted_count: 2"));

        {
            auto const coll_owner =
                REQUIRE_MAKE_UNIQUE(mongoac_database_get_collection(db, ns.coll, nullptr), &mongoac_collection_destroy);
            auto const coll = coll_owner.get();

            auto const count_id1 =
                mongoac_collection_count_documents(coll, nullptr, to_mongoac(id1.get()), nullptr, error);
            CHECK_MONGOAC_ERROR_OK(error);
            auto const count_id2 =
                mongoac_collection_count_documents(coll, nullptr, to_mongoac(id2.get()), nullptr, error);
            CHECK_MONGOAC_ERROR_OK(error);
            auto const count_id3 =
                mongoac_collection_count_documents(coll, nullptr, to_mongoac(id3.get()), nullptr, error);
            CHECK_MONGOAC_ERROR_OK(error);

            CHECK(count_id1 == 1u);
            CHECK(count_id2 == 1u);
            CHECK(count_id3 == 0u);
        }
    }
}
