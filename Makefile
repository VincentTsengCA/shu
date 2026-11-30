# Makefile #
# Shu Programming Lanaguage By Vincent Tseng #

CXX = g++
CXXFLAGS = -Isrc

SHU = shu
TARGET = bin/$(SHU)
SRC = src/shu.cpp

PREFIX ?= /usr/local
LOCALPREFIX = $(HOME)/.local

BINDIR = $(DESTDIR)$(PREFIX)/bin
LIBDIR = $(DESTDIR)$(PREFIX)/lib/$(SHU)

.PHONY: all install install-local uninstall uninstall-local

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

install: all
	install -Dm755 $(TARGET) $(BINDIR)/$(SHU)
	cd lib && find . -type f -exec install -Dm644 {} $(LIBDIR)/{} \;

install-local:
	$(MAKE) install PREFIX=$(LOCALPREFIX)

uninstall:
	rm -f $(BINDIR)/$(SHU)
	rm -rf $(LIBDIR)

uninstall-local:
	$(MAKE) uninstall PREFIX=$(LOCALPREFIX)
