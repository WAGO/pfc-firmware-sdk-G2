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

PACKAGES-$(PTXCONF_BACNETDEMO) +=bacnetdemo

#
#--- paths and names --------------------------------------------------------- 
#

BACNETDEMO_VERSION        := 0.0.1
BACNETDEMO                := bacnetdemo
BACNETDEMO_URL            := file://local_src/$(BACNETDEMO)
BACNETDEMO_BUILDCONFIG    := Release
BACNETDEMO_DIR            := $(BUILDDIR)/$(BACNETDEMO)/src
BACNETDEMO_SRC            := $(call ptx/in-path, PTXDIST_PATH, local_src/$(BACNETDEMO))
BACNETDEMO_BUILDROOT_DIR  := $(BUILDDIR)/$(BACNETDEMO)
BACNETDEMO_BIN_DIR        := $(BACNETDEMO_BUILDROOT_DIR)/bin/$(BACNETDEMO_BUILDCONFIG)
BACNETDEMO_BIN            := $(BACNETDEMO).so.$(BACNETDEMO_VERSION)

BACNETDEMO_PATH           := PATH=$(CROSS_PATH)
BACNETDEMO_MAKE_ENV       := $(CROSS_ENV) \
BUILDCONFIG=$(BACNETDEMO_BUILDCONFIG) \
BIN_DIR=$(BACNETDEMO_BIN_DIR) \
SCRIPT_DIR=$(PTXDIST_SYSROOT_HOST)/usr/lib/ct-build

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

#$(STATEDIR)/$(BACNETDEMO).get:
#	@$(call targetinfo, $@)
#	@$(call touch, $@)

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

$(STATEDIR)/$(BACNETDEMO).extract:
	@$(call targetinfo)
	mkdir -p $(BACNETDEMO_BUILDROOT_DIR)
	if [ ! -L $(BACNETDEMO_DIR) ]; then \
	  ln -s $(BACNETDEMO_SRC) $(BACNETDEMO_DIR); \
	fi
	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#$(STATEDIR)/$(BACNETDEMO).prepare:
#	@$(call targetinfo, $@)
#	@$(call touch, $@)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/$(BACNETDEMO).compile:
#	@$(call targetinfo, $@)
#	@cd $(BACNETDEMO_DIR)/project && \
#		SYSROOT_TARGET=$(PTXDIST_PLATFORMDIR)/sysroot-target \
#		$(BACNETDEMO_ENV) $(BACNETDEMO_PATH) \
#		env \
#		DIST_DIR=$(PTXDIST_PLATFORMDIR) CROSS_COMPILE=$(COMPILER_PREFIX) \
#		$(MAKE)
#	@$(call touch, $@)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/$(BACNETDEMO).install:
#	@$(call targetinfo, $@)
#	@$(call world/install, BACNETDEMO)
#	@$(call touch, $@)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/$(BACNETDEMO).targetinstall:
	@$(call targetinfo, $@)
	@$(call install_init,	$(BACNETDEMO))
	@$(call install_fixup, $(BACNETDEMO),PRIORITY,optional)
	@$(call install_fixup, $(BACNETDEMO),VERSION,$(BACNETDEMO_VERSION))
	@$(call install_fixup, $(BACNETDEMO),SECTION,base)
	@$(call install_fixup, $(BACNETDEMO),DESCRIPTION,missing)
	@$(call install_fixup, $(BACNETDEMO),AUTHOR,"Nico Baade")
	@$(call install_copy, $(BACNETDEMO), 0, 0, 0755, -, /usr/sbin/bacnetdemo)
	@$(call install_finish, $(BACNETDEMO))
	@$(call touch, $@)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/$(BACNETDEMO).clean:
	@$(call targetinfo)
	@if [ -d $(BACNETDEMO_DIR) ]; then \
		$(BACNETDEMO_MAKE_ENV) $(BACNETDEMO_PATH) $(MAKE) $(MFLAGS) -C $(BACNETDEMO_DIR) clean; \
	fi
	@$(call clean_pkg, BACNETDEMO)
	@rm -rf $(BACNETDEMO_BUILDROOT_DIR)
