CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic
RELEASE_FLAGS = -std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wpedantic

HEADERS = sorting.hpp student.hpp orthogonal_digraph.hpp \
          orthogonal_digraph_iterators.hpp

.PHONY: all run test coverage lint release clean

all: lab4_cli

lab4_cli: main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) main.cpp -o lab4_cli

lab4_tests: tests.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) tests.cpp -o lab4_tests

run: lab4_cli
	./lab4_cli

test: lab4_tests
	./lab4_tests

coverage: tests.cpp $(HEADERS)
	rm -f *.gcda *.gcno *.gcov
	$(CXX) $(CXXFLAGS) --coverage -O0 -g tests.cpp -o lab4_tests_coverage
	./lab4_tests_coverage
	gcovr --root . --filter '.*(sorting|student|orthogonal_digraph).*\.hpp$$' --fail-under-line 90.01 --print-summary .

lint:
	@if ! command -v cppcheck >/dev/null 2>&1; then \
		echo "Ошибка: cppcheck не установлен. Установите cppcheck и повторите команду."; \
		exit 1; \
	fi
	cppcheck --enable=warning,performance,portability \
		--error-exitcode=1 --suppress=missingIncludeSystem --std=c++17 \
		sorting.hpp student.hpp orthogonal_digraph.hpp \
		orthogonal_digraph_iterators.hpp main.cpp tests.cpp

release: main.cpp $(HEADERS)
	$(CXX) $(RELEASE_FLAGS) main.cpp -o lab4_cli_release

clean:
	rm -f lab4_cli lab4_tests lab4_tests_coverage lab4_cli_release \
	      *.o *.gcda *.gcno *.gcov