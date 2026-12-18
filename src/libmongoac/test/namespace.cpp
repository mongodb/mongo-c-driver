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

#include <mongoac/test/namespace.hh>

//

#include <catch2/catch_test_macros.hpp>

TEST_CASE("destroy", "[mongoac][namespace]") {
    SECTION("null") {
        mongoac_namespace_destroy({});
        SUCCEED();
    }
}

TEST_CASE("default", "[mongoac][namespace]") {
    auto const ns = mongoac_namespace_t{};

    CHECK(ns.db.ptr == nullptr);
    CHECK(ns.db.len == 0u);
    CHECK(ns.coll.ptr == nullptr);
    CHECK(ns.coll.len == 0u);
}

TEST_CASE("default", "[mongoac][namespace_view]") {
    auto const ns = mongoac_namespace_view_t{};

    CHECK(ns.db.ptr == nullptr);
    CHECK(ns.db.len == 0u);
    CHECK(ns.coll.ptr == nullptr);
    CHECK(ns.coll.len == 0u);
}
