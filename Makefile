bats = bats/bats-core/bin/bats

.PHONY: all test test-mystery

all: factorial mystery hw motzkin

test: test-factorial test-mystery

factorial: factorial.c
	gcc -o $@ $<

mystery: mystery.c
	gcc -o $@ $<

hw: hw.c
	gcc -o $@ $<

motzkin: motzkin.c
	gcc -o $@ $<

test-factorial: factorial factorial.bats
	$(bats) factorial.bats

test-mystery: mystery mystery.bats
	$(bats) mystery.bats
