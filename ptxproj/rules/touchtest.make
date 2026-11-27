# -*-makefile-*-
#
# Copyright (C) 2014 by <elrest>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_TOUCHTEST) += touchtest

#
# Paths and names
#
TOUCHTEST_VERSION	:= 1
TOUCHTEST_MD5		:=
TOUCHTEST		:= touchtest
TOUCHTEST_URL		:= file://$(PTXDIST_WORKSPACE)/wago_intern/tools/TP600-Produktion/$(TOUCHTEST)
TOUCHTEST_DIR		:= $(BUILDDIR)/$(TOUCHTEST)
TOUCHTEST_BUILD_OOT	:= YES
TOUCHTEST_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#TOUCHTEST_CONF_ENV	:= $(CROSS_ENV)

#
# qmake
#
TOUCHTEST_PATH		:= PATH=$(PTXDIST_SYSROOT_CROSS)/bin/qt5:$(PTXDIST_SYSROOT_CROSS)/bin/qt6:$(CROSS_PATH)
TOUCHTEST_CONF_TOOL	:= qmake
TOUCHTEST_CONF_OPT	:= $(CROSS_QMAKE_OPT) PREFIX=/usr

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/touchtest.targetinstall:
	@$(call targetinfo)

	@$(call install_init, touchtest)
	@$(call install_fixup, touchtest, PRIORITY, optional)
	@$(call install_fixup, touchtest, SECTION, base)
	@$(call install_fixup, touchtest, AUTHOR, "<elrest>")
	@$(call install_fixup, touchtest, DESCRIPTION, missing)

	@for i in $(shell cd $(TOUCHTEST_PKGDIR) && find bin sbin usr/bin usr/sbin -type f); do \
		$(call install_copy, touchtest, 0, 0, 0755, -, /$$i); \
	done

	@$(call install_finish, touchtest)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

#$(STATEDIR)/touchtest.clean:
#	@$(call targetinfo)
#	@$(call clean_pkg, TOUCHTEST)

# vim: syntax=make
