CXX = g++
CXXFLAGS = -Wall -std=c++14
LIBS = -lcurl

TARGET = SampleQuiz3
SOURCES = EODMarketData.cpp SampleQuiz3.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) $(LIBS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECTS)
