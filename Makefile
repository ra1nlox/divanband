CC ?= gcc
CFLAGS ?= -Wall -Wextra -Wpedantic -std=gnu23
INSTALL_PREFIX ?= $(HOME)/opt/divan
BUILD_FOLDER ?= build

default: build

.PHONY: build clean install

build: divan.h
	mkdir -p $(BUILD_FOLDER)/
	$(CC) $(CFLAGS) -DDIVAN_IMPLEMENTATION -x c -c -o $(BUILD_FOLDER)/divan.o divan.h
	$(CC) $(CFLAGS) -DDIVAN_IMPLEMENTATION -x c -fpic -shared -o $(BUILD_FOLDER)/libdivan.so divan.h
	cd $(BUILD_FOLDER); ar rcs libdivan.a divan.o

install: build
	mkdir -p $(INSTALL_PREFIX)
	mkdir -p $(INSTALL_PREFIX)/include
	mkdir -p $(INSTALL_PREFIX)/lib
	cp $(BUILD_FOLDER)/libdivan.a $(INSTALL_PREFIX)/lib/
	cp $(BUILD_FOLDER)/libdivan.so $(INSTALL_PREFIX)/lib/
	cp divan.h $(INSTALL_PREFIX)/include
	cp -r include $(INSTALL_PREFIX)/include

clean:
	rm -r $(BUILD_FOLDER)
