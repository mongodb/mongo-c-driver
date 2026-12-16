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

#include <mongoac/write_model.h>

//

#include <mongoac/test/array.hh>
#include <mongoac/test/bson.hh>
#include <mongoac/test/error.hh>
#include <mongoac/test/memory.hh>
#include <mongoac/test/string.hh>

#include <mongoac/delete_many_model.h>
#include <mongoac/delete_one_model.h>
#include <mongoac/error.h>
#include <mongoac/insert_one_model.h>
#include <mongoac/namespace.h>
#include <mongoac/replace_one_model.h>
#include <mongoac/update_many_model.h>
#include <mongoac/update_one_model.h>

#include <bson/bson.h>

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include <cstddef>

using mongoac::test::operator""_bson;
using mongoac::test::operator""_sv;
using mongoac::test::as_json;
using mongoac::test::from_mongoac;
using mongoac::test::make_unique;
using mongoac::test::to_array;
using mongoac::test::to_mongoac;

TEST_CASE("destroy", "[mongoac][write_model]") {
    mongoac_write_model_destroy(nullptr);
    SUCCEED();
}

TEST_CASE("clone", "[mongoac][write_model]") {
    SECTION("null") {
        auto const model = make_unique(mongoac_write_model_clone(nullptr), &mongoac_write_model_destroy);
        CHECK(model == nullptr);
    }

    SECTION("basic") {
        auto const models = to_array({
            REQUIRE_MAKE_UNIQUE(
                mongoac_write_model_from_insert_one_move(mongoac_insert_one_model_new(
                    {"db"_sv, "coll"_sv}, REQUIRE_MONGOAC_BSON_TMP(R"({"x": 1})"_bson), nullptr)),
                &mongoac_write_model_destroy),
        });
        auto const idx = GENERATE_REF(range<std::size_t>(0u, models.size()));
        auto const& model = models[idx].get();
        CAPTURE(idx);

        auto const clone_owner = make_unique(mongoac_write_model_clone(model), &mongoac_write_model_destroy);
        auto const clone = clone_owner.get();
        REQUIRE(clone != nullptr);

        CHECK(mongoac_write_model_get_delete_many(clone) == nullptr);
        CHECK(mongoac_write_model_get_delete_one(clone) == nullptr);
        CHECK(mongoac_write_model_get_insert_one(clone) != nullptr);
        CHECK(mongoac_write_model_get_replace_one(clone) == nullptr);
        CHECK(mongoac_write_model_get_update_many(clone) == nullptr);
        CHECK(mongoac_write_model_get_update_one(clone) == nullptr);
    }
}

TEST_CASE("from_delete_many", "[mongoac][write_model]") {
    SECTION("null") {
        auto const model = make_unique(mongoac_write_model_from_delete_many(nullptr), &mongoac_write_model_destroy);
        CHECK(model == nullptr);
    }

    // TODO
}

TEST_CASE("from_delete_many_move", "[mongoac][write_model]") {
    SECTION("null") {
        auto const model =
            make_unique(mongoac_write_model_from_delete_many_move(nullptr), &mongoac_write_model_destroy);
        CHECK(model == nullptr);
    }

    // TODO
}

TEST_CASE("from_delete_one", "[mongoac][write_model]") {
    SECTION("null") {
        auto const model = make_unique(mongoac_write_model_from_delete_one(nullptr), &mongoac_write_model_destroy);
        CHECK(model == nullptr);
    }

    // TODO
}

TEST_CASE("from_delete_one_move", "[mongoac][write_model]") {
    SECTION("null") {
        auto const model = make_unique(mongoac_write_model_from_delete_one_move(nullptr), &mongoac_write_model_destroy);
        CHECK(model == nullptr);
    }

    // TODO
}

TEST_CASE("from_insert_one", "[mongoac][write_model]") {
    auto const error_owner = make_unique(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null") {
        auto const model = make_unique(mongoac_write_model_from_insert_one(nullptr), &mongoac_write_model_destroy);
        CHECK(model == nullptr);
    }

    SECTION("basic") {
        auto const insert_one_expected = REQUIRE_MAKE_UNIQUE(
            mongoac_insert_one_model_new({"db"_sv, "coll"_sv}, REQUIRE_MONGOAC_BSON_TMP(R"({"x": 1})"_bson), nullptr),
            &mongoac_insert_one_model_destroy);

        auto const model = REQUIRE_MAKE_UNIQUE(
            mongoac_write_model_from_insert_one(insert_one_expected.get()), &mongoac_write_model_destroy);

        CHECK(model != nullptr);

        auto const insert_one_actual = mongoac_write_model_get_insert_one(model.get());
        REQUIRE(insert_one_actual != nullptr);

        {
            auto const expected = mongoac_insert_one_model_get_namespace(insert_one_expected.get());
            auto const actual = mongoac_insert_one_model_get_namespace(insert_one_actual);
            CHECK(actual.db == expected.db);
            CHECK(actual.coll == expected.coll);
        }

        {
            auto const expected = from_mongoac(mongoac_insert_one_model_get_document(insert_one_expected.get(), error));
            auto const actual = from_mongoac(mongoac_insert_one_model_get_document(insert_one_actual, error));
            CHECK_MONGOAC_ERROR_OK(error);
            CHECK(as_json(actual) == as_json(expected));
        }
    }
}

TEST_CASE("from_insert_one_move", "[mongoac][write_model]") {
    auto const error_owner = make_unique(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null") {
        auto const model = make_unique(mongoac_write_model_from_insert_one_move(nullptr), &mongoac_write_model_destroy);
        CHECK(model == nullptr);
    }

    SECTION("basic") {
        auto const expected_ns = mongoac_namespace_view_t{"db"_sv, "coll"_sv};
        auto const expected_doc = REQUIRE_MAKE_UNIQUE(R"({"x": 1})"_bson, &bson_destroy);

        auto const model = REQUIRE_MAKE_UNIQUE(
            mongoac_write_model_from_insert_one_move(
                mongoac_insert_one_model_new(expected_ns, to_mongoac(expected_doc), nullptr)),
            &mongoac_write_model_destroy);

        auto const insert_one_actual = mongoac_write_model_get_insert_one(model.get());
        REQUIRE(insert_one_actual != nullptr);

        {
            auto const actual = mongoac_insert_one_model_get_namespace(insert_one_actual);
            CHECK(actual.db == expected_ns.db);
            CHECK(actual.coll == expected_ns.coll);
        }

        {
            auto const actual = from_mongoac(mongoac_insert_one_model_get_document(insert_one_actual, error));
            CHECK_MONGOAC_ERROR_OK(error);
            CHECK(as_json(actual) == as_json(expected_doc));
        }
    }
}

TEST_CASE("from_replace_one", "[mongoac][write_model]") {
    SECTION("null") {
        auto const model = make_unique(mongoac_write_model_from_replace_one(nullptr), &mongoac_write_model_destroy);
        CHECK(model == nullptr);
    }

    // TODO
}

TEST_CASE("from_replace_one_move", "[mongoac][write_model]") {
    SECTION("null") {
        auto const model =
            make_unique(mongoac_write_model_from_replace_one_move(nullptr), &mongoac_write_model_destroy);
        CHECK(model == nullptr);
    }

    // TODO
}

TEST_CASE("from_update_many", "[mongoac][write_model]") {
    SECTION("null") {
        auto const model = make_unique(mongoac_write_model_from_update_many(nullptr), &mongoac_write_model_destroy);
        CHECK(model == nullptr);
    }

    // TODO
}

TEST_CASE("from_update_many_move", "[mongoac][write_model]") {
    SECTION("null") {
        auto const model =
            make_unique(mongoac_write_model_from_update_many_move(nullptr), &mongoac_write_model_destroy);
        CHECK(model == nullptr);
    }

    // TODO
}

TEST_CASE("from_update_one", "[mongoac][write_model]") {
    SECTION("null") {
        auto const model = make_unique(mongoac_write_model_from_update_one(nullptr), &mongoac_write_model_destroy);
        CHECK(model == nullptr);
    }

    // TODO
}

TEST_CASE("from_update_one_move", "[mongoac][write_model]") {
    SECTION("null") {
        auto const model = make_unique(mongoac_write_model_from_update_one_move(nullptr), &mongoac_write_model_destroy);
        CHECK(model == nullptr);
    }

    // TODO
}

TEST_CASE("get_delete_many", "[mongoac][write_model]") {
    SECTION("null") {
        auto const result = mongoac_write_model_get_delete_many(nullptr);
        CHECK(result == nullptr);
    }

    // TODO: CDRIVER-6630
}

TEST_CASE("get_delete_one", "[mongoac][write_model]") {
    SECTION("null") {
        auto const result = mongoac_write_model_get_delete_one(nullptr);
        CHECK(result == nullptr);
    }

    // TODO: CDRIVER-6629
}

TEST_CASE("get_insert_one", "[mongoac][write_model]") {
    auto const error_owner = make_unique(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null") {
        CHECK(mongoac_write_model_get_insert_one(nullptr) == nullptr);
    }

    SECTION("basic") {
        auto const ns = mongoac_namespace_view_t{"db"_sv, "coll"_sv};
        auto const doc = REQUIRE_MAKE_UNIQUE(R"({"x": 1})"_bson, &bson_destroy);
        auto const model = REQUIRE_MAKE_UNIQUE(
            mongoac_write_model_from_insert_one_move(mongoac_insert_one_model_new(ns, to_mongoac(doc), nullptr)),
            &mongoac_write_model_destroy);

        auto const insert_one = mongoac_write_model_get_insert_one(model.get());
        REQUIRE(insert_one != nullptr);
        CHECK(mongoac_write_model_get_insert_one(model.get()) == insert_one);

        {
            auto const v = mongoac_insert_one_model_get_namespace(insert_one);
            CHECK(v.db == ns.db);
            CHECK(v.coll == ns.coll);
        }

        {
            auto const v = from_mongoac(mongoac_insert_one_model_get_document(insert_one, error));
            CHECK_MONGOAC_ERROR_OK(error);
            CHECK(as_json(v) == as_json(doc));
        }

        CHECK(mongoac_write_model_get_delete_one(model.get()) == nullptr);
        CHECK(mongoac_write_model_get_delete_many(model.get()) == nullptr);
        CHECK(mongoac_write_model_get_replace_one(model.get()) == nullptr);
        CHECK(mongoac_write_model_get_update_one(model.get()) == nullptr);
        CHECK(mongoac_write_model_get_update_many(model.get()) == nullptr);
    }
}

TEST_CASE("get_replace_one", "[mongoac][write_model]") {
    SECTION("null") {
        auto const result = mongoac_write_model_get_replace_one(nullptr);
        CHECK(result == nullptr);
    }

    // TODO
}

TEST_CASE("get_update_many", "[mongoac][write_model]") {
    SECTION("null") {
        auto const result = mongoac_write_model_get_update_many(nullptr);
        CHECK(result == nullptr);
    }

    // TODO
}

TEST_CASE("get_update_one", "[mongoac][write_model]") {
    SECTION("null") {
        auto const result = mongoac_write_model_get_update_one(nullptr);
        CHECK(result == nullptr);
    }

    // TODO
}
