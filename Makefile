BUILD_DIR ?= build
CMAKE ?= cmake
CTEST ?= ctest
CPPCHECK ?= cppcheck

.PHONY: all deps configure build test check clean

all: build

deps:
	@if [ ! -d "ams-vita" ]; then \
		git clone https://gitlab.il2.dev/tsnow/il2/unclassified/distroa/hello-world-sk/libraries/ams-vita.git ams-vita; \
	fi
	@if [ ! -d "ams-math" ]; then \
		git clone https://gitlab.il2.dev/tsnow/il2/unclassified/distroa/hello-world-sk/libraries/ams-math.git ams-math; \
	fi

configure:
	$(CMAKE) -S . -B $(BUILD_DIR) -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

build: configure
	$(CMAKE) --build $(BUILD_DIR) --parallel

test: build
	$(CTEST) --test-dir $(BUILD_DIR) --output-on-failure


clean:
	rm -rf $(BUILD_DIR)
lint: configure
	$(CPPCHECK) --enable=warning,style,performance,portability \
		--check-level=exhaustive \
		--error-exitcode=0 \
		--language=c++ \
		--suppress=syntaxError \
		--suppress=unusedStructMember \
		-I include/ $$(find include -name "*.h" -o -name "*.hpp")

check: test lint
