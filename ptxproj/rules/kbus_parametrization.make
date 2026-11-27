# -*-makefile-*-
#
# Copyright (C) 2021 by WAGO GmbH \& Co. KG
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_KBUS_PARAMETRIZATION) += kbus_parametrization

#
# Paths and names
#
KBUS_PARAMETRIZATION_VERSION        := 0.0.1
KBUS_PARAMETRIZATION_MD5            :=
KBUS_PARAMETRIZATION                := kbus_parametrization
KBUS_PARAMETRIZATION_BUILDCONFIG    := Release
KBUS_PARAMETRIZATION_SRC_DIR        := $(PTXDIST_WORKSPACE)/wago_intern/$(KBUS_PARAMETRIZATION)
KBUS_PARAMETRIZATION_BUILDROOT_DIR  := $(BUILDDIR)/$(KBUS_PARAMETRIZATION)
KBUS_PARAMETRIZATION_DIR            := $(KBUS_PARAMETRIZATION_BUILDROOT_DIR)/src
KBUS_PARAMETRIZATION_BUILD_DIR      := $(KBUS_PARAMETRIZATION_BUILDROOT_DIR)/bin/$(KBUS_PARAMETRIZATION_BUILDCONFIG)
KBUS_PARAMETRIZATION_SOURCE_BASEDIR := wago_intern/artifactory_sources
ifdef PTXCONF_KBUS_PARAMETRIZATION_DEV
KBUS_PARAMETRIZATION_DEV_BRANCH     := $(PTXCONF_KBUS_PARAMETRIZATION_DEV_BRANCH)
KBUS_PARAMETRIZATION_GIT_URL        := https://svgithub01001.wago.local/BU-Automation/wdx-kbus_parametrization
else
KBUS_PARAMETRIZATION_URL            := $(call jfrog_template_to_url, KBUS_PARAMETRIZATION)
endif 

KBUS_PARAMETRIZATION_LICENSE        := WAGO
KBUS_PARAMETRIZATION_CONF_TOOL      := NO
KBUS_PARAMETRIZATION_MAKE_ENV       := $(CROSS_ENV) \
BUILDCONFIG=$(KBUS_PARAMETRIZATION_BUILDCONFIG) \
BIN_DIR=$(KBUS_PARAMETRIZATION_BUILD_DIR) \
SCRIPT_DIR=$(PTXDIST_SYSROOT_HOST)/lib/ct-build

KBUS_PARAMETRIZATION_PACKAGE_NAME             := $(KBUS_PARAMETRIZATION)_$(KBUS_PARAMETRIZATION_VERSION)_$(PTXDIST_IPKG_ARCH_STRING)
KBUS_PARAMETRIZATION_PLATFORMCONFIGPACKAGEDIR := $(PTXDIST_PLATFORMCONFIGDIR)/packages


# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------
# This Get target is not a ptxdist step 
# The ptxdist get-extract prepare the packet. ptxdist clean delete this packet.
# The version diversity is one packet. In case of packet develop process done in 
# git the version diversity is mannaged by the tool. The version history
# aren’d delete by a ptxdist mechanisms. Therfore the ptxdist get step is not used in
# this situation.

$(PTXDIST_WORKSPACE)/wago_intern/$(KBUS_PARAMETRIZATION):
	@if [ -z $(KBUS_PARAMETRIZATION_DEV_BRANCH) ]; then \
	  mkdir -p $(PTXDIST_WORKSPACE)/wago_intern/$(KBUS_PARAMETRIZATION) $(KBUS_PARAMETRIZATION_SOURCE_BASEDIR) && \
	  	${PTXDIST_WORKSPACE}/scripts/wago/artifactory.sh fetch \
	  '$(KBUS_PARAMETRIZATION_URL)' '$(KBUS_PARAMETRIZATION_SOURCE_BASEDIR)/$(KBUS_PARAMETRIZATION)_$(KBUS_PARAMETRIZATION_VERSION).tgz' \
	  '$(KBUS_PARAMETRIZATION_SOURCE_BASEDIR)/$(KBUS_PARAMETRIZATION)_$(KBUS_PARAMETRIZATION_VERSION).md5' && \
	  tar xzf $(KBUS_PARAMETRIZATION_SOURCE_BASEDIR)/$(KBUS_PARAMETRIZATION)_$(KBUS_PARAMETRIZATION_VERSION).tgz -C $(KBUS_PARAMETRIZATION_SRC_DIR) --strip-components=1 && \
	  echo "extract $(KBUS_PARAMETRIZATION_SOURCE_BASEDIR)/$(KBUS_PARAMETRIZATION)_$(KBUS_PARAMETRIZATION_VERSION).tgz to $(PTXDIST_WORKSPACE)/wago_intern/$(KBUS_PARAMETRIZATION)"; \
	else \
	  { cd $(PTXDIST_WORKSPACE)/wago_intern && git clone $(KBUS_PARAMETRIZATION_GIT_URL) $(KBUS_PARAMETRIZATION); } \
	    || rm -fr $(PTXDIST_WORKSPACE)/wago_intern/$(KBUS_PARAMETRIZATION); \
	  { cd $(PTXDIST_WORKSPACE)/wago_intern/$(KBUS_PARAMETRIZATION) && git checkout $(KBUS_PARAMETRIZATION_DEV_BRANCH); } \
	  || rm -fr $(PTXDIST_WORKSPACE)/wago_intern/$(KBUS_PARAMETRIZATION); \
	  echo "clone $(KBUS_PARAMETRIZATION_GIT_URL) to $(PTXDIST_WORKSPACE)/wago_intern/$(KBUS_PARAMETRIZATION)"; \
	fi


# ----------------------------------------------------------------------------
# Extract.Post
# ----------------------------------------------------------------------------
ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
$(STATEDIR)/kbus_parametrization.extract.post:
	@$(call targetinfo)
	@$(call touch)
endif

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------
$(STATEDIR)/kbus_parametrization.extract: | $(PTXDIST_WORKSPACE)/wago_intern/$(KBUS_PARAMETRIZATION)
	@$(call targetinfo)
	@mkdir -p $(KBUS_PARAMETRIZATION_BUILDROOT_DIR)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@if [ ! -L $(KBUS_PARAMETRIZATION_DIR) ]; then \
	  ln -s $(KBUS_PARAMETRIZATION_SRC_DIR) $(KBUS_PARAMETRIZATION_DIR); \
	fi
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

$(STATEDIR)/kbus_parametrization.prepare:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@$(call world/prepare, KBUS_PARAMETRIZATION)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/kbus_parametrization.compile:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@$(call world/compile, KBUS_PARAMETRIZATION)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/kbus_parametrization.install:
	@$(call targetinfo)
ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
# BSP mode: install by extracting tgz file
	@mkdir -p $(KBUS_PARAMETRIZATION_PKGDIR) && \
	  tar xvzf $(KBUS_PARAMETRIZATION_PLATFORMCONFIGPACKAGEDIR)/$(KBUS_PARAMETRIZATION_PACKAGE_NAME).tgz -C $(KBUS_PARAMETRIZATION_PKGDIR)
else
# normal mode, call "make install"

	@$(call world/install, KBUS_PARAMETRIZATION)

ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_RELEASE
# save install directory to tgz for BSP mode
	@mkdir -p $(KBUS_PARAMETRIZATION_PLATFORMCONFIGPACKAGEDIR)
	@cd $(KBUS_PARAMETRIZATION_PKGDIR) && tar cvzf $(KBUS_PARAMETRIZATION_PLATFORMCONFIGPACKAGEDIR)/$(KBUS_PARAMETRIZATION_PACKAGE_NAME).tgz *
endif
endif

	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/kbus_parametrization.targetinstall:
	@$(call targetinfo)

	@$(call install_init, kbus_parametrization)
	@$(call install_fixup, kbus_parametrization,PRIORITY,optional)
	@$(call install_fixup, kbus_parametrization,SECTION,base)
	@$(call install_fixup, kbus_parametrization,AUTHOR,"WAGO GmbH \& Co. KG")
	@$(call install_fixup, kbus_parametrization,DESCRIPTION,missing)

ifdef PTXCONF_KBUS_PARAMETRIZATION_DAEMON
	@$(call install_copy, kbus_parametrization, 0, 0, 0750, -, /usr/sbin/kbus_parametrization)

ifdef PTXCONF_INITMETHOD_BBINIT
ifdef PTXCONF_KBUS_PARAMETRIZATION_STARTSCRIPT
	@$(call install_alternative, kbus_parametrization, 0, 0, 0755, /etc/init.d/kbus_parametrization)

ifneq ($(call remove_quotes,$(PTXCONF_KBUS_PARAMETRIZATION_BBINIT_LINK)),)
	@$(call install_link, kbus_parametrization, \
		../init.d/kbus_parametrization, \
		/etc/rc.d/$(PTXCONF_KBUS_PARAMETRIZATION_BBINIT_LINK))
endif # ifneq ...
endif # ifdef PTXCONF_KBUS_PARAMETRIZATION_STARTSCRIPT
endif # ifdef PTXCONF_INITMETHOD_BBINIT

endif

	@$(call install_finish, kbus_parametrization)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/kbus_parametrization.clean:
	@$(call targetinfo)
	@if [ -d $(KBUS_PARAMETRIZATION_DIR) ]; then \
		$(KBUS_PARAMETRIZATION_MAKE_ENV) $(KBUS_PARAMETRIZATION_PATH) $(MAKE) $(MFLAGS) -C $(KBUS_PARAMETRIZATION_DIR) clean; \
	fi

# Check if source code base (artifactory/git) changed, and remove the past used source code. Get the new one in the 
# $(STATEDIR)/kbus_parametrization.extract step. This is done by the target $(PTXDIST_WORKSPACE)/wago_intern/$(KBUS_PARAMETRIZATION)
# The source is not deleted in case that the source code base do not changed. In this case the artefaces only are cleaned.
# KBUS_PARAMETRIZATION_URL is set if artifactory version is used, otherwise it is the git based version. 
# The .git dir exist in git based verion, if not exist a artefactory based version is on the disk.

	@if [ -n "$(KBUS_PARAMETRIZATION_URL)" ]; then \
	  if [ -d $(KBUS_PARAMETRIZATION_SRC_DIR)/.git ]; then \
	    rm -rf $(KBUS_PARAMETRIZATION_SRC_DIR) && \
	    echo switsh to artifactory version; \
	  fi; \
	else \
	  if [[ ! -d $(KBUS_PARAMETRIZATION_SRC_DIR)/.git ]]; then \
	    rm -rf $(KBUS_PARAMETRIZATION_SRC_DIR) && \
	    echo "switsh to git version"; \
	  fi; \
	fi

	@$(call clean_pkg, KBUS_PARAMETRIZATION)
	@rm -rf $(KBUS_PARAMETRIZATION_BUILDROOT_DIR)

# vim: syntax=make
