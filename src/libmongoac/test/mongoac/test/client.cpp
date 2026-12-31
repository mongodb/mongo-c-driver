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

#include <mongoac/test/client.hh>

//

#include <mongoac/test/bson.hh>
#include <mongoac/test/memory.hh>
#include <mongoac/test/string.hh>

#include <mongoac/client.h>
#include <mongoac/database.h>
#include <mongoac/error.h>
#include <mongoac/string.h>

#include <bson/bson.h>

#include <catch2/catch_test_macros.hpp>

#include <charconv>
#include <cstdint>
#include <cstdlib>
#include <optional>
#include <ostream>
#include <string_view>
#include <system_error>

using mongoac::test::to_mongoac;

namespace mongoac::test {

mongoac_string_view_t default_uri() {
    if (auto const env = std::getenv("MONGOAC_TEST_URI")) {
        return to_mongoac(std::string_view(env));
    }

    return to_mongoac("mongodb://localhost:27017");
}

std::ostream& operator<<(std::ostream& os, topology_type type) {
    switch (type) {
        case topology_type::single:
            return os << "mongoac::test::single";
        case topology_type::replica_set:
            return os << "mongoac::test::replica_set";
        case topology_type::sharded:
            return os << "mongoac::test::sharded";
        default:
            return os << "mongoac::test::unknown (" << static_cast<int>(type) << ")";
    }
}

std::optional<topology_type> get_topology_type(mongoac_client_t const* client, mongoac_error_t* error) {
    using mongoac::test::operator""_sv;
    using mongoac::test::operator""_bson;

    auto const db = make_unique(mongoac_client_get_database(client, "admin"_sv, nullptr), &mongoac_database_destroy);

    auto const reply_owner = from_mongoac(mongoac_database_run_command(
        db.get(), nullptr, REQUIRE_MONGOAC_BSON_TMP(R"({"hello": 1})"_bson), nullptr, error));
    if (mongoac_error_code(error) != MONGOAC_ERROR_CODE_OK) {
        return {};
    }
    auto const reply = reply_owner.get();
    bson_iter_t iter = {};

    if (bson_iter_init_find(&iter, reply, "msg") && bson_iter_type(&iter) == BSON_TYPE_UTF8 &&
        std::string_view(bson_iter_utf8(&iter, nullptr)) == "isdbgrid") {
        return topology_type::sharded; // Mongos
    }

    if (bson_has_field(reply, "setName")) {
        return topology_type::replica_set; // RSPrimary, RSSecondary, RSArbiter, RSOther
    }

    if (bson_iter_init_find(&iter, reply, "isreplicaset") && bson_iter_as_bool(&iter)) {
        return topology_type::replica_set; // RSGhost
    }

    return topology_type::single; // Standalone
}

std::optional<server_version_type> get_server_version(mongoac_client_t const* client, mongoac_error_t* error) {
    using mongoac::test::operator""_sv;
    using mongoac::test::operator""_bson;

    auto const db = make_unique(mongoac_client_get_database(client, "admin"_sv, nullptr), &mongoac_database_destroy);

    auto const reply_owner = from_mongoac(mongoac_database_run_command(
        db.get(), nullptr, REQUIRE_MONGOAC_BSON_TMP(R"({"buildInfo": 1})"_bson), nullptr, error));
    if (mongoac_error_code(error) != MONGOAC_ERROR_CODE_OK) {
        return {};
    }

    auto const reply = reply_owner.get();
    bson_iter_t iter = {};
    if (!bson_iter_init_find(&iter, reply, "version") || bson_iter_type(&iter) != BSON_TYPE_UTF8) {
        return {};
    }

    // "X.Y.Z"
    auto str = [&] {
        std::uint32_t len = {};
        auto const ptr = bson_iter_utf8(&iter, &len);
        return std::string_view(ptr, len);
    }();

    server_version_type version = {};

    // "X.Y.Z" -> "Y.Z" -> "Z" -> ""
    auto const parse_number = [&](int& value) -> bool {
        auto const res = std::from_chars(str.data(), str.data() + str.size(), value);
        if (res.ec != std::errc()) {
            return false;
        }

        auto const dot_pos = static_cast<std::size_t>(res.ptr - str.data());
        str.remove_prefix(dot_pos + 1u);
        return true;
    };

    if (parse_number(version.major) && parse_number(version.minor) && parse_number(version.patch)) {
        return version;
    }

    return {};
}

} // namespace mongoac::test
