from shrub.v3.evg_build_variant import BuildVariant
from shrub.v3.evg_command import EvgCommandType
from shrub.v3.evg_task import EvgTask, EvgTaskRef

from config_generator.components.funcs.set_cache_dir import SetCacheDir
from config_generator.components.mongoac import MATRIX
from config_generator.etc.distros import find_small_distro, make_distro_str
from config_generator.etc.utils import bash_exec

TAG = 'mongoac-clippy'


def tasks():
    for distro_name, compiler, arch in MATRIX:
        distro_str = make_distro_str(distro_name, compiler, arch)

        tags = [TAG, distro_name, compiler]
        if arch:
            tags.append(arch)

        yield EvgTask(
            name=f'{TAG}-{distro_str}',
            run_on=find_small_distro(distro_name).name,
            tags=tags,
            commands=[
                # Publish the host-persistent cache directory (MONGO_C_DRIVER_CACHE_DIR) so the Rust toolchain is
                # installed there instead of in the checkout, which is wiped between Evergreen tasks.
                SetCacheDir.call(),
                bash_exec(
                    command_type=EvgCommandType.TEST,
                    working_dir='mongoc',
                    include_expansions_in_env=['MONGO_C_DRIVER_CACHE_DIR'],
                    script='.evergreen/scripts/check-mongoac-clippy.sh',
                ),
            ],
        )


def variants():
    return [
        BuildVariant(
            name=TAG,
            display_name='mongoac clippy',
            tasks=[EvgTaskRef(name=f'.{TAG}')],
        ),
    ]
