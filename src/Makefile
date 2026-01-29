GCOV_FLAGS = -fprofile-arcs -ftest-coverage

PREFIX ?= ./tmp
BINDIR = $(PREFIX)/bin

SRC_FILES = \
	game.c \
	brick_game/tetris/console.c \
	brick_game/tetris/highscore.c \
	gui/cli/interface.c

OBJ_FILES = $(SRC_FILES:.c=.o)

TEST_SRC = \
	brick_game/tetris/tests/tests.c \
	brick_game/tetris/console.c \
	brick_game/tetris/highscore.c \
	gui/cli/interface.c

TEST_OBJ = $(TEST_SRC:.c=.o)

all: tetris

tetris: $(OBJ_FILES)
	gcc -Wall -Wextra -Werror -std=c11 $^ -o $@ -lncurses
	rm -f $(OBJ_FILES)
%.o: %.c
	gcc -Wall -Wextra -Werror -std=c11 -c $< -o $@

install: tetris
	mkdir -p $(BINDIR)
	cp tetris $(BINDIR)/tetris

uninstall:
	rm -f $(BINDIR)/tetris

clean:
	rm -f $(OBJ_FILES) $(TEST_OBJ)
	rm -f tetris tests highscore.dat tetris.tar.gz
	rm -f *.gcda *.gcno *.gcov
	rm -rf gcov_report
	rm -rf gcov_html
	rm -rf doc


test: tests
	./tests

tests: $(TEST_OBJ)
	gcc -Wall -Wextra -Werror -std=c11 $^ -o $@ -lncurses -lcheck -lm -lpthread -lsubunit -lrt

gcov_report: clean
	gcc -Wall -Wextra -Werror -std=c11 $(GCOV_FLAGS) $(TEST_SRC) -o tests \
    	    -lncurses -lcheck -lm -lpthread -lsubunit -lrt
	./tests
	mkdir -p gcov_html
	lcov --capture --directory . --output-file gcov_html/coverage.info
	genhtml gcov_html/coverage.info --output-directory gcov_html

dvi:
		mkdir -p doc
		@echo "TETRIS GAME DOCUMENTATION" > doc/README.txt
		@echo "" >> doc/README.txt
		@echo "CONTROLS:" >> doc/README.txt
		@echo "Right/Left arrow: Move left/right" >> doc/README.txt
		@echo "Down arrow: Drop" >> doc/README.txt
		@echo "P: Pause" >> doc/README.txt
		@echo "Q: Rotate" >> doc/README.txt
		@echo "Enter: Start" >> doc/README.txt
		@echo "ESC: Exit" >> doc/README.txt
		@echo "SCORING:" >> doc/README.txt
		@echo "1 line: 100 points" >> doc/README.txt
		@echo "2 lines: 300 points" >> doc/README.txt
		@echo "3 lines: 700 points" >> doc/README.txt
		@echo "4 lines: 1500 points" >> doc/README.txt
		@echo "" >> doc/README.txt
		@echo "INSTALLATION:" >> doc/README.txt
		@echo "make install" >> doc/README.txt
		@echo "BUILD OPTIONS:" >> doc/README.txt
		@echo "make dist - Create an archive with all files" >> doc/README.txt
		@echo "make test - Run tests" >> doc/README.txt
		@echo "make clean - Clean all files" >> doc/README.txt

dist:
	tar -czf tetris.tar.gz \
		game.c \
		brick_game \
		gui \
		Makefile
