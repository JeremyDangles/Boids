#!/bin/bash
clang++ main.cpp -std=c++17 $(pkg-config --cflags --libs raylib) \
  -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo \
  -o boids && ./boids
