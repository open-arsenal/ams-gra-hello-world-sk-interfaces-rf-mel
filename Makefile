BUILD_DIR ?= build
CMAKE ?= cmake
CTEST ?= ctest
CPPCHECK ?= cppcheck
CI_SERVER_FQDN ?= gitlab.com
HELLO_WORLD_SK_NAMESPACE ?= open-arsenal/ams-gra/hello-world-sk

.PHONY: all deps configure build test check clean

all: build

deps:
	@if [ ! -d "ams-vita" ]; then \
		git clone https://$(CI_SERVER_FQDN)/$(HELLO_WORLD_SK_NAMESPACE)/libraries/ams-vita.git ams-vita; \
	fi
	@if [ ! -d "ams-math" ]; then \
		git clone https://$(CI_SERVER_FQDN)/$(HELLO_WORLD_SK_NAMESPACE)/libraries/ams-math.git ams-math; \
	fi

configure: deps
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
