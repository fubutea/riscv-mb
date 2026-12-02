import pathlib

import vitis

FILE_DIR: pathlib.Path = pathlib.Path(__file__).parent

if __name__ == "__main__":
    ws_path: pathlib.Path = pathlib.Path(FILE_DIR, "vitis_ws")
    xsa_path: pathlib.Path = pathlib.Path(FILE_DIR, "riscv_mb_fw.xsa")

    client = vitis.create_client()
    client.set_workspace(str(ws_path))

    platform = client.create_platform_component(
        name="platform",
        hw_design=str(xsa_path),
        os="standalone",
        cpu="microblaze_riscv_0",
        domain_name="standalone_microblaze_riscv_0",
        compiler="gcc",
    )

    platform = client.get_component(name="platform")
    status = platform.build()

    vitis.dispose()
