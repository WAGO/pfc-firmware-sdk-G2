# -*-makefile-*-
#
# Copyright (C) 2023 by WAGO GmbH \& Co. KG
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_KBUS_MASTERADAPTER) += kbus_masteradapter

#
# Paths and names
#
KBUS_MASTERADAPTER_VERSION        := 0.1.0
KBUS_MASTERADAPTER_MD5            :=
KBUS_MASTERADAPTER                := kbus_masteradapter
KBUS_MASTERADAPTER_BUILDCONFIG    := Release
KBUS_MASTERADAPTER_SRC_DIR        := $(call ptx/in-path, PTXDIST_PATH, wago_intern/$(KBUS_MASTERADAPTER))
KBUS_MASTERADAPTER_BUILDROOT_DIR  := $(BUILDDIR)/$(KBUS_MASTERADAPTER)
KBUS_MASTERADAPTER_DIR            := $(KBUS_MASTERADAPTER_BUILDROOT_DIR)/src
KBUS_MASTERADAPTER_BUILD_DIR      := $(KBUS_MASTERADAPTER_BUILDROOT_DIR)/bin/$(KBUS_MASTERADAPTER_BUILDCONFIG)
KBUS_MASTERADAPTER_LICENSE        := WAGO
KBUS_MASTERADAPTER_CONF_TOOL      := NO
KBUS_MASTERADAPTER_MAKE_ENV       := $(CROSS_ENV) \
BUILDCONFIG=$(KBUS_MASTERADAPTER_BUILDCONFIG) \
BIN_DIR=$(KBUS_MASTERADAPTER_BUILD_DIR) \
SCRIPT_DIR=$(PTXDIST_SYSROOT_HOST)/lib/ct-build \
PTXDIST_PACKAGE_MK_FILE=$(call ptx/in-path, PTXDIST_PATH, rules/kbus_masteradapter.make)

KBUS_MASTERADAPTER_PACKAGE_NAME             := $(KBUS_MASTERADAPTER)_$(KBUS_MASTERADAPTER_VERSION)_$(PTXDIST_IPKG_ARCH_STRING)
KBUS_MASTERADAPTER_PLATFORMCONFIGPACKAGEDIR := $(PTXDIST_PLATFORMCONFIGDIR)/packages

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------


$(STATEDIR)/kbus_masteradapter.extract: 
	@$(call targetinfo)
	@mkdir -p $(KBUS_MASTERADAPTER_BUILDROOT_DIR)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@if [ ! -L $(KBUS_MASTERADAPTER_DIR) ]; then \
	  ln -s $(KBUS_MASTERADAPTER_SRC_DIR) $(KBUS_MASTERADAPTER_DIR); \
	fi
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

$(STATEDIR)/kbus_masteradapter.prepare:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@$(call world/prepare, KBUS_MASTERADAPTER)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/kbus_masteradapter.compile:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@$(call world/compile, KBUS_MASTERADAPTER)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/kbus_masteradapter.install:
	@$(call targetinfo)
ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
# BSP mode: install by extracting tgz file
	@mkdir -p $(KBUS_MASTERADAPTER_PKGDIR) && \
	  tar xvzf $(KBUS_MASTERADAPTER_PLATFORMCONFIGPACKAGEDIR)/$(KBUS_MASTERADAPTER_PACKAGE_NAME).tgz -C $(KBUS_MASTERADAPTER_PKGDIR)
else
# normal mode, call "make install"

	@$(call world/install, KBUS_MASTERADAPTER)

ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_RELEASE
# save install directory to tgz for BSP mode
	@mkdir -p $(KBUS_MASTERADAPTER_PLATFORMCONFIGPACKAGEDIR)
	@cd $(KBUS_MASTERADAPTER_PKGDIR) && tar cvzf $(KBUS_MASTERADAPTER_PLATFORMCONFIGPACKAGEDIR)/$(KBUS_MASTERADAPTER_PACKAGE_NAME).tgz *
endif
endif

	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/kbus_masteradapter.targetinstall:
	@$(call targetinfo)

	@$(call install_init, kbus_masteradapter)
	@$(call install_fixup, kbus_masteradapter,PRIORITY,optional)
	@$(call install_fixup, kbus_masteradapter,SECTION,base)
	@$(call install_fixup, kbus_masteradapter,AUTHOR,"WAGO GmbH \& Co. KG")
	@$(call install_fixup, kbus_masteradapter,DESCRIPTION,missing)

	@$(call install_finish, kbus_masteradapter)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/kbus_masteradapter.clean:
	@$(call targetinfo)
	@if [ -d $(KBUS_MASTERADAPTER_DIR) ]; then \
		$(KBUS_MASTERADAPTER_MAKE_ENV) $(KBUS_MASTERADAPTER_PATH) $(MAKE) $(MFLAGS) -C $(KBUS_MASTERADAPTER_DIR) clean; \
	fi
	@$(call clean_pkg, KBUS_MASTERADAPTER)
	@rm -rf $(KBUS_MASTERADAPTER_BUILDROOT_DIR)

# vim: syntax=make
