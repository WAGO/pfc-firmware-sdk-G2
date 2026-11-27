# -*-makefile-*-
#
# Copyright (C) 2017 by <MPo>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_LIBWSTD) += libwstd

#
# Paths and names
#
LIBWSTD_BASE           := wstd
LIBWSTD_VERSION        := v2.12.0
LIBWSTD_MD5            :=
LIBWSTD                := $(LIBWSTD_BASE)
LIBWSTD_GIT_URL        := git@svgithub01001.wago.local:BU-Automation/pfc-wstd
LIBWSTD_GIT_BRANCH     := $(LIBWSTD_VERSION)
LIBWSTD_BUILDCONFIG    := Release
LIBWSTD_REPO_SRC_DIR   := $(PTXDIST_WORKSPACE)/repo_src
LIBWSTD_SRC_DIR        := $(LIBWSTD_REPO_SRC_DIR)/$(LIBWSTD)
LIBWSTD_DIR            := $(BUILDDIR)/$(LIBWSTD)
LIBWSTD_LICENSE        := unknown
LIBWSTD_LICENSE_FILE   := LICENSE
LIBWSTD_BIN            := 
LIBWSTD_MAKE_ENV       := $(CROSS_ENV)
LIBWSTD_URL            := file://$(LIBWSTD_SRC_DIR)

LIBWSTD_PACKAGE_NAME             := $(LIBWSTD_BASE)_$(LIBWSTD_VERSION)_$(PTXDIST_IPKG_ARCH_STRING)
LIBWSTD_PLATFORMCONFIGPACKAGEDIR := $(PTXDIST_PLATFORMCONFIGDIR)/packages

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
$(LIBWSTD_SRC_DIR):
	{ mkdir -p $(LIBWSTD_REPO_SRC_DIR) && cd $(LIBWSTD_REPO_SRC_DIR) && git clone $(LIBWSTD_GIT_URL) $(LIBWSTD_SRC_DIR); } \
	  || (rm -fr $(LIBWSTD_SRC_DIR) && false)

$(STATEDIR)/libwstd.get: | $(LIBWSTD_SRC_DIR)
	{ cd $(LIBWSTD_SRC_DIR) && git checkout $(LIBWSTD_GIT_BRANCH); } \
	  || (rm -fr $(LIBWSTD_SRC_DIR) && false)
else
$(STATEDIR)/libwstd.get:
endif
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

$(STATEDIR)/libwstd.extract: 
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@$(call clean, LIBWSTD_DIR)
	@mkdir -p $(LIBWSTD_DIR) && cp -r $(LIBWSTD_SRC_DIR)/* $(LIBWSTD_DIR)
	@$(call patchin, LIBWSTD)
endif
	@$(call touch)

ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
$(STATEDIR)/libwstd.extract.post:
	@$(call targetinfo)
	@$(call touch)
endif

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

LIBWSTD_CONF_TOOL	:= cmake
LIBWSTD_CONF_OPT  := $(CROSS_CMAKE_USR) -D WSTD_DEPLOY_CPP20=OFF -D CMAKE_BUILD_TYPE=$(LIBWSTD_BUILDCONFIG)
LIBWSTD_MAKE_ENV  := $(CROSS_ENV)

ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
$(STATEDIR)/libwstd.prepare:
	@$(call targetinfo)
	@$(call touch)
endif

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
$(STATEDIR)/libwstd.compile:
	@$(call targetinfo)
	@$(call touch)
endif

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/libwstd.install:
	@$(call targetinfo)

ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
# "normal" mode: call "install"
	@$(call world/install, LIBWSTD)

ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_RELEASE
# save install directory to tgz for BSP mode
	@mkdir -p $(LIBWSTD_PLATFORMCONFIGPACKAGEDIR) && \
	  cd $(LIBWSTD_PKGDIR) && tar cvzf $(LIBWSTD_PLATFORMCONFIGPACKAGEDIR)/$(LIBWSTD_PACKAGE_NAME).tgz *
endif

else
# BSP mode: install ipk contents to packages/<project name>
	@mkdir -p $(LIBWSTD_PKGDIR) && \
	  tar xvzf $(LIBWSTD_PLATFORMCONFIGPACKAGEDIR)/$(LIBWSTD_PACKAGE_NAME).tgz -C $(LIBWSTD_PKGDIR)

endif

	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/libwstd.targetinstall:
	@$(call targetinfo)

	@$(call install_init, libwstd)
	@$(call install_fixup, libwstd,PRIORITY,optional)
	@$(call install_fixup, libwstd,SECTION,base)
	@$(call install_fixup, libwstd,AUTHOR,"WAGO GmbH \& Co. KG")
	@$(call install_fixup, libwstd,DESCRIPTION,missing)

	@$(call install_copy, libwstd, 0, 0, 0644, $(LIBWSTD_PKGDIR)/usr/share/licenses/oss/$(LIBWSTD_LICENSE_FILE), /usr/share/licenses/oss/license.libwstd_$(LIBWSTD_VERSION).txt)

	@$(call install_finish, libwstd)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/libwstd.clean:
	@$(call targetinfo)
	@$(call clean, LIBWSTD)
	@$(call clean_pkg, LIBWSTD)

# vim: syntax=make
