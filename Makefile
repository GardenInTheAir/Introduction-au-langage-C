bats = bats/bats-core/bin/bats

# Build
# -----

factorial: factorial.c
	gcc -o factorial factorial.c -Wall -Wextra

mystery: mystery.c
	gcc -o mystery mystery.c -Wall -Wextra

hw: hw.c
	gcc -o hw hw.c -Wall -Wextra

motzkin: motzkin.c
	gcc -o motzkin motzkin.c -Wall -Wextra

# Test
# ----

test: test-factorial test-mystery test-hw

test-factorial: factorial factorial.bats
	$(bats) factorial.bats

test-mystery: mystery mystery.bats
	$(bats) mystery.bats

test-hw: hw hw.bats
	$(bats) hw.bats
