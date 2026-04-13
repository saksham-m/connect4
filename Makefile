CXX      = c++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Console target
TARGET   = connect4
SRCS     = main.cpp player.cpp board.cpp game.cpp
OBJS     = $(SRCS:.cpp=.o)

# GUI target (SFML 3)
GUI_TARGET = connect4_gui
GUI_SRCS   = gui_main.cpp player.cpp board.cpp gui_game.cpp
GUI_OBJS   = $(GUI_SRCS:.cpp=.gui.o)

SFML_INC  = -I/opt/homebrew/include
SFML_LIBS = -L/opt/homebrew/lib -lsfml-graphics -lsfml-window -lsfml-system

# ----------------------------------------------------------------

all: $(TARGET)

gui: $(GUI_TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(GUI_TARGET): $(GUI_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(SFML_LIBS)

# Separate object suffix to avoid collisions between console/gui builds
%.gui.o: %.cpp
	$(CXX) $(CXXFLAGS) $(SFML_INC) -c $< -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJS) $(GUI_OBJS) $(TARGET) $(GUI_TARGET)

.PHONY: all gui clean
