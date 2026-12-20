all:
	cmake -B build && cmake --build build 

run:
	./build/softwarerenderer

bench:
	./build/softwarerenderer --benchmark
