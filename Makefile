CXX = g++

CXXFLAGS = -std=c++11 -Wall

TARGET = lab9.exe

SRCS = lab9.cpp

OBJS = $(SRCS:.cpp=.o)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean: 
	del $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)