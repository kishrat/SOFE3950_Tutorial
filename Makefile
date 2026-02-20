CC     = gcc
CFLAGS = -Wall -Wextra -std=c99
LIBS   =
SOURCES = jeopardy.c questions.c players.c
OBJECTS = $(subst .c,.o,$(SOURCES))
EXE     = jeopardy.exe

.PHONY: clean help

jeopardy.exe : jeopardy.o questions.o players.o
	$(CC) $(CFLAGS) $^ $(LIBS) -o $@

%.o : %.c
	$(CC) $(CFLAGS) -c $<

all : $(EXE)

clean:
	rm -f $(OBJECTS) $(EXE) *~

cleanup:
	rm -f $(OBJECTS) *~

help:
	@echo "Targets:"
	@echo "  all     - build the executable"
	@echo "  clean   - remove objects and executable"
	@echo "  cleanup - remove objects only"