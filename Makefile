CXX ?= g++
CXXFLAGS ?= -O2 -Wall -Wextra -pedantic
SOURCES = main.cpp Person.cpp GradeFile.cpp Generation.cpp Benchmark.cpp
HEADERS = Person.h GradeFile.h Generation.h Benchmark.h

grade_app: $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -std=c++11 $(SOURCES) -o $@

.PHONY: clean
clean:
	$(RM) grade_app grade_app.exe
