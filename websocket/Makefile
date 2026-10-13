CC ?= cc
PKG_CONFIG ?= pkg-config
CFLAGS ?= -O2 -g
TARGET := ../build/websocket-server
PORT ?= 8080

.PHONY: all run clean check-deps

all: $(TARGET)

check-deps:
	@$(PKG_CONFIG) --exists libwebsockets || { \
		echo "Install libwebsockets-dev and pkg-config (see README.md)."; exit 1; }

$(TARGET): server.c Makefile | check-deps
	mkdir -p ../build
	$(CC) $(CPPFLAGS) $(CFLAGS) -std=c11 -Wall -Wextra -Wpedantic \
		$(shell $(PKG_CONFIG) --cflags libwebsockets) server.c -o $@ \
		$(LDFLAGS) $(shell $(PKG_CONFIG) --libs libwebsockets) $(LDLIBS)

run: all
	$(TARGET) $(PORT) .

clean:
	rm -f $(TARGET)
