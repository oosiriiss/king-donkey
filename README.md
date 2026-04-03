# King Donkey

"Donkey kong" inspired game developed with [SDL2](https://www.libsdl.org/).

It was developed as a second project after [My Backgammon](https://github.com/oosiriiss/backgammon) implementation. The code was definitely better than th eprevious project, although still far from my current standards.

## Showcase
<div align="center">
  <video src="https://github.com/user-attachments/assets/3617b81a-57fa-4884-9660-b93afef70dbe" autoplay loop muted playsinline></video>
</div>



## What I've learned
Building this game taught me several key concepts:
* **Game architecture:** How to manage delta time, handle user input, update physics frame-by-frame and basic scene state machines.
* **Collision Detection:** Both simple AABB collisions as well as more advanced raycasting collisions.
* **Physics simulations:** Basic physics simulations for bouncing barrels.
* **Memory Management:** Safely allocating and freeing assets using standard C practices.
* **Using SDL2:** Rendering sprites, handling animations, and managing a game window.

## Requirements

- CMake 3.10 or newer
- C11 compiler
- Ninja build system (Optional but recommended)
- SDL2 (Pulled with CMake's FetchContent)

## Building

```bash
# From repository's root directory
cmake -B build -G Ninja #Other build systems were not tested.
cmake --build build

# run ./build/king_donkey executable
```

## Controls

* **Left / Right Arrow** - Move left or right
* **Up / Down Arrow** - Climb ladders 
* **Spacebar** - Jump
* **1, 2, 3** - Quick load level 1, 2, or 3
* **Q** - Return to the main menu
* **Esc** - Quit the game


## License

This project is licensed under the MIT License. See the [License](./LICENSE) for details.

## More screenshots

**Different levels**

![Level 1](./img/level_1.jpg)
![Level 2](./img/level2.jpg)
![Level 3](./img/level3.jpg)

**Animations**

![Death animation](./img/died2.jpg)

**Level picker**

![Level picker](./img/choose_level.jpg)

**Leaderboard**

![Leaderboard](./img/leaderboard.jpg)

**Menu**

![Menu](./img/menu.jpg)







