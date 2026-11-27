# -*-makefile-*-
#
# Copyright (C) 2020 by WAGO GmbH \& Co. KG
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_EXAMPLE_GET_HS_INFO) += example-get-hs-info

#
# Paths and names
#
EXAMPLE_GET_HS_INFO_VERSION        := 0.1.0
EXAMPLE_GET_HS_INFO_MD5            :=
EXAMPLE_GET_HS_INFO                := example-get-hs-info
EXAMPLE_GET_HS_INFO_BUILDCONFIG    := Release
EXAMPLE_GET_HS_INFO_SRC_DIR        := $(PTXDIST_WORKSPACE)/wago_intern/example/$(EXAMPLE_GET_HS_INFO)
EXAMPLE_GET_HS_INFO_BUILDROOT_DIR  := $(BUILDDIR)/$(EXAMPLE_GET_HS_INFO)
EXAMPLE_GET_HS_INFO_DIR            := $(EXAMPLE_GET_HS_INFO_BUILDROOT_DIR)/src
EXAMPLE_GET_HS_INFO_BUILD_DIR      := $(EXAMPLE_GET_HS_INFO_BUILDROOT_DIR)/bin/$(EXAMPLE_GET_HS_INFO_BUILDCONFIG)
EXAMPLE_GET_HS_INFO_LICENSE        := WAGO
EXAMPLE_GET_HS_INFO_CONF_TOOL      := NO
EXAMPLE_GET_HS_INFO_MAKE_ENV       := $(CROSS_ENV) \
BUILDCONFIG=$(EXAMPLE_GET_HS_INFO_BUILDCONFIG) \
BIN_DIR=$(EXAMPLE_GET_HS_INFO_BUILD_DIR) \
SCRIPT_DIR=$(PTXDIST_SYSROOT_HOST)/lib/ct-build

EXAMPLE_GET_HS_INFO_PACKAGE_NAME             := $(EXAMPLE_GET_HS_INFO)_$(EXAMPLE_GET_HS_INFO_VERSION)_$(PTXDIST_IPKG_ARCH_STRING)
EXAMPLE_GET_HS_INFO_PLATFORMCONFIGPACKAGEDIR := $(PTXDIST_PLATFORMCONFIGDIR)/packages

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------


$(STATEDIR)/example-get-hs-info.extract: 
	@$(call targetinfo)
	@mkdir -p $(EXAMPLE_GET_HS_INFO_BUILDROOT_DIR)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@if [ ! -L $(EXAMPLE_GET_HS_INFO_DIR) ]; then \
	  ln -s $(EXAMPLE_GET_HS_INFO_SRC_DIR) $(EXAMPLE_GET_HS_INFO_DIR); \
	fi
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

$(STATEDIR)/example-get-hs-info.prepare:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@$(call world/prepare, EXAMPLE_GET_HS_INFO)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/example-get-hs-info.compile:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@$(call world/compile, EXAMPLE_GET_HS_INFO)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/example-get-hs-info.install:
	@$(call targetinfo)
ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
# BSP mode: install by extracting tgz file
	@mkdir -p $(EXAMPLE_GET_HS_INFO_PKGDIR) && \
	  tar xvzf $(EXAMPLE_GET_HS_INFO_PLATFORMCONFIGPACKAGEDIR)/$(EXAMPLE_GET_HS_INFO_PACKAGE_NAME).tgz -C $(EXAMPLE_GET_HS_INFO_PKGDIR)
else
# normal mode, call "make install"

	@$(call world/install, EXAMPLE_GET_HS_INFO)

ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_RELEASE
# save install directory to tgz for BSP mode
	@mkdir -p $(EXAMPLE_GET_HS_INFO_PLATFORMCONFIGPACKAGEDIR)
	@cd $(EXAMPLE_GET_HS_INFO_PKGDIR) && tar cvzf $(EXAMPLE_GET_HS_INFO_PLATFORMCONFIGPACKAGEDIR)/$(EXAMPLE_GET_HS_INFO_PACKAGE_NAME).tgz *
endif
endif

	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/example-get-hs-info.targetinstall:
	@$(call targetinfo)

	@$(call install_init, example-get-hs-info)
	@$(call install_fixup, example-get-hs-info,PRIORITY,optional)
	@$(call install_fixup, example-get-hs-info,SECTION,base)
	@$(call install_fixup, example-get-hs-info,AUTHOR,"WAGO GmbH \& Co. KG")
	@$(call install_fixup, example-get-hs-info,DESCRIPTION,missing)

	@$(call install_finish, example-get-hs-info)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/example-get-hs-info.clean:
	@$(call targetinfo)
	@if [ -d $(EXAMPLE_GET_HS_INFO_DIR) ]; then \
		$(EXAMPLE_GET_HS_INFO_MAKE_ENV) $(EXAMPLE_GET_HS_INFO_PATH) $(MAKE) $(MFLAGS) -C $(EXAMPLE_GET_HS_INFO_DIR) clean; \
	fi
	@$(call clean_pkg, EXAMPLE_GET_HS_INFO)
	@rm -rf $(EXAMPLE_GET_HS_INFO_BUILDROOT_DIR)

# vim: syntax=make
