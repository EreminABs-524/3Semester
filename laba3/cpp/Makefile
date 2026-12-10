CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude
COVFLAGS = -fprofile-arcs -ftest-coverage

SRC = src/Array.cpp src/SinglyList.cpp src/DoublyList.cpp src/Stack.cpp \
      src/Queue.cpp src/HashTable.cpp src/BST.cpp

TEST_SRC = tests/test_main.cpp tests/test_array.cpp \
           tests/test_singly_list.cpp tests/test_doubly_list.cpp \
           tests/test_stack_queue.cpp tests/test_hashtable.cpp \
           tests/test_bst.cpp

BENCH_SRC = tests/test_benchmark.cpp

LCOV_IGNORE = --ignore-errors mismatch,unused,empty,negative
GENHTML_IGNORE = --ignore-errors mismatch,source,category

all: build test

# Обычная сборка (без покрытия)
build:
	$(CXX) $(CXXFLAGS) $(SRC) -c
	ar rcs libstructures.a *.o

# Запуск тестов Google Test
test: build
	$(CXX) $(CXXFLAGS) $(SRC) $(TEST_SRC) -lgtest -lgtest_main -pthread -o run_tests
	./run_tests

# Запуск BENCHMARK (отдельно от Google Test)
benchmark:
	$(CXX) $(CXXFLAGS) $(SRC) $(BENCH_SRC) -o benchmark
	./benchmark

# Полная очистка
clean:
	rm -f *.o *.a run_tests run_tests_cov benchmark coverage.info
	rm -rf coverage_html
	find . -name "*.gcda" -delete
	find . -name "*.gcno" -delete
	find . -name "*.gcov" -delete

# Генерация отчёта о покрытии
coverage: clean
	$(CXX) $(CXXFLAGS) $(COVFLAGS) $(SRC) $(TEST_SRC) \
	    -lgtest -lgtest_main -pthread -o run_tests_cov
	./run_tests_cov
	lcov $(LCOV_IGNORE) --rc lcov_branch_coverage=1 \
	    --capture --directory . --output-file coverage.info
	lcov $(LCOV_IGNORE) --remove coverage.info \
	    '/usr/*' '*/tests/*' --output-file coverage.info
	genhtml $(GENHTML_IGNORE) --rc geninfo_unexecuted_blocks=1 \
	    coverage.info --output-directory coverage_html
	@echo "================================================="
	@echo "Отчёт готов: coverage_html/index.html"
	@echo "================================================="

# Линтер
lint:
	cppcheck --enable=all --suppress=missingInclude \
	    --suppress=unusedFunction src/ include/

.PHONY: all build test benchmark clean coverage lint