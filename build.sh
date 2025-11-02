#!/usr/bin/env bash

set -e

sudo pacman -S --noconfirm cmake make gcc mesa libglvnd glfw glew glm

cmake -B build
make -C build
