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

#include <mongoac/read_preference.h>

//

#include <mongoac/test/array.hh>
#include <mongoac/test/bson.hh>
#include <mongoac/test/error.hh>
#include <mongoac/test/memory.hh>
#include <mongoac/test/string.hh>

#include <mongoac/bson.h>
#include <mongoac/error.h>

#include <bson/bson.h>

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators_range.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <cstdint>
#include <string_view>
#include <unordered_map>

using mongoac::test::from_mongoac;
using mongoac::test::make_unique;
using mongoac::test::to_array;
using mongoac::test::to_bson;
using mongoac::test::operator""_bson;
using mongoac::test::as_json;
using mongoac::test::to_mongoac;

namespace {

constexpr auto mode_cases = to_array<mongoac_read_preference_mode_t>({
    MONGOAC_READ_PREFERENCE_MODE_PRIMARY,
    MONGOAC_READ_PREFERENCE_MODE_SECONDARY,
    MONGOAC_READ_PREFERENCE_MODE_PRIMARY_PREFERRED,
    MONGOAC_READ_PREFERENCE_MODE_SECONDARY_PREFERRED,
    MONGOAC_READ_PREFERENCE_MODE_NEAREST,
});

} // namespace

TEST_CASE("destroy", "[mongoac][read_preference]") {
    SECTION("null") {
        mongoac_read_preference_destroy(nullptr);
        SUCCEED();
    }
}

TEST_CASE("clone", "[mongoac][read_preference]") {
    SECTION("null") {
        auto const read_preference =
            make_unique(mongoac_read_preference_clone(nullptr), &mongoac_read_preference_destroy);

        CHECK(read_preference == nullptr);
    }

    SECTION("basic") {
        auto const mode = GENERATE(from_range(mode_cases));

        CAPTURE(mode);

        auto const source_owner = REQUIRE_MAKE_UNIQUE(mongoac_read_preference_new(), &mongoac_read_preference_destroy);
        auto const source = source_owner.get();

        mongoac_read_preference_set_mode(source, mode);

        auto const target_owner = make_unique(mongoac_read_preference_clone(source), &mongoac_read_preference_destroy);
        auto const target = target_owner.get();

        CHECK(target != nullptr);
        CHECK(target != source);
        CHECK(mongoac_read_preference_get_mode(target) == mode);
    }
}

TEST_CASE("new", "[mongoac][read_preference]") {
    SECTION("default") {
        auto const read_preference_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_read_preference_new(), &mongoac_read_preference_destroy);
        auto const read_preference = read_preference_owner.get();

        CHECK(mongoac_read_preference_get_mode(read_preference) == MONGOAC_READ_PREFERENCE_MODE_PRIMARY);
        CHECK(mongoac_read_preference_get_max_staleness_is_none(read_preference));
    }
}

TEST_CASE("get_max_staleness_as_secs", "[mongoac][read_preference]") {
    SECTION("null") {
        CHECK(mongoac_read_preference_get_max_staleness_as_secs(nullptr) == std::uint64_t{}); // Default::default()
    }

    SECTION("default") {
        auto const v = GENERATE(from_range(mode_cases));

        CAPTURE(v);

        auto const read_preference_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_read_preference_new(), &mongoac_read_preference_destroy);
        auto const read_preference = read_preference_owner.get();

        mongoac_read_preference_set_mode(read_preference, v);

        CHECK(mongoac_read_preference_get_max_staleness_as_secs(read_preference) == 0u);
    }
}

TEST_CASE("get_max_staleness_is_none", "[mongoac][read_preference]") {
    SECTION("null") {
        CHECK(mongoac_read_preference_get_max_staleness_is_none(nullptr));
    }

    SECTION("default") {
        auto const v = GENERATE(from_range(mode_cases));

        CAPTURE(v);

        auto const read_preference_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_read_preference_new(), &mongoac_read_preference_destroy);
        auto const read_preference = read_preference_owner.get();

        mongoac_read_preference_set_mode(read_preference, v);

        CHECK(mongoac_read_preference_get_max_staleness_is_none(read_preference));
    }
}

TEST_CASE("get_mode", "[mongoac][read_preference]") {
    SECTION("null") {
        CHECK(mongoac_read_preference_get_mode(nullptr) == MONGOAC_READ_PREFERENCE_MODE_UNKNOWN);
    }

    SECTION("default") {
        auto const v = GENERATE(from_range(mode_cases));

        CAPTURE(v);

        auto const read_preference_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_read_preference_new(), &mongoac_read_preference_destroy);
        auto const read_preference = read_preference_owner.get();

        mongoac_read_preference_set_mode(read_preference, v);

        CHECK(mongoac_read_preference_get_mode(read_preference) == v);
    }
}

TEST_CASE("get_tag_sets_get_as_document", "[mongoac][read_preference]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null") {
        auto const result = mongoac_read_preference_get_tag_sets_get_as_document(nullptr, 0, error);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK(result.ptr == nullptr);
        CHECK(result.len == std::uintptr_t{}); // Default::default()
        mongoac_bson_destroy(result);
    }

    SECTION("none") {
        auto const v = GENERATE(from_range(mode_cases));

        CAPTURE(v);

        auto const read_preference_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_read_preference_new(), &mongoac_read_preference_destroy);
        auto const read_preference = read_preference_owner.get();

        mongoac_read_preference_set_mode(read_preference, v);

        auto const index = GENERATE(values<std::uintptr_t>({0, 1, 2}));

        auto const result = mongoac_read_preference_get_tag_sets_get_as_document(read_preference, index, error);
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(result.ptr == nullptr);
        CHECK(result.len == 0u);
        mongoac_bson_destroy(result);
    }
}

TEST_CASE("get_tag_sets_len", "[mongoac][read_preference]") {
    SECTION("null") {
        CHECK(mongoac_read_preference_get_tag_sets_len(nullptr) == std::uintptr_t{}); // Default::default()
    }

    SECTION("none") {
        auto const v = GENERATE(from_range(mode_cases));

        CAPTURE(v);

        auto const read_preference_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_read_preference_new(), &mongoac_read_preference_destroy);
        auto const read_preference = read_preference_owner.get();

        mongoac_read_preference_set_mode(read_preference, v);

        CHECK(mongoac_read_preference_get_tag_sets_len(read_preference) == 0u);
    }
}

TEST_CASE("get_tag_sets_as_documents", "[mongoac][read_preference]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();

    SECTION("null") {
        auto const result = from_mongoac(mongoac_read_preference_get_tag_sets_as_documents(nullptr, error));
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK(result == nullptr);
        CHECK(result.get_deleter().len == std::uintptr_t{}); // Default::default()
    }

    SECTION("none") {
        auto const v = GENERATE(from_range(mode_cases));

        CAPTURE(v);

        auto const read_preference_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_read_preference_new(), &mongoac_read_preference_destroy);
        auto const read_preference = read_preference_owner.get();

        mongoac_read_preference_set_mode(read_preference, v);

        auto const result = from_mongoac(mongoac_read_preference_get_tag_sets_as_documents(read_preference, error));
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(result == nullptr);
        CHECK(result.get_deleter().len == 0u);
    }
}

TEST_CASE("set_max_staleness_from_secs", "[mongoac][read_preference]") {
    SECTION("null") {
        mongoac_read_preference_set_max_staleness_from_secs(nullptr, 123);
        SUCCEED();
    }

    SECTION("basic") {
        auto const v = GENERATE(from_range(mode_cases));

        CAPTURE(v);

        auto const read_preference_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_read_preference_new(), &mongoac_read_preference_destroy);
        auto const read_preference = read_preference_owner.get();

        mongoac_read_preference_set_mode(read_preference, v);
        mongoac_read_preference_set_max_staleness_from_secs(read_preference, 123);

        if (v == MONGOAC_READ_PREFERENCE_MODE_PRIMARY) {
            CHECK(mongoac_read_preference_get_max_staleness_is_none(read_preference));
            CHECK(mongoac_read_preference_get_max_staleness_as_secs(read_preference) == 0u);
        } else {
            CHECK_FALSE(mongoac_read_preference_get_max_staleness_is_none(read_preference));
            CHECK(mongoac_read_preference_get_max_staleness_as_secs(read_preference) == 123);
        }
    }
}

TEST_CASE("set_max_staleness_none", "[mongoac][read_preference]") {
    SECTION("null") {
        mongoac_read_preference_set_max_staleness_none(nullptr);
        SUCCEED();
    }

    SECTION("clears") {
        auto const read_preference_owner =
            REQUIRE_MAKE_UNIQUE(mongoac_read_preference_new(), &mongoac_read_preference_destroy);
        auto const read_preference = read_preference_owner.get();

        mongoac_read_preference_set_mode(read_preference, MONGOAC_READ_PREFERENCE_MODE_SECONDARY);
        mongoac_read_preference_set_max_staleness_from_secs(read_preference, 123);

        CHECK_FALSE(mongoac_read_preference_get_max_staleness_is_none(read_preference));
        CHECK(mongoac_read_preference_get_max_staleness_as_secs(read_preference) == 123);

        mongoac_read_preference_set_max_staleness_none(read_preference);

        CHECK(mongoac_read_preference_get_max_staleness_is_none(read_preference));
        CHECK(mongoac_read_preference_get_max_staleness_as_secs(read_preference) == 0u);
    }
}

TEST_CASE("set_mode", "[mongoac][read_preference]") {
    auto const read_preference_owner =
        REQUIRE_MAKE_UNIQUE(mongoac_read_preference_new(), &mongoac_read_preference_destroy);
    auto const read_preference = read_preference_owner.get();

    SECTION("null") {
        mongoac_read_preference_set_mode(nullptr, MONGOAC_READ_PREFERENCE_MODE_PRIMARY);
        SUCCEED();
    }

    SECTION("fields") {
        auto const source_mode = GENERATE(from_range(mode_cases));
        auto const target_mode = GENERATE(from_range(mode_cases));

        CAPTURE(source_mode);
        CAPTURE(target_mode);

        mongoac_read_preference_set_mode(read_preference, source_mode);
        mongoac_read_preference_set_max_staleness_from_secs(read_preference, 123);

        mongoac_read_preference_set_mode(read_preference, target_mode);

        CHECK(mongoac_read_preference_get_mode(read_preference) == target_mode);

        if (source_mode == MONGOAC_READ_PREFERENCE_MODE_PRIMARY ||
            target_mode == MONGOAC_READ_PREFERENCE_MODE_PRIMARY) {
            CHECK(mongoac_read_preference_get_max_staleness_is_none(read_preference));
        } else {
            CHECK(mongoac_read_preference_get_max_staleness_as_secs(read_preference) == 123);
        }
    }

    SECTION("unknown") {
        mongoac_read_preference_set_mode(read_preference, MONGOAC_READ_PREFERENCE_MODE_SECONDARY);
        mongoac_read_preference_set_max_staleness_from_secs(read_preference, 123);

        mongoac_read_preference_set_mode(read_preference, MONGOAC_READ_PREFERENCE_MODE_UNKNOWN);

        CHECK(mongoac_read_preference_get_mode(read_preference) == MONGOAC_READ_PREFERENCE_MODE_SECONDARY);
        CHECK(mongoac_read_preference_get_max_staleness_as_secs(read_preference) == 123);
    }
}

TEST_CASE("set_tag_sets_none", "[mongoac][read_preference]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();
    auto const read_preference_owner =
        REQUIRE_MAKE_UNIQUE(mongoac_read_preference_new(), &mongoac_read_preference_destroy);
    auto const read_preference = read_preference_owner.get();

    REQUIRE(mongoac_read_preference_get_mode(read_preference) == MONGOAC_READ_PREFERENCE_MODE_PRIMARY);

    SECTION("null") {
        mongoac_read_preference_set_tag_sets_none(nullptr);
        SUCCEED();
    }

    SECTION("primary") {
        mongoac_read_preference_set_tag_sets_none(read_preference);
        CHECK(mongoac_read_preference_get_tag_sets_len(read_preference) == 0u);
    }

    SECTION("basic") {
        auto const mode = GENERATE(from_range(mode_cases.begin() + 1u, mode_cases.end())); // Exclude "primary".
        CAPTURE(mode);
        mongoac_read_preference_set_mode(read_preference, mode);

        {
            CHECK(mongoac_read_preference_get_tag_sets_len(read_preference) == 0u);
            mongoac_read_preference_set_tag_sets_none(read_preference);
            CHECK(mongoac_read_preference_get_tag_sets_len(read_preference) == 0u);
        }

        {
            mongoac_read_preference_set_tag_sets_push_document(read_preference, {}, error);
            REQUIRE_MONGOAC_ERROR_OK(error);

            CHECK(mongoac_read_preference_get_tag_sets_len(read_preference) == 1u);
            mongoac_read_preference_set_tag_sets_none(read_preference);
            CHECK(mongoac_read_preference_get_tag_sets_len(read_preference) == 0u);
        }

        auto const result = mongoac_read_preference_get_tag_sets_as_documents(read_preference, error);
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(result.ptr == nullptr);
        CHECK(result.len == 0u);
        mongoac_bson_array_destroy(result);
    }
}

TEST_CASE("set_tag_sets_push_document", "[mongoac][read_preference]") {
    auto const error_owner = REQUIRE_MAKE_UNIQUE(mongoac_error_new(), &mongoac_error_destroy);
    auto const error = error_owner.get();
    auto read_preference_owner = REQUIRE_MAKE_UNIQUE(mongoac_read_preference_new(), &mongoac_read_preference_destroy);
    auto const read_preference = read_preference_owner.get();

    REQUIRE(mongoac_read_preference_get_mode(read_preference) == MONGOAC_READ_PREFERENCE_MODE_PRIMARY);

    SECTION("null read preference") {
        mongoac_read_preference_set_tag_sets_push_document(nullptr, {}, error);
        CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
        CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "read_preference: must not be null");
    }

    SECTION("invalid input") {
        // Validated regardless of mode.
        auto const mode = GENERATE(from_range(mode_cases));
        CAPTURE(mode);
        mongoac_read_preference_set_mode(read_preference, mode);

        SECTION("invalid BSON") {
            auto const len = GENERATE(values<std::uintptr_t>({0u, 1u}));
            CAPTURE(len);
            std::uint8_t const bytes = {};
            mongoac_read_preference_set_tag_sets_push_document(read_preference, {&bytes, len}, error);
            CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
            CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "v: invalid BSON");
            CHECK(mongoac_read_preference_get_tag_sets_len(read_preference) == 0u);
        }

        auto const primary = mode == MONGOAC_READ_PREFERENCE_MODE_PRIMARY;
        auto const expected_len = primary ? std::uintptr_t{} : std::uintptr_t{1};
        if (!primary) {
            auto const tags = REQUIRE_MAKE_UNIQUE(R"({"key1": "value1"})"_bson, &bson_destroy);
            mongoac_read_preference_set_tag_sets_push_document(read_preference, to_mongoac(tags.get()), error);
            REQUIRE_MONGOAC_ERROR_OK(error);
        }
        REQUIRE(mongoac_read_preference_get_tag_sets_len(read_preference) == expected_len);

        SECTION("type mismatch: int32") {
            auto const entry = GENERATE(
                table<std::string_view, char const*>({
                    {R"({"key1": 123})", "tag set element at index 0: must be a string"},
                    {R"({"key1": "value4", "key2": 123})", "tag set element at index 1: must be a string"},
                    {R"({"key1": "value4", "key2": "value2", "key3": 123})",
                     "tag set element at index 2: must be a string"},
                }));
            auto const json = std::get<0>(entry);
            auto const msg = std::get<1>(entry);
            auto const tags = REQUIRE_MAKE_UNIQUE(operator""_bson(json.data(), json.size()), &bson_destroy);

            mongoac_read_preference_set_tag_sets_push_document(read_preference, to_mongoac(tags.get()), error);
            CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
            CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, msg);
            CHECK(mongoac_read_preference_get_tag_sets_len(read_preference) == expected_len);
        }

        SECTION("malformed field") {
            // A BSON document envelope with a string element missing its value.
            std::uint8_t const bytes[] = {8, 0, 0, 0, BSON_TYPE_UTF8, 'x', 0, 0};
            mongoac_read_preference_set_tag_sets_push_document(read_preference, {bytes, sizeof(bytes)}, error);
            CHECK_MONGOAC_ERROR_INVALID_ARGUMENT(error);
            CHECK_MONGOAC_ERROR_MESSAGE_CONTAINS(error, "tag set element at index 0:");
            CHECK(mongoac_read_preference_get_tag_sets_len(read_preference) == expected_len);
        }
    }

    SECTION("empty view") {
        auto const mode = GENERATE(from_range(mode_cases));
        auto const len = GENERATE(values<std::uintptr_t>({0u, UINTPTR_MAX}));
        CAPTURE(mode, len);
        mongoac_read_preference_set_mode(read_preference, mode);

        mongoac_read_preference_set_tag_sets_push_document(read_preference, {nullptr, len}, error);
        REQUIRE_MONGOAC_ERROR_OK(error);

        if (mode == MONGOAC_READ_PREFERENCE_MODE_PRIMARY) {
            CHECK(mongoac_read_preference_get_tag_sets_len(read_preference) == 0u);
        } else {
            REQUIRE(mongoac_read_preference_get_tag_sets_len(read_preference) == 1u);
            auto const result =
                from_mongoac(mongoac_read_preference_get_tag_sets_get_as_document(read_preference, 0, error));
            REQUIRE_MONGOAC_ERROR_OK(error);
            auto const doc = REQUIRE_BSON_STATIC(result);
            CHECK(bson_empty(&doc));
        }
    }

    SECTION("primary") {
        mongoac_read_preference_set_tag_sets_push_document(read_preference, {}, error);
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(mongoac_read_preference_get_tag_sets_len(read_preference) == 0u);
    }

    SECTION("basic") {
        auto const mode = GENERATE(from_range(mode_cases.begin() + 1u, mode_cases.end())); // Exclude "primary".
        CAPTURE(mode);
        mongoac_read_preference_set_mode(read_preference, mode);

        // Duplicate "key2": "value2" is overwridded by "value3".
        mongoac_read_preference_set_tag_sets_push_document(
            read_preference,
            to_mongoac(
                REQUIRE_MAKE_UNIQUE(R"({"key1": "value1", "key2": "value2", "key2": "value3"})"_bson, &bson_destroy)
                    .get()),
            error);
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(mongoac_read_preference_get_tag_sets_len(read_preference) == 1);

        {
            auto const tag_sets =
                from_mongoac(mongoac_read_preference_get_tag_sets_as_documents(read_preference, error));
            CHECK_MONGOAC_ERROR_OK(error);
            REQUIRE(tag_sets != nullptr);
            REQUIRE(tag_sets.get_deleter().len == 1u);

            {
                auto const tag_set_owner = from_mongoac(tag_sets[0]);
                auto const tag_set = tag_set_owner.get();
                REQUIRE(tag_set != nullptr);
                CAPTURE(as_json(*tag_set));
                REQUIRE(bson_count_keys(tag_set) == 2);

                auto const key1_iter = REQUIRE_BSON_ITER_FIND(*tag_set, "key1");
                auto const key2_iter = REQUIRE_BSON_ITER_FIND(*tag_set, "key2");

                CHECK_THAT(bson_iter_utf8(&key1_iter, nullptr), Catch::Matchers::Equals("value1"));
                CHECK_THAT(bson_iter_utf8(&key2_iter, nullptr), Catch::Matchers::Equals("value3"));

                auto const e0_owner =
                    from_mongoac(mongoac_read_preference_get_tag_sets_get_as_document(read_preference, 0u, error));
                auto const e0 = e0_owner.get();
                REQUIRE(e0 != nullptr);
                CAPTURE(as_json(*e0));
                CHECK(bson_equal(tag_set, e0));
            }

            {
                auto const e1 =
                    from_mongoac(mongoac_read_preference_get_tag_sets_get_as_document(read_preference, 1u, error));
                CHECK(e1 == nullptr);
            }
        }

        mongoac_read_preference_set_tag_sets_push_document(read_preference, {}, error);
        CHECK_MONGOAC_ERROR_OK(error);
        CHECK(mongoac_read_preference_get_tag_sets_len(read_preference) == 2);

        {
            auto const tag_sets =
                from_mongoac(mongoac_read_preference_get_tag_sets_as_documents(read_preference, error));
            CHECK_MONGOAC_ERROR_OK(error);
            REQUIRE(tag_sets != nullptr);
            REQUIRE(tag_sets.get_deleter().len == 2u);

            {
                auto const tag_set_owner = from_mongoac(tag_sets[0]);
                auto const tag_set = tag_set_owner.get();
                REQUIRE(tag_set != nullptr);
                CAPTURE(as_json(*tag_set));
                REQUIRE(bson_count_keys(tag_set) == 2);

                auto const key1_iter = REQUIRE_BSON_ITER_FIND(*tag_set, "key1");
                auto const key2_iter = REQUIRE_BSON_ITER_FIND(*tag_set, "key2");

                CHECK_THAT(bson_iter_utf8(&key1_iter, nullptr), Catch::Matchers::Equals("value1"));
                CHECK_THAT(bson_iter_utf8(&key2_iter, nullptr), Catch::Matchers::Equals("value3"));

                auto const e0_owner =
                    from_mongoac(mongoac_read_preference_get_tag_sets_get_as_document(read_preference, 0u, error));
                auto const e0 = e0_owner.get();
                REQUIRE(e0 != nullptr);
                CAPTURE(as_json(*e0));
                CHECK(bson_equal(tag_set, e0));
            }

            {
                auto const tag_set_owner = from_mongoac(tag_sets[1]);
                auto const tag_set = tag_set_owner.get();
                REQUIRE(tag_set != nullptr);
                CAPTURE(as_json(*tag_set));
                REQUIRE(bson_count_keys(tag_set) == 0);

                auto const e0_owner =
                    from_mongoac(mongoac_read_preference_get_tag_sets_get_as_document(read_preference, 1u, error));
                auto const e0 = e0_owner.get();
                REQUIRE(e0 != nullptr);
                CAPTURE(as_json(*e0));
                CHECK(bson_equal(tag_set, e0));
            }
        }
    }
}
