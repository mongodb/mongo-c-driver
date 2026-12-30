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

#include <mongoac/test/string.hh>

#include <utility>

namespace mongoac::test {

namespace_type from_mongoac(mongoac_namespace_t&& ns) {
    return {from_mongoac(std::move(ns).db), from_mongoac(std::move(ns).coll)};
}

namespace_type from_mongoac(mongoac_namespace_t const& ns) {
    return {from_mongoac(ns.db), from_mongoac(ns.coll)};
}

} // namespace mongoac::test
