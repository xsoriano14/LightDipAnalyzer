CC = arm-linux-gnueabihf-gcc
CFLAGS = -Wall -g -std=c99 -D_POSIX_C_SOURCE=200809L -Werror -pthread

# List of source files
SRC = analysis.c sample.c photo.c LED_Matrix.c joysticktest.c

# List of header files
HDR = analysis.h sample.h LED_Matrix.h joysticktest.h

# Output executable
TARGET = photo

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) -lm; cp $(TARGET) $(HOME)/cmpt433/public/myApps/

clean:
	rm -f $(TARGET)

