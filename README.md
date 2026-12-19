# Ray Tracing Animation

A small interactive 2D ray-casting demo built with C++ and SFML. Move the
mouse to move the light source and see how the polygons block its visibility.

![Ray tracing demo](assets/ray-tracing-demo.gif)

This is a personal C++ implementation inspired by the article
[Sight & Light](https://ncase.me/sight-and-light/).

## Build and run

You need CMake 3.28 or newer, a C++17 compiler, and an internet connection for
CMake to download SFML 3.1.0 during configuration.

From the project directory, configure and build:

```sh
cmake -B build
cmake --build build --config Release
```

Run the generated `main` executable in `build/bin` (or `build/bin/Release`
with a multi-configuration generator such as Visual Studio).

## About

The demo casts rays from several nearby light points toward the vertices of
the scene's polygons. It finds where those rays first meet an edge and draws
the resulting visibility areas.

SFML is fetched and built automatically by CMake; no separate SFML
installation is needed.
