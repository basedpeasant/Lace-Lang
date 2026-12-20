# Build the self-hosted Lace compiler from the committed C seed.

CC ?= cc
CFLAGS ?= -std=c99 -fno-builtin -g
LACE ?= ./lace
BOOTSTRAP ?= bootstrap/lace.c
PYTHON ?= python3

.PHONY: all bootstrap bootstrap-update test clean

all: lace

lace: $(BOOTSTRAP)
	$(CC) $(CFLAGS) -o $@ $(BOOTSTRAP)

bootstrap:
	./scripts/bootstrap.sh

bootstrap-update:
	./scripts/bootstrap.sh --update

test: lace
	$(PYTHON) tests/run.py --compiler $(LACE)

clean:
	rm -f $(LACE) out out.c
