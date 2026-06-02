REM https://github.com/Goldan32/c-build-systems/blob/master/windows/Makefile


SHELL = cmd

CC := gcc

OBJ_DIR := .
EXE_DIR := .

SRC := copypaster.c
OBJ := $(SRC:%.c=$(OBJ_DIR)\\%.o)
EXE := $(EXE_DIR)\copypaste.exe

ERRORS = -Wall -Wextra

INCLUDE_DIR := -I
LINK_DIR := -L
LDFLAGS := 

optimization :=

build: $(OBJ)
	$(CC) -o $(EXE) $(ERRORS) $(optimization) $(INCLUDE_DIR) $(LINK_DIR) $^	$(LDFLAGS)

$(OBJ_DIR)\\%.o:%.cpp
	$(CC) -c -o $@ $(optimization) $(ERRORS) $(INCLUDE_DIR) $(LINK_DIR) $^	$(LDFLAGS)


all:
	$(CC) -o $(EXE) $(optimization) $(INCLUDE_DIR) $(SRC)

clean:
	del $(EXE)
	del $(OBJ)

run:
	$(EXE)