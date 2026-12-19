.PHONY: all check clean
all: build/commodoreonline.d64

build/commodoreonline.prg: $(wildcard src/*.[ch]) Makefile
	mkdir -p build
	cl65 -t c64 -O -Wl -D__HIMEM__=0x9e00 -m build/app.map -o $@ src/*.c

build/commodoreonline.d64: build/commodoreonline.prg disk.py
	python3 disk.py

check: all
	$(CC) -o build/test_term tests/test_term.c src/term.c
	$(CC) -o build/test_internet tests/test_internet.c src/internet.c
	$(CC) -o build/test_wifi tests/test_wifi.c
	./build/test_term
	./build/test_internet
	./build/test_wifi
	python3 tests/smoke.py

clean:
	rm -f src/*.o build/*.prg build/*.d64 build/app.map build/test_*
