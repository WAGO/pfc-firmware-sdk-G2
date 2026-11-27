#######################################################################################################################
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.
#
# Copyright (c) 2021-2026 WAGO GmbH & Co. KG
#
# Contributors:
#   PEn: WAGO GmbH & Co. KG
#######################################################################################################################
# Makefile for PTXdist package wdx-apitest.
#
# For further information about the PTXdist project and license conditions
# see the PTXdist README file.
#

#
# We provide this package
#
LAZY_PACKAGES-$(PTXCONF_WDX_APITEST) += wdx-apitest

#
# Paths and names
#
WDX_APITEST_BASE           := wdx-apitest
WDX_APITEST_VERSION        := 1.0.0
WDX_APITEST_MD5            :=
WDX_APITEST                := $(WDX_APITEST_BASE)
WDX_APITEST_GIT_URL        := git@svgithub01001.wago.local:BU-Automation/wdx-linux-apitest
WDX_APITEST_URL            := file://$(WDX_APITEST_SRC_DIR)
WDX_APITEST_GIT_BRANCH     := $(WDX_APITEST_VERSION)
WDX_APITEST_BUILDCONFIG    := $(WDX_LINUX_BUILDCONFIG)
WDX_APITEST_REPO_SRC_DIR   := $(PTXDIST_WORKSPACE)/repo_src
WDX_APITEST_SRC_DIR        := $(WDX_APITEST_REPO_SRC_DIR)/$(WDX_APITEST)
WDX_APITEST_DIR            := $(BUILDDIR)/$(WDX_APITEST)/src
WDX_APITEST_LICENSE        := MIT
WDX_APITEST_BIN            := 

WDX_APITEST_PACKAGE_NAME             := $(WDX_APITEST_BASE)_$(WDX_APITEST_VERSION)_$(PTXDIST_IPKG_ARCH_STRING)
WDX_APITEST_PLATFORMCONFIGPACKAGEDIR := $(PTXDIST_PLATFORMCONFIGDIR)/packages

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
$(WDX_APITEST_SRC_DIR):
	{ mkdir -p $(WDX_APITEST_REPO_SRC_DIR) && cd $(WDX_APITEST_REPO_SRC_DIR) && git clone $(WDX_APITEST_GIT_URL) $(WDX_APITEST_SRC_DIR); } \
	  || (rm -rf $(WDX_APITEST_SRC_DIR) && false)

$(STATEDIR)/wdx-apitest.get: | $(WDX_APITEST_SRC_DIR)
	{ cd $(WDX_APITEST_SRC_DIR) && git fetch -pP && git checkout $(WDX_APITEST_GIT_BRANCH); } \
	  || (rm -rf $(WDX_APITEST_SRC_DIR) && false)
else
$(STATEDIR)/wdx-apitest.get:
endif
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------
$(STATEDIR)/wdx-apitest.extract:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@$(call clean, WDX_APITEST_DIR)
	@mkdir -p $(WDX_APITEST_DIR) && cp -r $(WDX_APITEST_SRC_DIR)/* $(WDX_APITEST_DIR)
	@$(call patchin, WDX_APITEST)
endif
	@$(call touch)

ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
$(STATEDIR)/wdx-apitest.extract.post:
	@$(call targetinfo)
	@$(call touch)
endif

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------
WDX_APITEST_PATH      := PATH=$(CROSS_PATH)
WDX_APITEST_CONF_TOOL := cmake
WDX_APITEST_CONF_OPT  := $(CROSS_CMAKE_USR) -D CMAKE_BUILD_TYPE=$(WDX_APITEST_BUILDCONFIG) -D FETCH_DEPENDENCIES:BOOL=OFF -D WITHOUT_TEST:BOOL=ON
WDX_APITEST_MAKE_ENV  := $(CROSS_ENV)

ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
$(STATEDIR)/wdx-apitest.prepare:
	@$(call targetinfo)
	@$(call touch)
endif

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------
ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
$(STATEDIR)/wdx-apitest.compile:
	@$(call targetinfo)
	@$(call touch)
endif

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------
$(STATEDIR)/wdx-apitest.install:
	@$(call targetinfo)

ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
# "normal" mode: call "install"
	@$(call world/install, WDX_APITEST)

ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_RELEASE
# save install directory contents for BSP
	@mkdir -p $(WDX_APITEST_PLATFORMCONFIGPACKAGEDIR) && \
	  cd $(WDX_APITEST_PKGDIR) && tar cvzf $(WDX_APITEST_PLATFORMCONFIGPACKAGEDIR)/$(WDX_APITEST_PACKAGE_NAME).tgz *
endif

else
# BSP mode: install ipk contents to packages/<project name>
	@mkdir -p $(WDX_APITEST_PKGDIR) && \
	  tar xvzf $(WDX_APITEST_PLATFORMCONFIGPACKAGEDIR)/$(WDX_APITEST_PACKAGE_NAME).tgz -C $(WDX_APITEST_PKGDIR)
endif

	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------
$(STATEDIR)/wdx-apitest.targetinstall:
	@$(call targetinfo)

	@$(call install_init, wdx-apitest)
	@$(call install_fixup, wdx-apitest,PRIORITY,optional)
	@$(call install_fixup, wdx-apitest,SECTION,base)
	@$(call install_fixup, wdx-apitest,AUTHOR,"PEn - WAGO GmbH \& Co. KG")
	@$(call install_fixup, wdx-apitest,DESCRIPTION,missing)

	@$(call install_copy, wdx-apitest, 0, 0, 0750, -, /usr/sbin/apitest)

	# install model files into "disabled" wde directory
	@$(call install_copy, wdx-apitest, 0, 0, 0755,        /etc/wdx/wde/disabled)
	@$(call install_copy, wdx-apitest, 0, 0, 0644, \
	  $(WDX_APITEST_PKGDIR)/etc/wdx/wde/apitest.wdd.json, /etc/wdx/wde/disabled/apitest.wdd.json)
	@$(call install_copy, wdx-apitest, 0, 0, 0644, \
	  $(WDX_APITEST_PKGDIR)/etc/wdx/wde/apitest.wdm.json, /etc/wdx/wde/disabled/apitest.wdm.json)

# busybox init
ifdef PTXCONF_INITMETHOD_BBINIT
	@$(call install_alternative, wdx-apitest, 0,   0, 0700,    /etc/init.d/apitest)
endif # PTXCONF_INITMETHOD_BBINIT

	@$(call install_finish, wdx-apitest)
	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------
# Use default

# vim: syntax=make
