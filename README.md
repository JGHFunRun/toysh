# ToySH - JGHFunRun's Toy Shell

This is a very incomplete hobby compsci project.

## Building

Start by cloning the repo:

```sh
git clone https://github.com/JGHFunRun/toysh.git
cd toysh
```

All build instructions are for in-source builds. If you want an out of source
build, replace invocations of CMake as `cmake ..` as applicable. In-source
builds should always be inside of the directory `build/`. A C23 compiler, such
as a somewhat recent version of `gcc` or `clang` is necessary.

### Linux

#### With Make

To configure the build system,
```sh
mkdir build && cd build
cmake .. #-G'Unix Makefiles'

# Choose one of the following
# Replace N in -jN with the number of cores in your CPU(s)
make -jN # to build the application
make doc -jN # to build developer documentation
make all doc -jN # to build both
```

Add the flag `-G'Unix Makefiles'` if Make is not the default

#### With Ninja

Start by running

```sh
# Configure project:
mkdir build && cd build
cmake .. -G'Ninja'

# Choose one of the following
ninja # to build the application
ninja doc # to build developer documentation
ninja all doc # to build both
```

### Windows

Windows is not yet supported. I aim to support Visual Studio 2022 .sln files and
Ninja in the future.
