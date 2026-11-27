# -*-makefile-*-
#
# Copyright (C) 2024 by WAGO GmbH & Co. KG
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_FAPOLICYD) += fapolicyd

#
# Paths and names
#
FAPOLICYD_VERSION	:= 1.3.3
FAPOLICYD_MD5		:= c6c719269267d46e36beb543e46d901a
FAPOLICYD		:= fapolicyd-$(FAPOLICYD_VERSION)
FAPOLICYD_SUFFIX	:= tar.gz
FAPOLICYD_URL		:= https://github.com/linux-application-whitelisting/fapolicyd/archive/refs/tags/v$(FAPOLICYD_VERSION).$(FAPOLICYD_SUFFIX)
FAPOLICYD_SOURCE	:= $(SRCDIR)/$(FAPOLICYD).$(FAPOLICYD_SUFFIX)
FAPOLICYD_DIR		:= $(BUILDDIR)/$(FAPOLICYD)
FAPOLICYD_LICENSE	:= GPL-3.0

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

#$(FAPOLICYD_SOURCE):
#	@$(call targetinfo)
#	@$(call get, FAPOLICYD)

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

#$(STATEDIR)/fapolicyd.extract: $(STATEDIR)/autogen-tools
#	@$(call targetinfo)
#	@$(call clean, $(FAPOLICYD_DIR))
#	@$(call extract, FAPOLICYD)
#	@$(call patchin, FAPOLICYD)
#	@cd $(FAPOLICYD_DIR) && (autoreconf --install --force)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#FAPOLICYD_CONF_ENV	:= $(CROSS_ENV)

#
# autoconf
#
FAPOLICYD_CONF_TOOL	:= autoconf
FAPOLICYD_CONF_OPT	:=  \
	$(CROSS_AUTOCONF_USR) \
	--with-sysroot=$(PTXCONF_SYSROOT_TARGET) \
	--libdir=/usr/lib \
	--build=$(GNU_HOST) \
	--host=$(PTXCONF_GNU_TARGET) \
	--with-asan=no \
	--with-rpm=no \
	--with-deb=no

ifdef PTXCONF_KERNEL_HEADER
FAPOLICYD_CPPFLAGS := \
        -isystem $(KERNEL_HEADERS_INCLUDE_DIR)
endif

#$(STATEDIR)/fapolicyd.prepare:
#	@$(call targetinfo)
#	cd $(FAPOLICYD_DIR) && $(FAPOLICYD_CONF_ENV) autoreconf --install --force
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/fapolicyd.compile:
#	@$(call targetinfo)
#	@$(call world/compile, FAPOLICYD)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/fapolicyd.install:
#	@$(call targetinfo)
#	@$(call world/install, FAPOLICYD)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/fapolicyd.targetinstall:
	@$(call targetinfo)

	@$(call install_init, fapolicyd)
	@$(call install_fixup, fapolicyd,PRIORITY,optional)
	@$(call install_fixup, fapolicyd,SECTION,base)
	@$(call install_fixup, fapolicyd,AUTHOR,"WAGO GmbH \& Co. KG")
	@$(call install_fixup, fapolicyd,DESCRIPTION,missing)

#	#
#	# /etc/fapolicyd
#	#
	@$(call install_copy, fapolicyd, 0, 0, 0700, /etc/fapolicyd)
	@$(call install_copy, fapolicyd, 0, 0, 0700, /etc/fapolicyd/rules.d)
	@$(call install_copy, fapolicyd, 0, 0, 0700, /etc/fapolicyd/trust.d)

	@$(call install_alternative, fapolicyd, 0, 0, 0600, /etc/fapolicyd/fapolicyd.conf)
	@$(call install_alternative, fapolicyd, 0, 0, 0600, /etc/fapolicyd/fapolicyd.trust)
	@$(call install_alternative, fapolicyd, 0, 0, 0600, /etc/fapolicyd/fapolicyd-filter.conf)

#	#
#	# /usr/share/fapolicyd
#	#
	@$(call install_copy, fapolicyd, 0, 0, 0700, /usr/share/fapolicyd)
	@$(call install_alternative, fapolicyd, 0, 0, 0600, /usr/share/fapolicyd/fapolicyd-magic.mgc)

#	#
#	# /usr/lib/tmpfiles.d/
#	#
ifdef PTXCONF_INITMETHOD_SYSTEMD
	@$(call install_copy, fapolicyd, 0, 0, 0600, $(FAPOLICYD_DIR)/init/fapolicyd-tmpfiles.conf, /usr/lib/tmpfiles.d/fapolicyd.conf)
endif

#	#
#	# /usr/sbin/
#	#
	@$(call install_copy, fapolicyd, 0, 0, 0755, -, /usr/sbin/fapolicyd-cli)
	@$(call install_copy, fapolicyd, 0, 0, 0755, -, /usr/sbin/fapolicyd)
	@$(call install_copy, fapolicyd, 0, 0, 0755, -, /usr/sbin/fagenrules)

#	#
#	# /var/lib/fapolicyd
#	#
	@$(call install_copy, fapolicyd, 0, 0, 0700, /var/lib/fapolicyd)

ifdef PTXCONF_INITMETHOD_BBINIT
ifdef PTXCONF_FAPOLICYD_STARTSCRIPT
	@$(call install_alternative, fapolicyd, 0, 0, 0755, /etc/init.d/fapolicyd)

ifneq ($(call remove_quotes, $(PTXCONF_FAPOLICY_STARTSCRIPT_BBINIT_LINK)),)
	@$(call install_link, fapolicyd, \
		/etc/init.d/fapolicyd, /etc/rc.d/$(PTXCONF_FAPOLICYD_STARTSCRIPT_BBINIT_LINK))
endif
endif # PTXCONF_FAPOLICYD_STARTSCRIPT
endif # PTXCONF_INITMETHOD_BBINIT

	@$(call install_finish, fapolicyd)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

#$(STATEDIR)/fapolicyd.clean:
#	@$(call targetinfo)
#	@$(call clean_pkg, FAPOLICYD)

# vim: syntax=make
