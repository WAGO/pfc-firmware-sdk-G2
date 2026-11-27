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
PACKAGES-$(PTXCONF_HW_UDP_TEST) += hw_udp_test

#
# Paths and names
#
ifdef PTXCONF_HW_UDP_TEST_TRUNK
HW_UDP_TEST_VERSION	:= trunk
else
HW_UDP_TEST_VERSION	:= 1
HW_UDP_TEST_MD5		:=
endif
HW_UDP_TEST		:= hw_udp_test
HW_UDP_TEST_URL		:= file://$(PTXDIST_WORKSPACE)/wago_intern/tools/TP600-Produktion/$(HW_UDP_TEST)
HW_UDP_TEST_DIR		:= $(BUILDDIR)/$(HW_UDP_TEST)
HW_UDP_TEST_BUILD_OOT	:= YES
HW_UDP_TEST_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

#$(HW_UDP_TEST_SOURCE):
#	@$(call targetinfo)
#	@$(call get, HW_UDP_TEST)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#HW_UDP_TEST_CONF_ENV	:= $(CROSS_ENV)

#
# qmake
#
HW_UDP_TEST_PATH			:= PATH=$(PTXDIST_SYSROOT_CROSS)/bin/qt5:$(CROSS_PATH)
HW_UDP_TEST_CONF_TOOL	:= qmake
HW_UDP_TEST_CONF_OPT	:= $(CROSS_QMAKE_OPT) PREFIX=/usr

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/hw_udp_test.targetinstall:
	@$(call targetinfo)

	@$(call install_init, hw_udp_test)
	@$(call install_fixup, hw_udp_test, PRIORITY, optional)
	@$(call install_fixup, hw_udp_test, SECTION, base)
	@$(call install_fixup, hw_udp_test, AUTHOR, "<elrest>")
	@$(call install_fixup, hw_udp_test, DESCRIPTION, missing)

#	#
#	# example code:; copy all binaries
#	#

	@for i in $(shell cd $(HW_UDP_TEST_PKGDIR) && find bin sbin usr/bin usr/sbin -type f); do \
		$(call install_copy, hw_udp_test, 0, 0, 0755, -, /$$i); \
	done

#	#
#	# FIXME: add all necessary things here
#	#

	@$(call install_finish, hw_udp_test)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

#$(STATEDIR)/hw_udp_test.clean:
#	@$(call targetinfo)
#	@$(call clean_pkg, HW_UDP_TEST)

# vim: syntax=make
