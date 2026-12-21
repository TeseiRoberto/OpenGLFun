# OpenGL Fun
This repository contains some dummy OpenGL projects that I built while learning graphics programming concepts.

## Repo structure
The repository is subdivided into different modules, one for each project.
Aside from the projects themselves, a core little framework ("oglfun") has been developed; such framework is used in all projects.

## Dependencies
This repository depends on:

- GLFW: Used for window and input management.
    This library must be installed on your system to make everything work.

- STB Image: Used for loading image resources.
    Single header library, self contained in this repo.

- GLM: Used for mathematical operations on vector, matrices and angles.
    This library is referenced as a submodule and compiled along the projects, run '''git submodule update --init''' to retrieve it

