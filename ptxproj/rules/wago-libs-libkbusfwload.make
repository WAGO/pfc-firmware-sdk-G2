# -*-makefile-*-
#
# Copyright (C) 2024 by WAGO GmbH \& Co. KG
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_LIBKBUSFWLOAD) += libkbusfwload

#
# Paths and names
#
LIBKBUSFWLOAD                := libkbusfwload
LIBKBUSFWLOAD_VERSION        := 1.1.0
LIBKBUSFWLOAD_MD5            :=
LIBKBUSFWLOAD_BUILDCONFIG    := Release
LIBKBUSFWLOAD_GIT_URL        := git@svgithub01001.wago.local:BU-Automation/pfc-kbus-fwload.git
LIBKBUSFWLOAD_GIT_REF        := v$(LIBKBUSFWLOAD_VERSION)
LIBKBUSFWLOAD_REPO_SRC_DIR   := $(PTXDIST_WORKSPACE)/repo_src
LIBKBUSFWLOAD_SRC_DIR        := $(LIBKBUSFWLOAD_REPO_SRC_DIR)/$(LIBKBUSFWLOAD)
LIBKBUSFWLOAD_BUILDROOT_DIR  := $(BUILDDIR)/$(LIBKBUSFWLOAD)
LIBKBUSFWLOAD_DIR            := $(LIBKBUSFWLOAD_BUILDROOT_DIR)/src
LIBKBUSFWLOAD_BIN_DIR        := $(LIBKBUSFWLOAD_BUILDROOT_DIR)/bin/$(LIBKBUSFWLOAD_BUILDCONFIG)
LIBKBUSFWLOAD_LICENSE        := WAGO
LIBKBUSFWLOAD_CONF_TOOL      := cmake
LIBKBUSFWLOAD_CONF_OPT       := $(CROSS_CMAKE_USR) -D BUILD_TESTING=OFF
LIBKBUSFWLOAD_MAKE_ENV       := $(CROSS_ENV)

LIBKBUSFWLOAD_PACKAGE_NAME             := $(LIBKBUSFWLOAD)_$(LIBKBUSFWLOAD_VERSION)_$(PTXDIST_IPKG_ARCH_STRING)
LIBKBUSFWLOAD_PLATFORMCONFIGPACKAGEDIR := $(PTXDIST_PLATFORMCONFIGDIR)/packages

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
$(LIBKBUSFWLOAD_SRC_DIR):
	{ mkdir -p $(LIBKBUSFWLOAD_REPO_SRC_DIR) && cd $(LIBKBUSFWLOAD_REPO_SRC_DIR) && git clone $(LIBKBUSFWLOAD_GIT_URL) $(LIBKBUSFWLOAD_SRC_DIR); } \
	  || (rm -rf $(LIBKBUSFWLOAD_SRC_DIR) && false)

$(STATEDIR)/libkbusfwload.get: | $(LIBKBUSFWLOAD_SRC_DIR)
	{ cd $(LIBKBUSFWLOAD_SRC_DIR) && git fetch -pP && git checkout $(LIBKBUSFWLOAD_GIT_REF); } \
	  || (rm -rf $(LIBKBUSFWLOAD) && false)
else
$(STATEDIR)/libkbusfwload.get:
endif
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

$(STATEDIR)/libkbusfwload.extract:
	@$(call targetinfo)
	@mkdir -p $(LIBKBUSFWLOAD_BUILDROOT_DIR)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@if [ ! -L $(LIBKBUSFWLOAD_DIR) ]; then \
	  ln -s $(LIBKBUSFWLOAD_SRC_DIR) $(LIBKBUSFWLOAD_DIR); \
	fi
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

$(STATEDIR)/libkbusfwload.prepare:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@$(call world/prepare, LIBKBUSFWLOAD)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/libkbusfwload.compile:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@$(call world/compile, LIBKBUSFWLOAD)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/libkbusfwload.install:
	@$(call targetinfo)
ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
# BSP mode: install by extracting tgz file
	@mkdir -p $(LIBKBUSFWLOAD_PKGDIR) && \
	  tar xvzf $(LIBKBUSFWLOAD_PLATFORMCONFIGPACKAGEDIR)/$(LIBKBUSFWLOAD_PACKAGE_NAME).tgz -C $(LIBKBUSFWLOAD_PKGDIR)
else
# normal mode, call "make install"

	@$(call world/install, LIBKBUSFWLOAD)

ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_RELEASE
# save install directory to tgz for BSP mode
	@mkdir -p $(LIBKBUSFWLOAD_PLATFORMCONFIGPACKAGEDIR)
	@cd $(LIBKBUSFWLOAD_PKGDIR) && tar cvzf $(LIBKBUSFWLOAD_PLATFORMCONFIGPACKAGEDIR)/$(LIBKBUSFWLOAD_PACKAGE_NAME).tgz *
endif
endif

	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/libkbusfwload.targetinstall:
	@$(call targetinfo)

	@$(call install_init, libkbusfwload)
	@$(call install_fixup, libkbusfwload,PRIORITY,optional)
	@$(call install_fixup, libkbusfwload,SECTION,base)
	@$(call install_fixup, libkbusfwload,AUTHOR,"WAGO GmbH \& Co. KG")
	@$(call install_fixup, libkbusfwload,DESCRIPTION,missing)

	@$(call install_lib, libkbusfwload, 0, 0, 0644, libkbusfwload)
	@$(call install_copy, libkbusfwload, 0, 0, 0755, -, /usr/sbin/kbusfwloader)
	@$(call install_alternative, libkbusfwload, 0, 0, 755, /etc/init.d/check_kbusfw)
	@$(call install_link, libkbusfwload, ../init.d/check_kbusfw, /etc/rc.d/S26_check_kbusfw)

	@$(call install_finish, libkbusfwload)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------
# Use default

# vim: syntax=make
