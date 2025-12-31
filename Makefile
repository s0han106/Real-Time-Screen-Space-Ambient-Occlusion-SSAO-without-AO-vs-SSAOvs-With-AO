# Makefile for SSAO Comparison Viewer (macOS)

CXX = clang++
CXXFLAGS = -std=c++11 -Wall $(shell pkg-config --cflags glfw3 glew) -Iimgui-master -Iimgui-master/backends
LDFLAGS = $(shell pkg-config --libs glfw3 glew) -framework OpenGL

TARGET = ssao_viewer
SOURCES = main.cpp \
          imgui-master/imgui.cpp \
          imgui-master/imgui_draw.cpp \
          imgui-master/imgui_widgets.cpp \
          imgui-master/imgui_tables.cpp \
          imgui-master/backends/imgui_impl_glfw.cpp \
          imgui-master/backends/imgui_impl_opengl3.cpp
HEADERS = Header.h camera.h

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
