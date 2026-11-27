# -*-makefile-*-
#
# Copyright (C) 2012 by <WAGO GmbH & Co. KG>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#

PACKAGES-$(PTXCONF_BACNETSTACKSAMPLE) +=bacnetstacksample

#
#--- paths and names --------------------------------------------------------- 
#

BACNETSTACKSAMPLE_VERSION        := 0.0.1
BACNETSTACKSAMPLE                := bacnetstacksample
BACNETSTACKSAMPLE_URL            := file://local_src/$(BACNETSTACKSAMPLE)
BACNETSTACKSAMPLE_BUILDCONFIG    := Debug
BACNETSTACKSAMPLE_DIR            := $(BUILDDIR)/$(BACNETSTACKSAMPLE)/src
BACNETSTACKSAMPLE_SRC            := $(call ptx/in-path, PTXDIST_PATH, local_src/$(BACNETSTACKSAMPLE))
BACNETSTACKSAMPLE_BUILDROOT_DIR  := $(BUILDDIR)/$(BACNETSTACKSAMPLE)
BACNETSTACKSAMPLE_BUILD_DIR      := $(BACNETSTACKSAMPLE_BUILDROOT_DIR)/bin/$(BACNETSTACKSAMPLE_BUILDCONFIG)
BACNETSTACKSAMPLE_BIN            := $(BACNETSTACKSAMPLE).so.$(BACNETSTACKSAMPLE_VERSION)

BACNETSTACKSAMPLE_PATH           := PATH=$(CROSS_PATH)
BACNETSTACKSAMPLE_MAKE_ENV       := $(CROSS_ENV) \
BUILDCONFIG=$(BACNETSTACKSAMPLE_BUILDCONFIG) \
BIN_DIR=$(BACNETSTACKSAMPLE_BUILD_DIR) \
SCRIPT_DIR=$(PTXDIST_SYSROOT_HOST)/lib/ct-build

#$(info BACNETSTACKSAMPLE_DIR="$(BACNETSTACKSAMPLE_DIR)")
#$(info BACNETSTACKSAMPLE_SRC="$(BACNETSTACKSAMPLE_SRC)")
#$(info BACNETSTACKSAMPLE_BUILDROOT_DIR="$(BACNETSTACKSAMPLE_BUILDROOT_DIR)")
#$(info BACNETSTACKSAMPLE_BUILD_DIR="$(BACNETSTACKSAMPLE_BUILD_DIR)")
#$(info BACNETSTACKSAMPLE_PATH="$(BACNETSTACKSAMPLE_PATH)")
#$(info BACNETSTACKSAMPLE_MAKE_ENV="$(BACNETSTACKSAMPLE_MAKE_ENV)")
#$(info BUILDCONFIG="$(BUILDCONFIG)")
#$(info BIN_DIR="$(BIN_DIR)")
# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

#$(STATEDIR)/$(BACNETSTACKSAMPLE).get:
#	@$(call targetinfo, $@)
#	@$(call touch, $@)

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

$(STATEDIR)/$(BACNETSTACKSAMPLE).extract:
	@$(call targetinfo)
	mkdir -p $(BACNETSTACKSAMPLE_BUILDROOT_DIR)
	if [ ! -L $(BACNETSTACKSAMPLE_DIR) ]; then \
	  ln -s $(BACNETSTACKSAMPLE_SRC) $(BACNETSTACKSAMPLE_DIR); \
	fi
	@$(call touch)
	$(info VAR="$(BACNETSTACKSAMPLE_BUILD_DIR)")
# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#$(STATEDIR)/$(BACNETSTACKSAMPLE).prepare:
#	@$(call targetinfo, $@)
#	@$(call touch, $@)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/$(BACNETSTACKSAMPLE).compile:
#	@$(call targetinfo, $@)
#	@cd $(BACNETSTACKSAMPLE_DIR)/project && \
#		SYSROOT_TARGET=$(PTXDIST_PLATFORMDIR)/sysroot-target \
#		$(BACNETSTACKSAMPLE_ENV) $(BACNETSTACKSAMPLE_PATH) \
#		env \
#		DIST_DIR=$(PTXDIST_PLATFORMDIR) CROSS_COMPILE=$(COMPILER_PREFIX) \
#		$(MAKE)
#	@$(call touch, $@)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/$(BACNETSTACKSAMPLE).install:
	@$(call targetinfo, $@)
	@$(call world/install, BACNETSTACKSAMPLE)
	@$(call touch, $@)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/$(BACNETSTACKSAMPLE).targetinstall:
	@$(call targetinfo, $@)
	@$(call install_init,	$(BACNETSTACKSAMPLE))
	@$(call install_fixup, $(BACNETSTACKSAMPLE),PRIORITY,optional)
	@$(call install_fixup, $(BACNETSTACKSAMPLE),VERSION,$(BACNETSTACKSAMPLE_VERSION))
	@$(call install_fixup, $(BACNETSTACKSAMPLE),SECTION,base)
	@$(call install_fixup, $(BACNETSTACKSAMPLE),DESCRIPTION,missing)
	@$(call install_fixup, $(BACNETSTACKSAMPLE),AUTHOR,"WAGO")
	@$(call install_copy, $(BACNETSTACKSAMPLE), 0, 0, 0755, -, /usr/sbin/bacnetstacksample)
	@$(call install_finish, $(BACNETSTACKSAMPLE))
	@$(call touch, $@)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/$(BACNETSTACKSAMPLE).clean:
	@$(call targetinfo)
	@if [ -d $(BACNETSTACKSAMPLE_DIR) ]; then \
		$(BACNETSTACKSAMPLE_MAKE_ENV) $(BACNETSTACKSAMPLE_PATH) $(MAKE) $(MFLAGS) -C $(BACNETSTACKSAMPLE_DIR) clean; \
	fi
	@$(call clean_pkg, BACNETSTACKSAMPLE)
	@rm -rf $(BACNETSTACKSAMPLE_BUILDROOT_DIR)
