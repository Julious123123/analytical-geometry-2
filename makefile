all: program.exe

program.exe: main.o math3d.o mesh.o framebuffer.o renderer.o
	g++ main.o math3d.o mesh.o framebuffer.o renderer.o -o program.exe

main.o: main.cpp math3d.h mesh.h renderer.h
	g++ -c main.cpp

math3d.o: math3d.cpp math3d.h
	g++ -c math3d.cpp

mesh.o: mesh.cpp mesh.h math3d.h
	g++ -c mesh.cpp

framebuffer.o: framebuffer.cpp framebuffer.h
	g++ -c framebuffer.cpp

renderer.o: renderer.cpp renderer.h mesh.h framebuffer.h math3d.h
	g++ -c renderer.cpp

clean:
	rm -f *.o program.exe frame_*.ppm