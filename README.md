# Clingy

A small experimental 2D grappling-hook platformer built in **C** with **SDL2**.  
You control a rolling ball that can jump, shoot a grappling hook, and swing around platforms.

---

## Features
- Rolling ball physics with gravity and slopes  
- Grappling hook mechanics (attach, swing, lock rope length)  
- Simple menu screen with controls box  
- Basic textured platforms and parallax background  

---

## Requirements
Make sure you have the following installed on your system:

- **SDL2**  
- **SDL2_image**  
- **SDL2_ttf**  
- **gcc** (or another C compiler)  

On Debian/Ubuntu-based systems you can install them with:

```bash
sudo apt install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev build-essential
```

## Build
```bash
gcc main.c player.c input.c level.c hook.c ui.c render.c -o game \
    -lSDL2 -lSDL2_image -lSDL2_ttf -lm
```

## Run
``` bash
./game
```

![Start screen](./README/image.png)
![Simple player showcase](./README/image%20copy.png)
![Level showcase](./README/image%20copy%202.png)
