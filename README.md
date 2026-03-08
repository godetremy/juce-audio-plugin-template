<h1 align="center">Juce Audio Plugin Template</h1>

<p align="center">A modern CMake template for building audio plugins with the JUCE framework.</p>


This template provides a clean starting point for developing cross-platform audio plugins using JUCE and CMake. It is designed to be simple, modular, and easy to extend.

## 🔌 Requirements
- CMake 3.22+ 
- C++17 compatible compiler
- JUCE installed on your system or added as a submodule

## 🌳 Project Structure

```
.
├── assets
│   └── whitenoise.wav
├── includes
│   ├── PluginEditor.hpp
│   └── PluginProcessor.hpp
└── srcs
│   ├── PluginEditor.cpp
│   └── PluginProcessor.cpp
├── CMakeLists.txt
└── README.md
```
- **include :** Header files
- **src :** Source code files
- **assets :** Images, fonts, and binary resources

## 🔨 Building the Plugin

### 1. Clone the repository
```bash
git clone https://github.com/godetremy/juce-audio-plugin-template.git
cd juce-audio-plugin-template
```

### 2. Configure the project
```bash
cmake -B build -S .
```

### 3. Build
```bash
cmake --build build
```

The compiled plugin will be generated in the build directory.