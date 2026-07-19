To compile this OpenGL/GLUT program on macOS, use:

g++ -o lines lines.cpp -framework GLUT -framework OpenGL

Or with clang:

clang++ -o lines lines.cpp -framework GLUT -framework OpenGL

Then run it:
./lines



run the assignment
clang++ cube.cpp -o cube -framework OpenGL -framework GLUT -I/opt/homebrew/include

clang++ main.cpp Mesh.cpp objects.cpp -o scene -framework OpenGL -framework GLUT -I/opt/homebrew/include