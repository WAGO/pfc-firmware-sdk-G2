# ==============================================================================
# Host GCC Version Validation
# ==============================================================================
#
# This makefile validates that the host GCC compiler version is within the
# supported range for this PTXdist project.
#
# WHAT IS CHECKED:
# - Extracts GCC version from PTXCONF_SETUP_HOST_CC compiler
# - Validates version is >= GCC_MIN_VERSION and <= GCC_MAX_VERSION
# - Fails the build with helpful error messages if version is incompatible
#
# WHY THIS IS NECESSARY:
# - Different GCC versions have varying C++ standard support and ABI compatibility
# - Newer GCC versions may introduce stricter warnings that break legacy code
# - Older GCC versions may lack required language features or bug fixes
# - Ensures consistent build environment across development team and CI/CD
# - Prevents hard-to-debug runtime issues caused by compiler differences
#
# CONFIGURATION:
# - Adjust GCC_MIN_VERSION and GCC_MAX_VERSION below for your project needs
# - Run 'ptxdist setup' to configure a different GCC compiler if needed
#
# ==============================================================================

$(STATEDIR)/autogen-tools.targetinstall.post: $(STATEDIR)/host-gcc-version-check

# Define allowed GCC version range
GCC_MIN_VERSION := 11.0.0
GCC_MAX_VERSION := 11.99.99

# Function to extract GCC version
define get_gcc_version
$(shell $(PTXCONF_SETUP_HOST_CC) --version 2>/dev/null | head -n1 | sed -n 's/.*\s\([0-9]\+\.[0-9]\+\.[0-9]\+\).*/\1/p')
endef

# Function to compare versions (returns 1 if version1 >= version2, 0 otherwise)
define version_ge
$(shell printf '%s\n%s\n' "$(1)" "$(2)" | sort -V | head -n1 | grep -q "^$(2)$$" && echo 1 || echo 0)
endef

# Function to compare versions (returns 1 if version1 <= version2, 0 otherwise)
define version_le
$(shell printf '%s\n%s\n' "$(1)" "$(2)" | sort -V | tail -n1 | grep -q "^$(2)$$" && echo 1 || echo 0)
endef

# Function to extract major version from version string (e.g., "11.2.0" -> "11")
define get_major_version
$(shell echo '$(1)' | cut -d. -f1 | grep -o '^[0-9]\+')
endef

# Function to extract major and minor version from version string (e.g., "2020.08.0" -> "2020.08")
define get_major_minor_version
$(shell echo '$(1)' | cut -d. -f1-2 | grep -o '^[0-9]\+\.[0-9]\+')
endef

PTXDIST_RCFILE ?= $(HOME)/.ptxdist/ptxdistrc-$(call get_major_minor_version,$(PTXDIST_VERSION_FULL))

$(STATEDIR)/host-gcc-version-check: $(PTXDIST_RCFILE)
	@echo "Checking Host GCC version..."
	$(eval GCC_VERSION := $(call get_gcc_version))
	@if [ -z "$(GCC_VERSION)" ]; then \
		echo "ERROR: Could not determine Host GCC version from: $(PTXCONF_SETUP_HOST_CC)"; \
		exit 1; \
	fi
	@echo "Found Host GCC version: $(GCC_VERSION)"
	@if [ "$(call version_ge,$(GCC_VERSION),$(GCC_MIN_VERSION))" != "1" ]; then \
		echo "ERROR: Host GCC version $(GCC_VERSION) is below minimum required version $(GCC_MIN_VERSION)" >&2; \
		echo -e "HINT: Run 'ptxdist setup' to select a newer GCC version ($(GCC_MIN_VERSION) - $(GCC_MAX_VERSION)) in developer options, use e.g. 'gcc-$(call get_major_version,$(GCC_MAX_VERSION))' for 'host CC'.\n Set 'host CPP' and 'host 'CXX' accordingly."; \
		exit 1; \
	fi
	@if [ "$(call version_le,$(GCC_VERSION),$(GCC_MAX_VERSION))" != "1" ]; then \
		echo "ERROR: Host GCC version $(GCC_VERSION) is above maximum supported version $(GCC_MAX_VERSION)" >&2; \
		echo -e "HINT: Run 'ptxdist setup' to select an older GCC version ($(GCC_MIN_VERSION) - $(GCC_MAX_VERSION)) in developer options, use e.g. 'gcc-$(call get_major_version,$(GCC_MAX_VERSION))' for 'host CC'.\n Set 'host CPP' and 'host 'CXX' accordingly."; \
		exit 1; \
	fi
	@echo "Host GCC version $(GCC_VERSION) is within allowed range [$(GCC_MIN_VERSION) - $(GCC_MAX_VERSION)]"
	@if [ ! -f $@ ]; then \
		touch $@; \
	fi
