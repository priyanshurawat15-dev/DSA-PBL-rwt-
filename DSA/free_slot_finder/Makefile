CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -O2

OBJ = src/main.o src/hash_table.o src/session_queue.o src/timetable.o
TARGET = free_slot_finder

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

src/%.o: src/%.c include/*.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	del /Q src\*.o $(TARGET).exe 2>nul || true
	
