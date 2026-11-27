# -*-makefile-*-
#
# Copyright (C) 2013 by <elrest>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_LIBLIOCLIENT) += liblioclient

#
# Paths and names
#
LIBLIOCLIENT_GIT_URL		:= git@svgithub01001.wago.local:BU-Automation/cc100-local.ios-liblioclient.git
LIBLIOCLIENT_GIT_COMMIT		:= 6c1825bc0051e7ad376f7ef299bc79524a24a50a
LIBLIOCLIENT_VERSION		:= 0.0.4
LIBLIOCLIENT_MD5			:=
LIBLIOCLIENT				:= liblioclient
LIBLIOCLIENT_SRC_DIR        := $(PTXDIST_WORKSPACE)/wago_intern/$(LIBLIOCLIENT)
LIBLIOCLIENT_BUILDROOT_DIR  := $(BUILDDIR)/$(LIBLIOCLIENT)
LIBLIOCLIENT_BUILDCONFIG    := Release
LIBLIOCLIENT_DIR		    := $(LIBLIOCLIENT_BUILDROOT_DIR)/src
LIBLIOCLIENT_BIN_DIR        := $(LIBLIOCLIENT_BUILDROOT_DIR)/bin/$(LIBLIOCLIENT_BUILDCONFIG)
LIBLIOCLIENT_LICENSE		:= WAGO
LIBLIOCLIENT_CONF_TOOL		:= NO
LIBLIOCLIENT_MAKE_ENV		:= $(CROSS_ENV) \
BUILDCONFIG=$(LIBLIOCLIENT_BUILDCONFIG) \
BIN_DIR=$(LIBLIOCLIENT_BIN_DIR) \
SCRIPT_DIR=$(PTXDIST_SYSROOT_HOST)/usr/lib/ct-build \
PTXDIST_PACKAGE_MK_FILE=$(call ptx/in-path, PTXDIST_PATH, rules/liblioclient.make)

LIBLIOCLIENT_PLATFORMCONFIGPACKAGEDIR := $(PTXDIST_PLATFORMCONFIGDIR)/packages
LIBLIOCLIENT_PACKAGE_NAME := $(LIBLIOCLIENT)_$(LIBLIOCLIENT_VERSION)_$(PTXDIST_IPKG_ARCH_STRING)

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

$(STATEDIR)/liblioclient.get:
	@$(call targetinfo)
	@if [ -d "$(LIBLIOCLIENT_SRC_DIR)/.git" ]; then \
		rm -rf "$(LIBLIOCLIENT_SRC_DIR)"; \
		cd "$(PTXDIST_WORKSPACE)/wago_intern" && \
		git clone "$(LIBLIOCLIENT_GIT_URL)" "$(LIBLIOCLIENT_SRC_DIR)" && cd $(LIBLIOCLIENT_SRC_DIR) && git checkout "$(LIBLIOCLIENT_GIT_COMMIT)" || { \
			rm -rf "$(LIBLIOCLIENT_SRC_DIR)"; \
		}; \
	else \
		cd "$(PTXDIST_WORKSPACE)/wago_intern" && \
		git clone "$(LIBLIOCLIENT_GIT_URL)" "$(LIBLIOCLIENT_SRC_DIR)" && cd $(LIBLIOCLIENT_SRC_DIR) && git checkout "$(LIBLIOCLIENT_GIT_COMMIT)" || { \
			rm -rf "$(LIBLIOCLIENT_SRC_DIR)"; \
		}; \
	fi
	@$(call touch)

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

$(STATEDIR)/liblioclient.extract: $(STATEDIR)/liblioclient.get
	@$(call targetinfo)
	@mkdir -p $(LIBLIOCLIENT_BUILDROOT_DIR)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@if [ ! -L $(LIBLIOCLIENT_DIR) ]; then \
	  ln -s $(LIBLIOCLIENT_SRC_DIR) $(LIBLIOCLIENT_DIR); \
	fi
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

$(STATEDIR)/liblioclient.prepare:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES 
	@$(call world/prepare, LIBLIOCLIENT)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/liblioclient.compile: $(STATEDIR)/liblioclient.extract
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES 
	@$(call world/compile, LIBLIOCLIENT)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/liblioclient.install:
	@$(call targetinfo)
ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
# BSP mode: install by extracting tgz file
	@mkdir -p $(LIBLIOCLIENT_PKGDIR) && \
	  tar xvzf $(LIBLIOCLIENT_PLATFORMCONFIGPACKAGEDIR)/$(LIBLIOCLIENT_PACKAGE_NAME).tgz -C $(LIBLIOCLIENT_PKGDIR)
else
# normal mode, call "make install"
	@$(call world/install, LIBLIOCLIENT)

ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_RELEASE
# save install directory to tgz for BSP mode
	@mkdir -p $(LIBLIOCLIENT_PLATFORMCONFIGPACKAGEDIR)
	@cd $(LIBLIOCLIENT_PKGDIR) && tar cvzf $(LIBLIOCLIENT_PLATFORMCONFIGPACKAGEDIR)/$(LIBLIOCLIENT_PACKAGE_NAME).tgz *
endif
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/liblioclient.targetinstall:
	@$(call targetinfo)

	@$(call install_init, liblioclient)
	@$(call install_fixup, liblioclient,PRIORITY,optional)
	@$(call install_fixup, liblioclient,SECTION,base)
	@$(call install_fixup, liblioclient,AUTHOR,"<elrest>")
	@$(call install_fixup, liblioclient,DESCRIPTION,missing)

#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_lib, liblioclient, 0, 0, 0644, liblioclient)
	@$(call install_finish, liblioclient)
	@$(call touch)


# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/liblioclient.clean:
	@$(call targetinfo)
	@-cd $(LIBLIOCLIENT_DIR) && \
		$(LIBLIOCLIENT_MAKE_ENV) $(LIBLIOCLIENT_PATH) $(MAKE) clean
	@$(call clean_pkg, LIBLIOCLIENT)
	@rm -rf $(LIBLIOCLIENT_BUILDROOT_DIR)

# vim: syntax=make
