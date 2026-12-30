#!/usr/bin/env bash

set -o errexit

declare script_dir
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# shellcheck source=.evergreen/scripts/install-rust-toolchain.sh
. "${script_dir:?}/install-rust-toolchain.sh"

declare mongoc_dir
mongoc_dir="$(cd "${script_dir:?}/../.." && pwd)"

clippy_args=(
  --manifest-path "${mongoc_dir:?}/src/libmongoac/Cargo.toml"
  --locked
  --workspace
  --all-targets
)

warning_flags=(
  -D warnings
  -W clippy::correctness
  -W clippy::pedantic
  -A clippy::wildcard-imports
)

cargo clippy "${clippy_args[@]:?}" -- "${warning_flags[@]:?}"
