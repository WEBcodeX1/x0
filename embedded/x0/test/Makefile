# Run from the repository root: make -f embedded/x0/test/Makefile test
# To exercise a real LVGL 9 build instead of the double:
# make -f embedded/x0/test/Makefile lvgl CPPFLAGS="-I/path/to/lvgl -I/path/to/config" LDLIBS=/path/to/liblvgl.a
X0 := embedded/x0
# ESP-IDF builds C++ without exceptions and RTTI; the tests do the same.
CXXFLAGS += -std=c++17 -Wall -Wextra -Werror -fno-exceptions -fno-rtti -I$(X0)/include

SOURCES := $(wildcard $(X0)/src/*.cpp $(X0)/src/components/*.cpp)

.PHONY: test metadata ui lvgl
test: metadata ui

metadata:
	@set -e; binary=$$(mktemp); trap 'rm -f "$$binary"' EXIT; \
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) \
		$(X0)/test/metadata.cpp $(X0)/src/metadata.cpp -o "$$binary"; \
	"$$binary"

ui: LVGL_INCLUDE := -I$(X0)/test/double
ui lvgl:
	@set -e; binary=$$(mktemp); trap 'rm -f "$$binary"' EXIT; \
	$(CXX) $(LVGL_INCLUDE) $(CPPFLAGS) $(CXXFLAGS) $(X0)/test/ui.cpp $(SOURCES) $(LDLIBS) -o "$$binary"; \
	"$$binary"
