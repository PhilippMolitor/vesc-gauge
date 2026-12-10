# PlatformIO extra script for the debug environment: build LVGL with -O2 while the firmware's own code
# stays at -O0 for the debugger. An -O0 LVGL draws much slower, which makes the FPS and CPU
# overlay of a debug build useless for judging the UI (docs/rendering.md, Build flags).
# It must run as a pre: script; middlewares registered later never see the sources.
Import("env")


def optimize_lvgl(env, node):
    # Sources are seen in the build's variant directory: .pio/build/<env>/lib<hash>/lvgl/...
    parts = node.get_path().replace("\\", "/").split("/")
    if "lvgl" not in parts:
        return node
    # gcc takes the last -O flag, so -O2 after anything the environment set wins.
    return env.Object(node, CCFLAGS=env["CCFLAGS"] + ["-O2"])


env.AddBuildMiddleware(optimize_lvgl)
