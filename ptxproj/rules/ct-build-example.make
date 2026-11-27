# -*-makefile-*-
#
# Copyright (C) 2017 by Jens Breitenstein <jens.breitenstein@wago.com>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_CT_BUILD_EXAMPLE) += ct-build-example

#
# Paths and names
#
CT_BUILD_EXAMPLE_VERSION        := 0.0.1
CT_BUILD_EXAMPLE_MD5            :=
CT_BUILD_EXAMPLE                := ct-build-example
CT_BUILD_EXAMPLE_SUFFIX         := 
CT_BUILD_EXAMPLE_URL            := 
CT_BUILD_EXAMPLE_BUILDCONFIG    := Release
CT_BUILD_EXAMPLE_SRC_DIR        := $(PTXDIST_WORKSPACE)/wago_intern/$(CT_BUILD_EXAMPLE)
CT_BUILD_EXAMPLE_BUILDROOT_DIR  := $(BUILDDIR)/$(CT_BUILD_EXAMPLE)
CT_BUILD_EXAMPLE_DIR            := $(CT_BUILD_EXAMPLE_BUILDROOT_DIR)/src
CT_BUILD_EXAMPLE_BUILD_DIR      := $(CT_BUILD_EXAMPLE_BUILDROOT_DIR)/bin/$(CT_BUILD_EXAMPLE_BUILDCONFIG)
CT_BUILD_EXAMPLE_LICENSE        := unknown
CT_BUILD_EXAMPLE_BIN            := $(CT_BUILD_EXAMPLE).so.$(CT_BUILD_EXAMPLE_VERSION)
CT_BUILD_EXAMPLE_CONF_TOOL      := NO
CT_BUILD_EXAMPLE_MAKE_ENV       := $(CROSS_ENV) \
BUILDCONFIG=$(CT_BUILD_EXAMPLE_BUILDCONFIG) \
BIN_DIR=$(CT_BUILD_EXAMPLE_BUILD_DIR) \
SCRIPT_DIR=$(PTXDIST_SYSROOT_HOST)/lib/ct-build

# During BSP creation local_src is deleted and the source code directories are
# copied on demand. To handle this condition an order-only dependency on
# the source code directory is created. When it is missing, the target below
# is executed and an error message is generated.
$(CT_BUILD_EXAMPLE_SRC_DIR):
	@echo "Error: $@: directory not found!" >&2; \
	exit 2


# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

$(STATEDIR)/ct-build-example.extract: | $(CT_BUILD_EXAMPLE_SRC_DIR)
	@$(call targetinfo)
	@mkdir -p $(CT_BUILD_EXAMPLE_BUILDROOT_DIR)
	@if [ ! -L $(CT_BUILD_EXAMPLE_DIR) ]; then \
	  ln -s $(CT_BUILD_EXAMPLE_SRC_DIR) $(CT_BUILD_EXAMPLE_DIR); \
	fi
	@$(call touch)

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

#$(CT_BUILD_EXAMPLE_SOURCE):
#	@$(call targetinfo)
#	@$(call get, CT_BUILD_EXAMPLE)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#$(STATEDIR)/ct-build-example.prepare:
#	@$(call targetinfo)
#	@$(call clean, $(CT_BUILD_EXAMPLE_DIR)/config.cache)
#	cd $(CT_BUILD_EXAMPLE_DIR) && \
#		$(CT_BUILD_EXAMPLE_PATH) $(CT_BUILD_EXAMPLE_ENV) \
#		./configure $(CT_BUILD_EXAMPLE_CONF_OPT)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/ct-build-example.compile:
#	@$(call targetinfo)
#	@$(call world/compile, CT_BUILD_EXAMPLE)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/ct-build-example.install:
#	@$(call targetinfo)
#	@$(call world/install, CT_BUILD_EXAMPLE)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/ct-build-example.targetinstall:
	@$(call targetinfo)

	@$(call install_init, ct-build-example)
	@$(call install_fixup, ct-build-example,PRIORITY,optional)
	@$(call install_fixup, ct-build-example,SECTION,base)
	@$(call install_fixup, ct-build-example,AUTHOR,"Jens Breitenstein <jens.breitenstein@wago.com>")
	@$(call install_fixup, ct-build-example,DESCRIPTION,missing)

	@$(call install_lib, ct-build-example, 0, 0, 0644, libct-build-example)

	@$(call install_finish, ct-build-example)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/ct-build-example.clean:
	@$(call targetinfo)
	@if [ -d $(CT_BUILD_EXAMPLE_DIR) ]; then \
	$(CT_BUILD_EXAMPLE_MAKE_ENV) $(CT_BUILD_EXAMPLE_PATH) $(MAKE) $(MFLAGS) -C $(CT_BUILD_EXAMPLE_DIR) clean; \
	fi
	@$(call clean_pkg, CT_BUILD_EXAMPLE)
	@rm -rf $(CT_BUILD_EXAMPLE_BUILDROOT_DIR)

# vim: syntax=make
