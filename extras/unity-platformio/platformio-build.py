"""
PlatformIO build script for Unity Test Framework
Ensures extras modules (fixture, memory, BDD) are included in builds
"""

Import("env")

# Add extras modules to include paths
env.Append(
    CPPPATH=[
        env.subst("$BUILD_DIR/UnityLocal/extras/fixture/src"),
        env.subst("$BUILD_DIR/UnityLocal/extras/memory/src"),
        env.subst("$BUILD_DIR/UnityLocal/extras/bdd/src"),
    ]
)

# Collect source files from extras
import os


def collect_sources(base_path, subdir):
    """Recursively collect .c files from extras subdirectories"""
    sources = []
    extras_path = os.path.join(base_path, "extras", subdir, "src")
    if os.path.isdir(extras_path):
        for root, dirs, files in os.walk(extras_path):
            for f in files:
                if f.endswith(".c"):
                    sources.append(os.path.join(root, f))
    return sources


# Get the library source directory
lib_path = env.subst("$BUILD_DIR/UnityLocal")

# Add fixture, memory, and BDD sources
env.Append(
    SRC_FILTER=[
        "+<extras/fixture/src/*.c>",
        "+<extras/memory/src/*.c>",
        "+<extras/bdd/src/*.c>",
    ]
)

print("Unity PlatformIO build: extras modules enabled")
