# 2D Car Racing Game (OpenGL / FreeGLUT)

A classic 2D arcade-style car racing game developed in **C++** using **OpenGL** and **FreeGLUT**. Navigate through a 3-lane highway, dodge oncoming traffic, manage your fuel, and switch seamlessly between Day and Night modes.

## Features

* **Smooth 3-Lane Gameplay:** Fluid lane-switching mechanics and adjustable driving speed.
* **Day & Night Mode:** Toggle dynamically between Day and Night—featuring a sun/moon sky transition, lit city building windows, and translucent car headlight beams at night.
* **Scrolling City Environment:** Continuous background scenery with roadside buildings (Hotel, Hospital, Shop) and trees.
* **Collision Physics & Feedback:** Includes a side-recoil shake, lane knockback, and a brief invincibility blinking effect upon hitting an enemy vehicle.
* **Live HUD:** Real-time display for **Score**, **Distance (Km)**, **Health**, **Fuel Bar**, and **Day/Night Mode**.
* **Complete Game States:** Includes Main Menu, Active Gameplay, Pause screen, and Game Over screen with instant restart.

## Controls

| Key | Action |
| :--- | :--- |
| **`Enter`** | Start Game |
| **`←` / `→` (Left / Right Arrow)** | Switch Lanes |
| **`↑` / `↓` (Up / Down Arrow)** | Increase / Decrease Speed |
| **`N`** | Toggle Day / Night Mode |
| **`P`** | Pause / Resume Game |
| **`R`** | Reset / Restart Game |
| **`ESC`** | Exit Game |

## Technologies Used

* **Language:** C++
* **Graphics Library:** OpenGL & FreeGLUT (`GL/glut.h`)
* **IDE & Compiler:** Code::Blocks with MinGW (GCC)

## How to Run

### Using Code::Blocks (Windows)
1. Ensure **Code::Blocks** (with MinGW) and **FreeGLUT** are properly installed and configured on your system.
2. Clone or download this repository.
3. Open `2.cbp` in Code::Blocks.
4. Click **Build and Run** (`F9`) to launch the game.

### Manual Compilation (MinGW / GCC)
If you prefer compiling via the command line:
```bash
g++ main.cpp -o CarRacingGame.exe -lfreeglut -lopengl32 -lglu32 -lwinmm -lgdi32
./CarRacingGame.exe
