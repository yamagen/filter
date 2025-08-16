
# POSIX make, 再現寄り
PROG    ?= filter
OBJS    = filter.o cli.o
CC      ?= cc
CSTD    ?= -std=c17
CBASE   ?= -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Werror
OPT     ?= -O2 -Os -pipe
REPRO   ?= -ffile-prefix-map=$(PWD)=. -fdebug-prefix-map=$(PWD)=. -Wl,--build-id=none
CFLAGS  ?= $(CSTD) $(CBASE) $(OPT) $(REPRO)
LDFLAGS ?=

all: $(PROG)

$(PROG): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(PROG) $(OBJS)

repro: clean
	@SOURCE_DATE_EPOCH?=1700000000; \
	SOURCE_DATE_EPOCH=$$SOURCE_DATE_EPOCH $(MAKE) -e all; \
	strip -s $(PROG) 2>/dev/null || true; \
	( command -v sha256sum >/dev/null && sha256sum $(PROG) ) || \
	( command -v shasum >/dev/null && shasum -a 256 $(PROG) ) || true

.PHONY: all clean repro
