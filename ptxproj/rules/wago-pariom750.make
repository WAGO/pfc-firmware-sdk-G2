#######################################################################################################################
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.
#
# This file is part of project parameter-service (PTXdist package wago-pariom750).
#
# Copyright (c) 2022 WAGO GmbH & Co. KG
#
# Contributors:
#   BS:  WAGO GmbH & Co. KG
#   PEn: WAGO GmbH & Co. KG
#######################################################################################################################
#
# For further information about the PTXdist project and license conditions
# see the PTXdist README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_WAGO_PARIOM750) += wago-pariom750


WAGO_PARIOM750_VERSION        := 0.0.1-400
WAGO_PARIOM750                := wago-pariom750-$(WAGO_PARIOM750_VERSION)
WAGO_PARIOM750_DIR            := $(BUILDDIR)/$(WAGO_PARIOM750)
WAGO_PARIOM750_URL            := $(call jfrog_template_to_url, WAGO_PARIOM750)
WAGO_PARIOM750_SUFFIX         := $(suffix $(WAGO_PARIOM750_URL))
WAGO_PARIOM750_SOURCE_BASEDIR := wago_intern/artifactory_sources
WAGO_PARIOM750_MD5_FILE       := $(WAGO_PARIOM750_SOURCE_BASEDIR)/$(WAGO_PARIOM750)$(WAGO_PARIOM750_SUFFIX).md5
WAGO_PARIOM750_ARTIFACT        = $(call jfrog_get_filename,$(WAGO_PARIOM750_URL))


WAGO_PARIOM750_BUILDCONFIG    := Release
WAGO_PARIOM750_LICENSE        := WAGO

WAGO_PARIOM750_PACKAGE_NAME   := $(WAGO_PARIOM750)_$(WAGO_PARIOM750_VERSION)_$(PTXDIST_IPKG_ARCH_STRING)
WAGO_PARIOM750_PLATFORMCONFIGPACKAGEDIR := $(PTXDIST_PLATFORMCONFIGDIR)/packages

WAGO_PARIOM750_CONF_TOOL  := cmake
WAGO_PARIOM750_CONF_OPT   := $(CROSS_CMAKE_USR) -D CMAKE_BUILD_TYPE=$(WAGO_PARIOM750_BUILDCONFIG)
WAGO_PARIOM750_MAKE_ENV   := $(CROSS_ENV)


# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------
$(STATEDIR)/wago-pariom750.get:
	@$(call targetinfo)
	echo WAGO_PARIOM750_PKGDIR $(WAGO_PARIOM750_PKGDIR)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES 
	${PTXDIST_WORKSPACE}/scripts/wago/artifactory.sh fetch \
	  '$(WAGO_PARIOM750_URL)' '$(WAGO_PARIOM750_SOURCE_BASEDIR)/$(WAGO_PARIOM750)$(WAGO_PARIOM750_SUFFIX)' '$(WAGO_PARIOM750_MD5_FILE)'
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------
$(STATEDIR)/wago-pariom750.extract:
	@$(call targetinfo)
	@mkdir -p $(WAGO_PARIOM750_DIR)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES 
	@tar xvzf $(WAGO_PARIOM750_SOURCE_BASEDIR)/$(WAGO_PARIOM750)$(WAGO_PARIOM750_SUFFIX) -C $(WAGO_PARIOM750_DIR) --strip-components=1
	@$(call patchin, WAGO_PARIOM750)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Extract.post
# ----------------------------------------------------------------------------
ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
$(STATEDIR)/wago-pariom750.extract.post:
	@$(call targetinfo)
	@$(call touch)
endif


# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------
$(STATEDIR)/wago-pariom750.prepare:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES 
	@$(call world/prepare, WAGO_PARIOM750)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------
$(STATEDIR)/wago-pariom750.compile:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@$(call world/compile, WAGO_PARIOM750)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/wago-pariom750.install:
	@$(call targetinfo)

ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
# BSP mode: install ipk contents to packages/<project name>
	@mkdir -p $(WAGO_PARIOM750_PKGDIR) && \
	  tar xvzf $(WAGO_PARIOM750_PLATFORMCONFIGPACKAGEDIR)/$(WAGO_PARIOM750_PACKAGE_NAME).tgz -C $(WAGO_PARIOM750_PKGDIR)

else
	@$(call world/install, WAGO_PARIOM750)
ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_RELEASE
# save install directory contents for BSP
	@mkdir -p $(WAGO_PARIOM750_PLATFORMCONFIGPACKAGEDIR) && \
	  cd $(WAGO_PARIOM750_PKGDIR) && tar cvzf $(WAGO_PARIOM750_PLATFORMCONFIGPACKAGEDIR)/$(WAGO_PARIOM750_PACKAGE_NAME).tgz *

endif
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/wago-pariom750.targetinstall:
	@$(call targetinfo)

	@$(call install_init, wago-pariom750)
	@$(call install_fixup, wago-pariom750,PRIORITY,optional)
	@$(call install_fixup, wago-pariom750,SECTION,base)
	@$(call install_fixup, wago-pariom750,AUTHOR,"BS - WAGO GmbH \& Co. KG")
	@$(call install_fixup, wago-pariom750,DESCRIPTION,missing)

	@$(call install_lib, wago-pariom750, 0, 0, 0755, libpariom750)

	@$(call install_finish, wago-pariom750)

	@$(call touch)

# vim: syntax=make