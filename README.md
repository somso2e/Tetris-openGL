# Tetris-openGL

![Gameplay](assets/tetris-gameplay1.png)

Tetris written in C++ using OpenGL

# How to build 
## Linux (Debian/Ubuntu)
1. Install build tools and dependencies:
```sh
sudo apt update
sudo apt install build-essential cmake git
sudo apt install libglfw3-dev libglm-dev libfreetype6-dev zlib1g-dev
```

To also build the Python modules (`-DENGINE_BUILD_PYTHON=ON -DTETRIS_BUILD_PYTHON=ON`), you will need:
```sh
sudo apt install python3-dev pybind11-dev
```

2. Clone and build using CMake:

```sh
git clone --recurse-submodules https://github.com/somso2e/Tetris-openGL.git
cd Tetris-openGL
mkdir build && cd build
cmake ..     
make
```

## Windows

soon ™️

## MacOS

lol good one