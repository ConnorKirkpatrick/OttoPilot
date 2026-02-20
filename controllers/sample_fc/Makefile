TARGET = sample_fc

WEBOTS_HOME = C:/Program Files/Webots

CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra \
    -I"$(WEBOTS_HOME)/include/controller/c" \
    -I"$(WEBOTS_HOME)/include/controller/cpp" \
    -I"$(WEBOTS_HOME)/include" \
    -I"$(CURDIR)" \
    -I"$(CURDIR)/src/headers"  


LDFLAGS = -L"$(WEBOTS_HOME)/lib/controller" \
    -lCppController -lController

SRC =   sample_fc.cpp \
        src/Sensors.cpp \
        src/Charter.cpp \
        $(wildcard *.cpp) \
        $(wildcard src/*.cpp)

OBJ = $(SRC:.cpp=.o)

all: $(TARGET).exe

$(TARGET).exe: $(OBJ)
	$(CXX) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	del /Q *.o *.exe 2>nul || true