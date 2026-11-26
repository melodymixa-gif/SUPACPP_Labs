
# SUPA C++ Assignment 1

CXX = g++
CXXFLAGS = -Wall -Wextra

AnalyseData: AnalyseData.cxx CustomFunctions.cxx AnalyseData.h CustomFunctions.h
	$(CXX) $(CXXFLAGS) AnalyseData.cxx CustomFunctions.cxx -o AnalyseData

.PHONY: clean

clean:
	rm -f AnalyseData
