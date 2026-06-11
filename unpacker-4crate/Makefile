# Compiler
CXX = g++

# ROOT flags
ROOTFLAGS = `root-config --cflags --libs`

# Executable name
TARGET = pixie16nscl_root

# Source files
SRCS = mainnscl.cpp pxitree.cpp evtnscl.cpp evt2root.cpp

# Object files
OBJS = $(SRCS:.cpp=.o)

# Default target
all: $(TARGET)

# Link
$(TARGET): $(OBJS)
	$(CXX) -o $(TARGET) $(OBJS) -lm $(ROOTFLAGS)

# Compile
%.o: %.cpp
	$(CXX) -c $< $(ROOTFLAGS)

# Clean
clean:
	rm -f $(OBJS) $(TARGET)
