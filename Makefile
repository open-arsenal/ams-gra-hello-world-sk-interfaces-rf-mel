BUILD_DIR ?= build
CMAKE ?= cmake
CTEST ?= ctest
CPPCHECK ?= cppcheck
CI_SERVER_FQDN ?= gitlab.com
HELLO_WORLD_SK_NAMESPACE ?= open-arsenal/ams-gra/hello-world-sk
AMS_VITA_REF ?= v2026.11.01
AMS_MATH_REF ?= v2026.11.01

.PHONY: all deps configure build test lint check audit gate host-gate clean

all: build

deps:
	@if [ ! -d "ams-vita" ]; then \
		if [ -d "/build/ams-vita" ]; then \
			cp -r /build/ams-vita ams-vita; \
		else \
			RESOLVED_AMS_VITA="$$(if command -v hwsk-resolve-ref >/dev/null 2>&1; then hwsk-resolve-ref --dep-version "$(AMS_VITA_REF)" --mode git; else printf '%s' "$(AMS_VITA_REF)"; fi)"; \
			git clone --depth 1 --branch "$$RESOLVED_AMS_VITA" "https://$(CI_SERVER_FQDN)/$(HELLO_WORLD_SK_NAMESPACE)/libraries/ams-vita.git" ams-vita; \
		fi; \
	fi
	@if [ ! -d "ams-math" ]; then \
		if [ -d "/build/ams-math" ]; then \
			cp -r /build/ams-math ams-math; \
		else \
			RESOLVED_AMS_MATH="$$(if command -v hwsk-resolve-ref >/dev/null 2>&1; then hwsk-resolve-ref --dep-version "$(AMS_MATH_REF)" --mode git; else printf '%s' "$(AMS_MATH_REF)"; fi)"; \
			git clone --depth 1 --branch "$$RESOLVED_AMS_MATH" "https://$(CI_SERVER_FQDN)/$(HELLO_WORLD_SK_NAMESPACE)/libraries/ams-math.git" ams-math; \
		fi; \
	fi

configure: deps
	@if [ ! -f "$(BUILD_DIR)/CMakeCache.txt" ]; then \
		$(CMAKE) -S . -B $(BUILD_DIR) -DCMAKE_EXPORT_COMPILE_COMMANDS=ON; \
	fi

build: configure
	@if [ "$(BUILD_DIR)" = "/build/build" ] && [ -f "/build/build/CMakeCache.txt" ]; then \
		true; \
	else \
		$(CMAKE) --build $(BUILD_DIR) --parallel; \
	fi

test: build
	$(CTEST) --test-dir $(BUILD_DIR) --output-on-failure

lint: configure
	$(CPPCHECK) --enable=warning,style,performance,portability \
		--check-level=exhaustive \
		--error-exitcode=1 \
		--language=c++ \
		--suppress=syntaxError \
		--suppress=unusedStructMember \
		--suppress=returnByReference \
		--suppress=useStlAlgorithm \
		--suppress=missingOverride \
		--suppress=passedByValue \
		-I include/ $$(find include -name "*.h" -o -name "*.hpp")

check: test lint

audit:
	@test -f LICENSE || test -f LICENSE.md || { echo "ERROR: LICENSE or LICENSE.md must exist at repository root"; exit 1; }
	@test -f INTENT.md || { echo "ERROR: INTENT.md must exist at repository root"; exit 1; }
	@test -f README.md || { echo "ERROR: README.md must exist at repository root"; exit 1; }
	@test -f CONTRIBUTING.md || { echo "ERROR: CONTRIBUTING.md must exist at repository root"; exit 1; }

gate: check audit

host-gate: gate

clean:
	rm -rf $(BUILD_DIR)
