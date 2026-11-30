CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

GUI_BUILD_DIR = build-mingw

test:
	$(CXX) $(CXXFLAGS) tests.cpp -o test.exe
	test.exe

run:
	cmake -S . -B $(GUI_BUILD_DIR)
	cmake --build $(GUI_BUILD_DIR)
	$(GUI_BUILD_DIR)/BinarySearchTreeGUI.exe

clean:
	del test.exe
	rmdir /s /q $(GUI_BUILD_DIR)

.PHONY: test gui clean