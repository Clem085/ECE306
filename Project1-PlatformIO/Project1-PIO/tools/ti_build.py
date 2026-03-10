from pathlib import Path
import subprocess

from SCons.Script import Import, Alias

Import("env")

PROJECT_DIR = Path(env["PROJECT_DIR"])
BUILD_DIR = Path(env.subst("$BUILD_DIR"))
COMPILED_DIR = PROJECT_DIR / "Compiled"

TI_CGT_ROOT = Path(r"C:\ti\ccs1281\ccs\tools\compiler\ti-cgt-msp430_21.6.1.LTS")
CL430 = TI_CGT_ROOT / "bin" / "cl430.exe"
CCS_MSP430_INCLUDE = Path(r"C:\ti\ccs1281\ccs\ccs_base\msp430\include")

DEVICE_DEFINE = "__MSP430FR2355__"
LINKER_CMD = PROJECT_DIR / "lnk_msp430fr2355.cmd"

MAIN_C = PROJECT_DIR / "main.c"
MAIN_OBJ = BUILD_DIR / "main.obj"
OUT_FILE = BUILD_DIR / "firmware.out"
MAP_FILE = BUILD_DIR / "firmware.map"

PRECOMPILED_OBJECTS = [
    COMPILED_DIR / "clocks.obj",
    COMPILED_DIR / "LCD.obj",
    COMPILED_DIR / "ports.obj",
    COMPILED_DIR / "switches.obj",
    COMPILED_DIR / "system.obj",
    COMPILED_DIR / "timersB0.obj",
]

def run_cmd(cmd, label="[TI BUILD]", extra_env=None):
    print(f"\n{label}")
    print(" ".join(f'"{str(x)}"' if " " in str(x) else str(x) for x in cmd))
    env = None
    if extra_env:
        env = subprocess.os.environ.copy()
        env.update(extra_env)
    subprocess.check_call([str(x) for x in cmd], shell=False, env=env)

def verify_inputs():
    if not CL430.exists():
        raise FileNotFoundError(f"Missing TI compiler: {CL430}")
    if not CCS_MSP430_INCLUDE.exists():
        raise FileNotFoundError(f"Missing TI MSP430 headers: {CCS_MSP430_INCLUDE}")
    if not MAIN_C.exists():
        raise FileNotFoundError(f"Missing main.c: {MAIN_C}")
    if not LINKER_CMD.exists():
        raise FileNotFoundError(f"Missing linker file: {LINKER_CMD}")
    for obj in PRECOMPILED_OBJECTS:
        if not obj.exists():
            raise FileNotFoundError(f"Missing object file: {obj}")

def ti_build(target=None, source=None, env=None):
    BUILD_DIR.mkdir(parents=True, exist_ok=True)
    verify_inputs()

    compile_cmd = [
        CL430,
        f"--define={DEVICE_DEFINE}",
        "--silicon_version=mspx",
        "--code_model=large",
        "--data_model=small",
        "--opt_level=0",
        "--symdebug:dwarf",
        "--include_path=" + str(TI_CGT_ROOT / "include"),
        "--include_path=" + str(CCS_MSP430_INCLUDE),
        "--include_path=" + str(PROJECT_DIR),
        "--compile_only",
        "--output_file=" + str(MAIN_OBJ),
        str(MAIN_C),
    ]
    run_cmd(compile_cmd)

    link_cmd = [
        CL430,
        "--silicon_version=mspx",
        "--run_linker",
        "--rom_model",
        "--map_file=" + str(MAP_FILE),
        "--output_file=" + str(OUT_FILE),
        str(LINKER_CMD),
        str(MAIN_OBJ),
        *[str(obj) for obj in PRECOMPILED_OBJECTS],
        str(TI_CGT_ROOT / "lib" / "rts430x_lc_sd_eabi.lib"),
    ]
    run_cmd(link_cmd)

    print(f"\nBuilt: {OUT_FILE}")

env.AddCustomTarget(
    name="ti_build",
    dependencies=None,
    actions=[ti_build],
    title="TI Build",
    description="Build firmware with TI CGT MSP430 21.6.1.LTS using precompiled .obj files",
)
