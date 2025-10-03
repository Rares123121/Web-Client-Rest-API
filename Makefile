CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11

SRCS = client.cpp buffer.cpp requests.cpp helpers.cpp

OBJS = $(SRCS:.cpp=.o)

TARGET = client

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) *.o