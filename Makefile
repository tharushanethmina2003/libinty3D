# === Compiler and Flags ===
CC = gcc
AR = ar
CFLAGS = -Wall -Iinclude
LDFLAGS = -lm

# === Folders ===
SRC_DIR = src
BUILD_DIR = build
CUBE_DIR = $(BUILD_DIR)/cube
SOCCER_BALL_DIR = $(BUILD_DIR)/soccer_ball
SOCCER_BALL_LIGHTING_DIR = $(BUILD_DIR)/soccer_ball_lighting
SOLAR_SYSTEM_DIR = $(BUILD_DIR)/solar_system
INCLUDE_DIR = include

# === Source Files ===
SRC_FILES = \
    src/canvas.c \
    src/math3d.c \
    src/renderer.c \
    src/lighting.c \
    src/mesh.c \
    src/quaternion.c \
    src/animation.c

OBJ_FILES = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRC_FILES))
LIBRARY = $(BUILD_DIR)/libtiny3d.a

# === Demo Program ===
DEMO_SRC = demo/main.c
DEMO_BIN = $(BUILD_DIR)/demo

# === Default Target ===
all: $(BUILD_DIR) $(LIBRARY) $(DEMO_BIN)

# === Compile Object Files ===
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# === Build Static Library ===
$(LIBRARY): $(OBJ_FILES)
	$(AR) rcs $@ $^

# === Link Demo Binary ===
$(DEMO_BIN): $(DEMO_SRC) $(LIBRARY)
	$(CC) $(CFLAGS) -o $@ $< -L$(BUILD_DIR) -ltiny3d $(LDFLAGS)

# === Create Build Directory Structure ===
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)
	mkdir -p $(CUBE_DIR)
	mkdir -p $(SOCCER_BALL_DIR)
	mkdir -p $(SOCCER_BALL_LIGHTING_DIR)
	mkdir -p $(SOLAR_SYSTEM_DIR)

# === Generate GIFs ===

soccer_gif:  # Default: soccer ball
	convert -delay 5 -loop 0 $(SOCCER_BALL_DIR)/soccer_*.pgm $(SOCCER_BALL_DIR)/soccer.gif

soccer_lighting_gif:
	convert -delay 5 -loop 0 $(SOCCER_BALL_LIGHTING_DIR)/soccer_*.pgm $(SOCCER_BALL_DIR)/soccer.gif

solar_gif:
	convert -delay 5 -loop 0 $(SOLAR_SYSTEM_DIR)/solar_*.pgm $(SOLAR_SYSTEM_DIR)/solar.gif

cube_gif:
	convert -delay 5 -loop 0 $(CUBE_DIR)/cube_*.pgm $(CUBE_DIR)/cube.gif

# === Clean Build Artifacts ===
clean:
	rm -rf $(BUILD_DIR) *.pgm *.gif
