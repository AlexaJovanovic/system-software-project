
CC = g++

assembler: a_src/*.c a_src/*.cpp a_src/*.h
	$(CC) $^ -o $@ 

emulator: e_src/*.cpp
	$(CC) $^ -o $@ 

linker: l_src/*.c l_src/*.cpp l_src/*.h
	$(CC) $^ -o $@ 