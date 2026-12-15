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

#include <mongoac/bulk_write_result.h>

//

#include <mongoac/test/memory.hh>

#include <catch2/catch_test_macros.hpp>

#include <cstdint>

using mongoac::test::make_unique;

TEST_CASE("destroy", "[mongoac][bulk_write_result]") {
    SECTION("null") {
        mongoac_bulk_write_result_destroy(nullptr);
        SUCCEED();
    }
}

TEST_CASE("clone", "[mongoac][bulk_write_result]") {
    SECTION("null") {
        auto const result = make_unique(mongoac_bulk_write_result_clone(nullptr), &mongoac_bulk_write_result_destroy);

        CHECK(result == nullptr);
    }
}

TEST_CASE("get_deleted_count", "[mongoac][bulk_write_result]") {
    SECTION("null") {
        CHECK(mongoac_bulk_write_result_get_deleted_count(nullptr) == std::int64_t{}); // Default::default()
    }
}

TEST_CASE("get_inserted_count", "[mongoac][bulk_write_result]") {
    SECTION("null") {
        CHECK(mongoac_bulk_write_result_get_inserted_count(nullptr) == std::int64_t{}); // Default::default()
    }
}

TEST_CASE("get_matched_count", "[mongoac][bulk_write_result]") {
    SECTION("null") {
        CHECK(mongoac_bulk_write_result_get_matched_count(nullptr) == std::int64_t{}); // Default::default()
    }
}

TEST_CASE("get_modified_count", "[mongoac][bulk_write_result]") {
    SECTION("null") {
        CHECK(mongoac_bulk_write_result_get_modified_count(nullptr) == std::int64_t{}); // Default::default()
    }
}

TEST_CASE("get_upserted_count", "[mongoac][bulk_write_result]") {
    SECTION("null") {
        CHECK(mongoac_bulk_write_result_get_upserted_count(nullptr) == std::int64_t{}); // Default::default()
    }
}
