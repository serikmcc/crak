g++ -std=c++20 \
    -Isrc \
    src/main.cpp \
    src/ui/*.cpp \
    src/layout/*.cpp \
    src/commands/*.cpp \
    -lncurses \
    -o crak
