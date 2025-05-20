# Nume compilator
CC = gcc

# Opțiuni de compilare (de exemplu, -Wall pentru a afișa toate avertismentele)
CFLAGS = -Wall -Wextra -std=c99

# Fișiere sursă și obiect
SRCS = main.c utils.c
OBJS = $(SRCS:.c=.o)

# Numele executabilului
EXEC = tema2

# Ținta principală
all: $(EXEC)

# Cum se construiește executabilul
$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Reguli implicite pentru a compila fișierele .c în .o
%.o: %.c utils.h
	$(CC) $(CFLAGS) -c $< -o $@

# Curățare fișiere obiect și executabil
clean:
	rm -f $(OBJS) $(EXEC)

.PHONY: all clean
