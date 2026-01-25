CC = gcc
CFLAGS = `pkg-config --cflags gtk4 libadwaita-1`
LIBS = `pkg-config --libs gtk4 libadwaita-1`

TARGET = ubuntu-desnap

all: $(TARGET)

$(TARGET): main.c
	$(CC) ubuntu-desnap-gui.c -o $(TARGET) $(CFLAGS) $(LIBS)

clean:
	rm -f $(TARGET)

install:
	install -D $(TARGET) /usr/local/bin/$(TARGET)

.PHONY: all clean install
