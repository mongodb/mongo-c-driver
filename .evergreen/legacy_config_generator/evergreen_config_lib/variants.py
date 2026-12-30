# Copyright 2009-present MongoDB, Inc.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#   http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

from collections import OrderedDict as OD

from evergreen_config_generator.variants import Variant

mobile_flags = (
    ' -DCMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY'
    ' -DCMAKE_FIND_ROOT_PATH_MODE_PACKAGE=ONLY'
    ' -DCMAKE_FIND_ROOT_PATH_MODE_PROGRAM=NEVER'
    ' -DCMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY'
)


def days(n: int) -> int:
    "Calculate the number of minutes in the given number of days"
    return n * 24 * 60


all_variants = [
    Variant(
        'abi-compliance-check',
        'ABI Compliance Check',
        ['ubuntu2204-small', 'ubuntu2204-medium', 'ubuntu2204-large'],
        ['abi-compliance-check'],
    ),
    Variant(
        'smoke',
        'Smoke Tests',
        'ubuntu2204-small',
        [
            'make-docs',
            'kms-divergence-check',
            'release-compile',
            'debug-compile-no-counters',
            'compile-tracing',
            'link-with-cmake',
            'link-with-cmake-ssl',
            'link-with-cmake-snappy',
            'verify-headers',
            OD([('name', 'link-with-cmake-mac'), ('distros', ['macos-15-arm64'])]),
            OD([('name', 'link-with-cmake-windows'), ('distros', ['windows-2022-latest-large'])]),
            OD([('name', 'link-with-cmake-windows-ssl'), ('distros', ['windows-2022-latest-large'])]),
            OD([('name', 'link-with-cmake-windows-snappy'), ('distros', ['windows-2022-latest-large'])]),
            OD([('name', 'link-with-cmake-mingw'), ('distros', ['windows-2022-latest-large'])]),
            OD([('name', 'link-with-pkg-config'), ('distros', ['ubuntu2204-large'])]),
            OD([('name', 'link-with-pkg-config-mac'), ('distros', ['macos-15-arm64'])]),
            'link-with-pkg-config-ssl',
            'link-with-bson',
            OD([('name', 'link-with-bson-windows'), ('distros', ['windows-2022-latest-large'])]),
            OD([('name', 'link-with-bson-mac'), ('distros', ['macos-15-arm64'])]),
            OD([('name', 'link-with-bson-mingw'), ('distros', ['windows-2022-latest-large'])]),
            'check-headers',
            'debug-compile-with-warnings',
            'install-libmongoc-after-libbson',
        ],
        {
            # Disable the MongoDB legacy shell download, which is not available in 5.0 for u22
            'SKIP_LEGACY_SHELL': '1'
        },
        tags=['pr-merge-gate'],
    ),
    Variant(
        'clang12-i686',
        'Clang 12 (i686) (Ubuntu 22.04)',
        'ubuntu2204-large',
        [
            'release-compile',
            'debug-compile-nosasl-nossl',
            '.debug-compile !.sspi .nossl .nosasl',
            '.latest .nossl .nosasl',
        ],
        {'CC': 'clang-12', 'MARCH': 'i686'},
    ),
    Variant(
        'gcc82rhel',
        'GCC 8.2 (RHEL 8.0)',
        'rhel80-test',
        [
            '.hardened',
            '.compression !.snappy !.zstd',
            'release-compile',
            'debug-compile-nosasl-nossl',
            'debug-compile-nosasl-openssl',
            'debug-compile-sasl-openssl',
            '.authentication-tests .openssl',
            '.latest .nossl',
        ],
        {'CC': 'gcc'},
    ),
    Variant(
        'gcc102',
        'GCC 10.2 (Debian 11.0)',
        'debian11-latest-large',
        ['release-compile', 'debug-compile-nosasl-nossl', '.7.0 .nossl'],  # Test server 7.0. Debian 11 is EOL for 8.0.
        {'CC': 'gcc'},
    ),
    Variant(
        'gcc11-i686',
        'GCC 11 (i686) (Ubuntu 22.04)',
        'ubuntu2204-large',
        ['release-compile', 'debug-compile-nosasl-nossl', '.latest .nossl .nosasl'],
        {'CC': 'gcc', 'MARCH': 'i686'},
    ),
    Variant(
        'gcc13',
        'GCC 13 (Ubuntu 24.04)',
        'ubuntu2404-large',
        [
            '.compression !.zstd',
            'debug-compile-nosrv',
            'release-compile',
            'debug-compile-nosasl-nossl',
            'debug-compile-sasl-openssl',
            'debug-compile-nosasl-openssl',
            '.authentication-tests .openssl',
            '.authentication-tests .asan',
            '.test-coverage',
            '.latest .nossl',
            'retry-true-latest-server',
            'test-dns-openssl',
            'test-dns-auth-openssl',
            'test-dns-loadbalanced-openssl',
        ],
        {'CC': 'gcc'},
    ),
    Variant(
        'darwin',
        '*Darwin, macOS (Apple LLVM)',
        'macos-15-arm64',
        [
            '.compression !.snappy',
            'release-compile',
            'debug-compile-nosasl-nossl',
            'debug-compile-nosrv',
            'debug-compile-sasl-darwinssl',
            'debug-compile-nosasl-nossl',
            '.authentication-tests .darwinssl',
            '.latest .nossl',
            'test-dns-darwinssl',
            'test-dns-auth-darwinssl',
            'debug-compile-lto',
            'debug-compile-lto-thin',
            'debug-compile-aws',
            'test-aws-openssl-regular-latest',
        ],
        {'CC': 'clang'},
    ),
    Variant(
        'darwin-intel',
        '*Darwin, Intel macOS (Apple LLVM)',
        'macos-15-amd64',
        [
            'debug-compile-aws',
            'debug-compile-rdtscp',
            'test-aws-openssl-regular-4.4',
        ],
        {'CC': 'clang'},
    ),
    Variant(
        'windows-2017-32',
        'Windows (i686) (VS 2017)',
        'windows-vsCurrent-large',
        ['debug-compile-nosasl-nossl', '.7.0 .nossl .nosasl'],
        {'CMAKE_GENERATOR': 'Visual Studio 15 2017', 'CMAKE_GENERATOR_PLATFORM': 'Win32'},
    ),
    Variant(
        'windows-2017',
        'Windows (VS 2017)',
        'windows-vsCurrent-large',
        [
            'release-compile',
            'debug-compile-nosasl-nossl',
            'debug-compile-nosasl-openssl',
            'debug-compile-sspi-winssl',
            'debug-compile-nosrv',
            '.7.0 .nossl',
            '.compression !.snappy !.zstd !.latest',
            'debug-compile-aws',
            'test-aws-openssl-regular-4.4',
            '.authentication-tests .openssl !.sasl',
            '.authentication-tests .winssl',
        ],
        {'CMAKE_GENERATOR': 'Visual Studio 15 2017', 'CMAKE_GENERATOR_PLATFORM': 'x64'},
    ),
    Variant(
        'windows-2022',
        'Windows (VS 2022)',
        'windows-2022-latest-large',
        [
            'debug-compile-aws',
            'debug-compile-nosasl-nossl',
            'debug-compile-nosasl-openssl',
            'debug-compile-sspi-winssl',
            '.authentication-tests .openssl !.sasl',
            '.authentication-tests .winssl',
            '.latest .nossl',
            'test-aws-openssl-regular-latest',
            'test-dns-auth-winssl',
            'test-dns-winssl',
        ],
        {'CMAKE_GENERATOR': 'Visual Studio 17 2022', 'CMAKE_GENERATOR_PLATFORM': 'x64'},
    ),
    Variant(
        'mingw-windows2019',
        'MinGW-W64 (Windows Server 2019)',
        'windows-vsCurrent-large',
        ['debug-compile-nosasl-nossl', '.7.0 .nossl .nosasl .server'],
        {'CC': 'gcc'},
    ),
    Variant(
        'rhel8-power',
        'Power (ppc64le) (RHEL 8)',
        'rhel8-power-large',
        [
            'release-compile',
            'debug-compile-nosasl-nossl',
            'debug-compile-sasl-openssl',
            '.latest .nossl',
            'test-dns-openssl',
        ],
        {'CC': 'gcc'},
        patchable=False,
        batchtime=days(1),
    ),
    Variant(
        'arm-ubuntu2204',
        '*ARM (aarch64) (Ubuntu 22.04)',
        'ubuntu2204-arm64-large',
        [
            '.compression !.snappy !.zstd',
            'release-compile',
            'debug-compile-nosasl-nossl',
            'debug-compile-nosasl-openssl',
            'debug-compile-sasl-openssl',
            '.authentication-tests .openssl',
            '.latest .nossl',
            'test-dns-openssl',
        ],
        {'CC': 'gcc'},
        batchtime=days(1),
    ),
    Variant(
        'zseries-rhel8',
        '*zSeries',
        'rhel8-zseries-large',
        [
            'release-compile',
            #      '.compression', --> TODO: waiting on ticket CDRIVER-3258
            'debug-compile-nosasl-nossl',
            'debug-compile-nosasl-openssl',
            'debug-compile-sasl-openssl',
            '.authentication-tests .openssl',
            '.latest .nossl',
        ],
        {'CC': 'gcc'},
        patchable=False,
        batchtime=days(1),
    ),
    # AWS ECS test set-up is only supported on Ubuntu 20.04 and 24.04 distros.
    # Use RHEL 8 for other AWS tasks. AWS EC2 tests fail to assign an instance policy on Ubuntu 24.04.
    Variant(
        'aws-rhel8',
        'AWS Tests (RHEL 8)',
        'rhel87-small',
        [
            'debug-compile-aws',
            '.test-aws !.test-aws-ecs',
        ],
        {'CC': 'clang'},
    ),
    # Use Ubuntu for ECS tasks. ECS set-up is only supported on Ubuntu distros.
    # Ubuntu 24.04 supports server 8.0+. Use Ubuntu 20.04 for prior server versions (Ubuntu 22.04 does not support ECS set-up).
    Variant(
        'aws-ecs-ubuntu2004',
        'AWS ECS Tests (Ubuntu 20.04)',
        'ubuntu2004-small',
        [
            'debug-compile-aws',
            '.test-aws-ecs .4.4',
            '.test-aws-ecs .5.0',
            '.test-aws-ecs .6.0',
            '.test-aws-ecs .7.0',
        ],
        {'CC': 'clang'},
    ),
    Variant(
        'aws-ecs-ubuntu2404',
        'AWS ECS Tests (Ubuntu 24.04)',
        'ubuntu2404-small',
        [
            'debug-compile-aws',
            '.test-aws-ecs .8.0',
            '.test-aws-ecs .9.0',
            '.test-aws-ecs .latest',
        ],
        {'CC': 'clang'},
    ),
    Variant(
        'ocsp',
        'OCSP tests',
        'ubuntu2204-small',
        [
            OD([('name', 'debug-compile-nosasl-openssl')]),
            OD([('name', 'debug-compile-nosasl-darwinssl'), ('distros', ['macos-15-arm64'])]),
            OD([('name', 'debug-compile-nosasl-winssl'), ('distros', ['windows-2022-latest-large'])]),
            OD([('name', '.ocsp-openssl')]),
            OD([('name', '.ocsp-darwinssl'), ('distros', ['macos-15-arm64'])]),
            OD([('name', '.ocsp-winssl'), ('distros', ['windows-2022-latest-large'])]),
        ],
        {},
        batchtime=days(7),
        display_tasks=[
            {
                'name': 'ocsp-openssl',
                'execution_tasks': ['.ocsp-openssl'],
            },
            {
                'name': 'ocsp-darwinssl',
                'execution_tasks': ['.ocsp-darwinssl'],
            },
            {
                'name': 'ocsp-winssl',
                'execution_tasks': ['.ocsp-winssl'],
            },
        ],
    ),
    Variant(
        'packaging',
        'Linux Distro Packaging',
        'debian12-latest-small',
        [
            OD([('name', 'rpm-package-build'), ('distros', ['rhel90-arm64-small'])]),
            '.packaging',
        ],
        {},
        tags=['pr-merge-gate'],
    ),
    Variant(
        'versioned-api',
        'Versioned API Tests',
        'rhel8-latest-large',
        [
            'debug-compile-nosasl-openssl',
            'debug-compile-nosasl-nossl',
            '.versioned-api .5.0',
            '.versioned-api .6.0',
            '.versioned-api .7.0',
            '.versioned-api .8.0',
        ],
        {},
    ),
]
