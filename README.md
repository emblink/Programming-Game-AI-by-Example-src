# Programming Game AI by Example

This repository contains the source code from *Programming Game AI by Example* by **Mat Buckland**:  
<http://www.ai-junkie.com/books/toc_pgaibe.html>

The book is excellent, but running the original code can be challenging, especially for beginners.  
This repo is intended for anyone learning game AI from the book who wants to run and modify the examples without unnecessary struggle.

Originally, the code was forked from:  
<https://github.com/wangchen/Programming-Game-AI-by-Example-src.git>

I added a **CMake** configuration that generates a **Visual Studio 2022** project.  
I also modified several examples and fixed a number of critical bugs and runtime errors.

Later, I found this repository:  
<https://gitlab.com/stoicheia1/programming-game-ai-by-example.git>  
It includes several useful executable demos that were missing from the original source code,  
particularly a complete set of **steering behaviour** demos that visually demonstrate how they work.  
I also applied some fixes from that repo.

---

## Getting Started

### Requirements
- **Visual Studio 2022** with a C++ compiler  
  (tested with MSVC **19.44.35219**)
- **CMake**

### Generating the Visual Studio Project

Run the script in a bash terminal:

```bash
./generate_VS_project.sh
```

This will create a `visual_studio` directory and generate the Visual Studio project files inside it.

Then open: `visual_studio/PROGRAMMING_GAME_AI.sln`


From there you can build, run, and debug any of the examples.

---

## Notes About Chapter 6

Chapter 6 originally relied on **luabind**, which is:

- very old
- dependent on a specific version of Boost
- and no longer maintained

To avoid the associated compatibility issues, I switched the Lua integration to the modern **sol2** library.  
Sol2 has been added to the following projects:

- `CreatingClassesUsingLuabind`
- `ExposingCPPClassesUsingLuabind`
- `ExposingCPPFunctionsUsingLuabind`

Much of the sol2 conversion code was generated with Gemini, but I carefully cleaned it up and verified that all examples run correctly.

## Have Fun!

Have fun exploring, modifying, and experimenting with the examples —  
and happy game AI coding! 🎮🤖

