CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude

all: task1 task2 task3 task4 task5 task6 task7

task1: tasks/task1_asteroids.cpp src/Stack.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

task2: tasks/task2_set.cpp src/HashSet.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

task3: tasks/task3_subsets.cpp src/HashSet.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

task4: tasks/task4_subarray.cpp src/Array.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

task5: tasks/task5_depth.cpp src/BST.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

task6: tasks/task6_hashtable.cpp src/HashTable.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

task7: tasks/task7_lfu.cpp src/LFUCache.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -f task1 task2 task3 task4 task5 task6 task7