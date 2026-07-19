# Practical 5 Implementation

This folder contains separate C/OpenGL programs for each exercise in the practical sheet.

## Environment

Target platform: macOS

Compiler and libraries used:
- clang
- OpenGL framework
- GLUT framework

## Exercise 01: Draw an Object with a Light Source

Code file:
- exercise01_object_light.c

What it does:
- Draws a square at the center.
- Draws a yellow light point above the square.
- Uses a white background.

How to run:
```bash
cd "/Users/bimsarajayawardhana/Desktop/computer graphics/practical 5"
clang exercise01_object_light.c -o exercise01_object_light -framework OpenGL -framework GLUT
./exercise01_object_light
```

## Exercise 02: Create a Shadow for the Object

Code file:
- exercise02_shadow_basic.c

What it does:
- Draws a floor line.
- Places the light directly above the object.
- Draws a dark gray shadow beneath the object.

How to run:
```bash
cd "/Users/bimsarajayawardhana/Desktop/computer graphics/practical 5"
clang exercise02_shadow_basic.c -o exercise02_shadow_basic -framework OpenGL -framework GLUT
./exercise02_shadow_basic
```

## Exercise 03: Move the Light Source

Code file:
- exercise03_light_left_shadow_right.c

What it does:
- Positions the light source on the left side.
- Draws the shadow on the opposite side (right).
- Demonstrates directional shadow shift.

How to run:
```bash
cd "/Users/bimsarajayawardhana/Desktop/computer graphics/practical 5"
clang exercise03_light_left_shadow_right.c -o exercise03_light_left_shadow_right -framework OpenGL -framework GLUT
./exercise03_light_left_shadow_right
```

## Exercise 04: Interactive Shadow

Code file:
- exercise04_interactive_shadow.c

What it does:
- Accepts keyboard arrow key input.
- Moves the light source with arrow keys.
- Recomputes and redraws the shadow dynamically.
- Uses double buffering for smooth updates.

Controls:
- Left arrow: move light left
- Right arrow: move light right
- Up arrow: move light up
- Down arrow: move light down

How to run:
```bash
cd "/Users/bimsarajayawardhana/Desktop/computer graphics/practical 5"
clang exercise04_interactive_shadow.c -o exercise04_interactive_shadow -framework OpenGL -framework GLUT
./exercise04_interactive_shadow
```

## Exercise 05: Shadow of Multiple Objects

Code file:
- exercise05_multiple_objects_shadows.c

What it does:
- Draws three objects with different colors.
- Uses one light source.
- Draws shadows for all objects on the floor.
- Supports arrow-key movement of the light source.
- Updates all object shadows dynamically.

Controls:
- Left arrow: move light left
- Right arrow: move light right
- Up arrow: move light up
- Down arrow: move light down

How to run:
```bash
cd "/Users/bimsarajayawardhana/Desktop/computer graphics/practical 5"
clang exercise05_multiple_objects_shadows.c -o exercise05_multiple_objects_shadows -framework OpenGL -framework GLUT
./exercise05_multiple_objects_shadows
```

## Exercise 06: Simple Ray-Tracing Shadow Simulation

Code file:
- exercise06_raytrace_shadow_simulation.c

What it does:
- Draws one object, one floor, and one light source.
- For each sampled floor segment, traces a line from light to floor point.
- Marks the segment as shadow if the line is blocked by the object.
- Otherwise marks it as illuminated.
- Supports arrow-key movement of the light source.
- Updates illuminated and shadowed floor regions dynamically.

Controls:
- Left arrow: move light left
- Right arrow: move light right
- Up arrow: move light up
- Down arrow: move light down

How to run:
```bash
cd "/Users/bimsarajayawardhana/Desktop/computer graphics/practical 5"
clang exercise06_raytrace_shadow_simulation.c -o exercise06_raytrace_shadow_simulation -framework OpenGL -framework GLUT
./exercise06_raytrace_shadow_simulation
```

## Notes

- On modern macOS, OpenGL/GLUT may show deprecation warnings during compile. These are expected and do not stop execution.
- Close a GLUT window to stop each program.
