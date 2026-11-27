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
PACKAGES-$(PTXCONF_PP_HELLO) += pp_hello

#
# Paths and names
#
PP_HELLO_VERSION        := 0.1.2
PP_HELLO_MD5            :=
PP_HELLO                := pp_hello
PP_HELLO_BUILDCONFIG    := Release
PP_HELLO_SRC_DIR        := $(PTXDIST_WORKSPACE)/wago_intern/$(PP_HELLO)
PP_HELLO_BUILDROOT_DIR  := $(BUILDDIR)/$(PP_HELLO)
PP_HELLO_DIR            := $(PP_HELLO_BUILDROOT_DIR)/src
PP_HELLO_BUILD_DIR      := $(PP_HELLO_BUILDROOT_DIR)/bin/$(PP_HELLO_BUILDCONFIG)
PP_HELLO_LICENSE        := WAGO
PP_HELLO_CONF_TOOL      := NO
PP_HELLO_MAKE_ENV       := $(CROSS_ENV) \
BUILDCONFIG=$(PP_HELLO_BUILDCONFIG) \
BIN_DIR=$(PP_HELLO_BUILD_DIR) \
SCRIPT_DIR=$(PTXDIST_SYSROOT_HOST)/lib/ct-build

PP_HELLO_PACKAGE_NAME             := $(PP_HELLO)_$(PP_HELLO_VERSION)_$(PTXDIST_IPKG_ARCH_STRING)
PP_HELLO_PLATFORMCONFIGPACKAGEDIR := $(PTXDIST_PLATFORMCONFIGDIR)/packages

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------


$(STATEDIR)/pp_hello.extract: 
	@$(call targetinfo)
	@mkdir -p $(PP_HELLO_BUILDROOT_DIR)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@if [ ! -L $(PP_HELLO_DIR) ]; then \
	  ln -s $(PP_HELLO_SRC_DIR) $(PP_HELLO_DIR); \
	fi
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

$(STATEDIR)/pp_hello.prepare:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@$(call world/prepare, PP_HELLO)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/pp_hello.compile:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	@$(call world/compile, PP_HELLO)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/pp_hello.install:
	@$(call targetinfo)
ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
# BSP mode: install by extracting tgz file
	@mkdir -p $(PP_HELLO_PKGDIR) && \
	  tar xvzf $(PP_HELLO_PLATFORMCONFIGPACKAGEDIR)/$(PP_HELLO_PACKAGE_NAME).tgz -C $(PP_HELLO_PKGDIR)
else
# normal mode, call "make install"

	@$(call world/install, PP_HELLO)

ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_RELEASE
# save install directory to tgz for BSP mode
	@mkdir -p $(PP_HELLO_PLATFORMCONFIGPACKAGEDIR)
	@cd $(PP_HELLO_PKGDIR) && tar cvzf $(PP_HELLO_PLATFORMCONFIGPACKAGEDIR)/$(PP_HELLO_PACKAGE_NAME).tgz *
endif
endif

	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/pp_hello.targetinstall:
	@$(call targetinfo)

	@$(call install_init, pp_hello)
	@$(call install_fixup, pp_hello,PRIORITY,optional)
	@$(call install_fixup, pp_hello,SECTION,base)
	@$(call install_fixup, pp_hello,AUTHOR,"WAGO GmbH \& Co. KG")
	@$(call install_fixup, pp_hello,DESCRIPTION,missing)


	@$(call install_copy, pp_hello, 0, 0, 0755, -, /usr/sbin/pp_hello)
	@$(call install_copy, pp_hello, 0, 0, 0755, -, /etc/init.d/pp_hello)

	@$(call install_finish, pp_hello)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/pp_hello.clean:
	@$(call targetinfo)
	@if [ -d $(PP_HELLO_DIR) ]; then \
		$(PP_HELLO_MAKE_ENV) $(PP_HELLO_PATH) $(MAKE) $(MFLAGS) -C $(PP_HELLO_DIR) clean; \
	fi
	@$(call clean_pkg, PP_HELLO)
	@rm -rf $(PP_HELLO_BUILDROOT_DIR)

# vim: syntax=make
