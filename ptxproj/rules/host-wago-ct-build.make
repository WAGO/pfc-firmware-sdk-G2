# -*-makefile-*-
#
# Copyright (C) 2014 by <AGa>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
HOST_PACKAGES-$(PTXCONF_HOST_CT_BUILD) += host-ct-build

#
# Paths and names
#
HOST_CT_BUILD_LICENSE := MPL-2.0
HOST_CT_BUILD         := ct-build
HOST_CT_BUILD_DIR     := $(HOST_BUILDDIR)/$(HOST_CT_BUILD)

ifdef PTXCONF_HOST_CT_BUILD_DEV
HOST_CT_BUILD_URL     := file://local_src/ct-build
HOST_CT_BUILD_GIT_URL := git@svgithub01001.wago.local:BU-Automation/buildsystems-ct-build.git
else
HOST_CT_BUILD_VERSION := 1.21.1
HOST_CT_BUILD_SUFFIX  := tar.xz
HOST_CT_BUILD_MD5     := 7a5aeeecc26d44a4f1ff17a1478a69a1
HOST_CT_BUILD_URL     := https://svsv01003.wago.local/wago-ptxdist-src/$(HOST_CT_BUILD)-$(HOST_CT_BUILD_VERSION).$(HOST_CT_BUILD_SUFFIX)
HOST_CT_BUILD_SOURCE  := $(SRCDIR)/$(HOST_CT_BUILD)-$(HOST_CT_BUILD_VERSION).$(HOST_CT_BUILD_SUFFIX)
endif


# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

ifdef PTXCONF_HOST_CT_BUILD_DEV

$(PTXDIST_WORKSPACE)/local_src/${HOST_CT_BUILD}:
	@if ! ( \
	  cd "$(PTXDIST_WORKSPACE)/local_src" \
	  && git clone $(HOST_CT_BUILD_GIT_URL) ${HOST_CT_BUILD} \
	) \
	then \
	  printf "\nError cloning from ${HOST_CT_BUILD_GIT_URL}.\nRemoving ${PTXDIST_WORKSPACE}/local_src/${HOST_CT_BUILD}.\n\n"; \
	  rm -fr "$(PTXDIST_WORKSPACE)/local_src/${HOST_CT_BUILD}"; \
	fi

$(STATEDIR)/host-ct-build.get: | $(PTXDIST_WORKSPACE)/local_src/${HOST_CT_BUILD}
	@$(call targetinfo)
	@if [ -d "$(firstword $|)" ]; then \
	  cd "$(firstword $|)" \
	  && (git fetch --all --quiet || true) \
	  && git checkout ${PTXCONF_HOST_CT_BUILD_GIT_CHECKOUT_REF} \
	  && echo "INFO: packaging $$(git describe --tags) from GIT." \
	    ; \
	fi
	@$(call touch)

else

$(HOST_CT_BUILD_SOURCE):
	@$(call targetinfo)
	@$(call get, HOST_CT_BUILD)

endif

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

ifndef PTXCONF_HOST_CT_BUILD_DEV

$(STATEDIR)/host-ct-build.extract:
	@$(call targetinfo)
	@$(call clean, $(HOST_CT_BUILD_DIR))
	@$(call extract, HOST_CT_BUILD)
# In-project patching of ct-build is discouraged in favour of change requests
# aimed at the maintainers (Team DevTools) 
	@$(call patchin, HOST_CT_BUILD)
	@$(call touch)

endif

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

$(STATEDIR)/host-ct-build.prepare:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/host-ct-build.compile:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

HOST_CT_BUILD_INSTALL_DIR=$(PTXDIST_SYSROOT_HOST)/lib/ct-build

$(STATEDIR)/host-ct-build.install: $(STATEDIR)/glibc.targetinstall $(STATEDIR)/gcclibs.targetinstall $(STATEDIR)/usr-rootfs.targetinstall
	@$(call targetinfo)
	@mkdir -p $(HOST_CT_BUILD_INSTALL_DIR)
	@cp -rf $(HOST_CT_BUILD_DIR)/* $(HOST_CT_BUILD_INSTALL_DIR)
	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/host-ct-build.clean:
	@$(call targetinfo)
	@$(call clean_pkg, HOST_CT_BUILD)
	@rm -rf $(HOST_CT_BUILD_INSTALL_DIR)

# vim: syntax=make
