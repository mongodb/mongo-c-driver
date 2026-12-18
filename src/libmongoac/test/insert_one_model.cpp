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

#include <mongoac/insert_one_model.h>

//

#include <mongoac/test/bson.hh>
#include <mongoac/test/error.hh>
#include <mongoac/test/memory.hh>
#include <mongoac/test/string.hh>

#include <mongoac/error.h>
#include <mongoac/namespace.h>

#include <bson/bson.h>

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <cstdint>
#include <string_view>

using mongoac::test::as_json;
using mongoac::test::from_mongoac;
using mongoac::test::make_unique;
using mongoac::test::operator""_bson;
using mongoac::test::operator""_sv;
using mongoac::test::to_mongoac;

TEST_CASE("destroy", "[mongoac][insert_one_model]") {
    mongoac_insert_one_model_destroy(nullptr);
    SUCCEED();
}

TEST_CASE("clone", "[mongoac][insert_one_model]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();
    auto const model_owner = make_unique(
        mongoac_insert_one_model_new({"db"_sv, "coll"_sv}, REQUIRE_MONGOAC_BSON_TMP(R"({"x": 1})"_bson), error),
        &mongoac_insert_one_model_destroy);
    auto const model = model_owner.get();
    REQUIRE_MONGOAC_ERROR_OK(error);
    REQUIRE(model != nullptr);

    SECTION("null") {
        auto const clone = make_unique(mongoac_insert_one_model_clone(nullptr), &mongoac_insert_one_model_destroy);
        CHECK(clone == nullptr);
    }

    SECTION("basic") {
        auto const copy_owner = make_unique(mongoac_insert_one_model_clone(model), &mongoac_insert_one_model_destroy);
        auto const copy = copy_owner.get();

        CHECK(copy != nullptr);
        CHECK(model != copy);

        {
            auto const ns_orig = mongoac_insert_one_model_get_namespace(model);
            auto const ns_copy = mongoac_insert_one_model_get_namespace(copy);

            CHECK(static_cast<void const*>(ns_orig.db.ptr) != static_cast<void const*>(ns_copy.db.ptr));
            CHECK(static_cast<void const*>(ns_orig.coll.ptr) != static_cast<void const*>(ns_copy.coll.ptr));
            CHECK(from_mongoac(ns_orig.db) == from_mongoac(ns_copy.db));
            CHECK(from_mongoac(ns_orig.coll) == from_mongoac(ns_copy.coll));
        }

        {
            auto const doc_orig = from_mongoac(mongoac_insert_one_model_get_document(model, error));
            CHECK_MONGOAC_ERROR_OK(error);
            auto const doc_copy = from_mongoac(mongoac_insert_one_model_get_document(copy, error));
            CHECK_MONGOAC_ERROR_OK(error);

            CHECK(as_json(doc_orig) == as_json(doc_copy));
        }
    }
}

TEST_CASE("new", "[mongoac][insert_one_model]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    auto const x1_doc = REQUIRE_MAKE_UNIQUE(R"({"x": 1})"_bson, &bson_destroy);

    SECTION("null db") {
        auto const model = make_unique(
            mongoac_insert_one_model_new({{}, "coll"_sv}, to_mongoac(x1_doc), error),
            &mongoac_insert_one_model_destroy);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "ns.db: must not be null");
        CHECK(model == nullptr);
    }

    SECTION("null coll") {
        auto const model = make_unique(
            mongoac_insert_one_model_new({"db"_sv, {}}, to_mongoac(x1_doc), error), &mongoac_insert_one_model_destroy);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "ns.coll: must not be null");
        CHECK(model == nullptr);
    }

    SECTION("null document") {
        auto const model = make_unique(
            mongoac_insert_one_model_new({"db"_sv, "coll"_sv}, {}, error), &mongoac_insert_one_model_destroy);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "document: must not be null");
        CHECK(model == nullptr);
    }

    SECTION("invalid db") {
        auto const model = make_unique(
            mongoac_insert_one_model_new({"\xff"_sv, "coll"_sv}, to_mongoac(x1_doc), error),
            &mongoac_insert_one_model_destroy);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "ns.db: invalid UTF-8");
        CHECK(model == nullptr);
    }

    SECTION("invalid coll") {
        auto const model = make_unique(
            mongoac_insert_one_model_new({"db"_sv, "\xff"_sv}, to_mongoac(x1_doc), error),
            &mongoac_insert_one_model_destroy);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "ns.coll: invalid UTF-8");
        CHECK(model == nullptr);
    }

    SECTION("invalid BSON") {
        std::uint8_t const bytes = 0xffu;
        auto const model = make_unique(
            mongoac_insert_one_model_new({"db"_sv, "coll"_sv}, {&bytes, 1u}, error), &mongoac_insert_one_model_destroy);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "document: invalid BSON");
        CHECK(model == nullptr);
    }

    SECTION("basic") {
        auto const ns_expected = mongoac_namespace_view_t{GENERATE(""_sv, "db"_sv), GENERATE(""_sv, "coll"_sv)};
        auto const json = GENERATE(as<std::string_view>(), "{}", R"({"x": 1})");
        auto const doc = REQUIRE_MAKE_UNIQUE(operator""_bson(json.data(), json.size()), &bson_destroy);

        auto const model_owner = make_unique(
            mongoac_insert_one_model_new(ns_expected, to_mongoac(doc), error), &mongoac_insert_one_model_destroy);
        REQUIRE_MONGOAC_ERROR_OK(error);
        auto const model = model_owner.get();
        REQUIRE(model != nullptr);

        auto const ns_actual = mongoac_insert_one_model_get_namespace(model);
        auto const result = from_mongoac(mongoac_insert_one_model_get_document(model, error));
        CHECK_MONGOAC_ERROR_OK(error);

        CHECK(from_mongoac(ns_actual.db) == from_mongoac(ns_expected.db));
        CHECK(from_mongoac(ns_actual.coll) == from_mongoac(ns_expected.coll));
        CHECK(as_json(result) == as_json(doc));
    }
}

TEST_CASE("get_document", "[mongoac][insert_one_model]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null") {
        auto const doc = from_mongoac(mongoac_insert_one_model_get_document(nullptr, error));
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "model: must not be null");
        CHECK(doc == nullptr);
    }
}

TEST_CASE("get_namespace", "[mongoac][insert_one_model]") {
    SECTION("null") {
        auto const ns = mongoac_insert_one_model_get_namespace(nullptr);

        CHECK(ns.db.ptr == nullptr);
        CHECK(ns.coll.ptr == nullptr);
    }
}

TEST_CASE("set_document", "[mongoac][insert_one_model]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();
    auto const x1 = REQUIRE_MAKE_UNIQUE(R"({"x": 1})"_bson, &bson_destroy);
    auto const x2 = REQUIRE_MAKE_UNIQUE(R"({"x": 2})"_bson, &bson_destroy);
    auto const model_owner = make_unique(
        mongoac_insert_one_model_new({"db"_sv, "coll"_sv}, to_mongoac(x1), error), &mongoac_insert_one_model_destroy);
    auto const model = model_owner.get();
    REQUIRE_MONGOAC_ERROR_OK(error);
    REQUIRE(model != nullptr);

    SECTION("null model") {
        mongoac_insert_one_model_set_document(nullptr, to_mongoac(x2), error);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "model: must not be null");

        auto const v = from_mongoac(mongoac_insert_one_model_get_document(model, error));
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(as_json(v) == as_json(x1));
    }

    SECTION("null document") {
        mongoac_insert_one_model_set_document(model, {}, error);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "v: must not be null");

        auto const v = from_mongoac(mongoac_insert_one_model_get_document(model, error));
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(as_json(v) == as_json(x1));
    }

    SECTION("invalid BSON") {
        std::uint8_t const bytes = 0xffu;
        mongoac_insert_one_model_set_document(model, {&bytes, 1u}, error);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "v: invalid BSON");

        auto const v = from_mongoac(mongoac_insert_one_model_get_document(model, error));
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(as_json(v) == as_json(x1));
    }

    SECTION("basic") {
        mongoac_insert_one_model_set_document(model, to_mongoac(x2), error);
        CHECK_MONGOAC_ERROR_OK(error);

        auto const actual = from_mongoac(mongoac_insert_one_model_get_document(model, error));
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(as_json(actual) == as_json(x2));
    }
}

TEST_CASE("set_namespace", "[mongoac][insert_one_model]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();
    auto const db = "db"_sv;
    auto const coll = "coll"_sv;
    auto const model_owner = make_unique(
        mongoac_insert_one_model_new({db, coll}, REQUIRE_MONGOAC_BSON_TMP("{}"_bson), error),
        &mongoac_insert_one_model_destroy);
    auto const model = model_owner.get();
    REQUIRE_MONGOAC_ERROR_OK(error);
    REQUIRE(model != nullptr);

    SECTION("null model") {
        mongoac_insert_one_model_set_namespace(nullptr, {db, coll});

        auto const [actual_db, actual_coll] = mongoac_insert_one_model_get_namespace(model);
        CHECK(from_mongoac(actual_db) == from_mongoac(db));
        CHECK(from_mongoac(actual_coll) == from_mongoac(coll));
    }

    SECTION("null db") {
        mongoac_insert_one_model_set_namespace(model, {{}, "coll1"_sv});

        auto const [actual_db, actual_coll] = mongoac_insert_one_model_get_namespace(model);
        CHECK(from_mongoac(actual_db) == from_mongoac(db));
        CHECK(from_mongoac(actual_coll) == from_mongoac(coll));
    }

    SECTION("null coll") {
        mongoac_insert_one_model_set_namespace(model, {"db1"_sv, {}});

        auto const [actual_db, actual_coll] = mongoac_insert_one_model_get_namespace(model);
        CHECK(from_mongoac(actual_db) == from_mongoac(db));
        CHECK(from_mongoac(actual_coll) == from_mongoac(coll));
    }

    SECTION("invalid db") {
        mongoac_insert_one_model_set_namespace(model, {"\xff"_sv, "coll1"_sv});

        auto const [actual_db, actual_coll] = mongoac_insert_one_model_get_namespace(model);
        CHECK(from_mongoac(actual_db) == from_mongoac(db));
        CHECK(from_mongoac(actual_coll) == from_mongoac(coll));
    }

    SECTION("invalid coll") {
        mongoac_insert_one_model_set_namespace(model, {"db1"_sv, "\xff"_sv});

        auto const [actual_db, actual_coll] = mongoac_insert_one_model_get_namespace(model);
        CHECK(from_mongoac(actual_db) == from_mongoac(db));
        CHECK(from_mongoac(actual_coll) == from_mongoac(coll));
    }

    SECTION("basic") {
        auto const expected_db = GENERATE(""_sv, "db1"_sv, "abc"_sv);
        auto const expected_coll = GENERATE(""_sv, "coll1"_sv, "def"_sv);

        mongoac_insert_one_model_set_namespace(model, {expected_db, expected_coll});

        auto const [actual_db, actual_coll] = mongoac_insert_one_model_get_namespace(model);
        CHECK(from_mongoac(actual_db) == from_mongoac(expected_db));
        CHECK(from_mongoac(actual_coll) == from_mongoac(expected_coll));
    }
}
