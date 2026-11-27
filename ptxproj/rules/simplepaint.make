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
PACKAGES-$(PTXCONF_SIMPLEPAINT) += simplepaint

#
# Paths and names
#
SIMPLEPAINT_VERSION	:= 1
SIMPLEPAINT_MD5		:=
SIMPLEPAINT		:= simplepaint
SIMPLEPAINT_URL		:= file://$(PTXDIST_WORKSPACE)/wago_intern/tools/TP600-Produktion/$(SIMPLEPAINT)
SIMPLEPAINT_DIR		:= $(BUILDDIR)/$(SIMPLEPAINT)
SIMPLEPAINT_BUILD_OOT	:= YES
SIMPLEPAINT_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#
# qmake
#
SIMPLEPAINT_PATH		:= PATH=$(PTXDIST_SYSROOT_CROSS)/bin/qt5:$(PTXDIST_SYSROOT_CROSS)/bin/qt6:$(CROSS_PATH)
SIMPLEPAINT_CONF_TOOL	:= qmake
SIMPLEPAINT_CONF_OPT	:= $(CROSS_QMAKE_OPT) PREFIX=/usr

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/simplepaint.targetinstall:
	@$(call targetinfo)

	@$(call install_init, simplepaint)
	@$(call install_fixup, simplepaint, PRIORITY, optional)
	@$(call install_fixup, simplepaint, SECTION, base)
	@$(call install_fixup, simplepaint, AUTHOR, "<elrest>")
	@$(call install_fixup, simplepaint, DESCRIPTION, missing)

	@for i in $(shell cd $(SIMPLEPAINT_PKGDIR) && find bin sbin usr/bin usr/sbin -type f); do \
		$(call install_copy, simplepaint, 0, 0, 0755, -, /$$i); \
	done

	@$(call install_finish, simplepaint)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

#$(STATEDIR)/simplepaint.clean:
#	@$(call targetinfo)
#	@$(call clean_pkg, SIMPLEPAINT)

# vim: syntax=make
