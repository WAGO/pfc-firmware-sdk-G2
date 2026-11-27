# -*-makefile-*-
#
# Copyright (C) 2015 by <elrest>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_START_PROD_TEST) += start_prod_test

#
# Paths and names
#
ifdef PTXCONF_START_PROD_TEST_TRUNK
START_PROD_TEST_VERSION	:= trunk
else
START_PROD_TEST_VERSION	:= 1
START_PROD_TEST_MD5		:=
endif
START_PROD_TEST		:= start_prod_test-$(START_PROD_TEST_VERSION)
START_PROD_TEST_URL		:= file://$(PTXDIST_WORKSPACE)/wago_intern/tools/TP600-Produktion/$(START_PROD_TEST)
START_PROD_TEST_DIR		:= $(BUILDDIR)/$(START_PROD_TEST)
START_PROD_TEST_BUILD_OOT	:= YES
START_PROD_TEST_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

#$(START_PROD_TEST_SOURCE):
#	@$(call targetinfo)
#	@$(call get, START_PROD_TEST)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#START_PROD_TEST_CONF_ENV	:= $(CROSS_ENV)

#
# qmake
#
START_PROD_TEST_PATH			:= PATH=$(PTXDIST_SYSROOT_CROSS)/bin/qt5:$(CROSS_PATH)
START_PROD_TEST_CONF_TOOL	:= qmake
START_PROD_TEST_CONF_OPT	:= $(CROSS_QMAKE_OPT) PREFIX=/usr

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/start_prod_test.targetinstall:
	@$(call targetinfo)

	@$(call install_init, start_prod_test)
	@$(call install_fixup, start_prod_test, PRIORITY, optional)
	@$(call install_fixup, start_prod_test, SECTION, base)
	@$(call install_fixup, start_prod_test, AUTHOR, "<elrest>")
	@$(call install_fixup, start_prod_test, DESCRIPTION, missing)

#	#
#	# example code:; copy all binaries
#	#

	@for i in $(shell cd $(START_PROD_TEST_PKGDIR) && find bin sbin usr/bin usr/sbin -type f); do \
		$(call install_copy, start_prod_test, 0, 0, 0755, -, /$$i); \
	done

#	#
#	# FIXME: add all necessary things here
#	#

	@$(call install_finish, start_prod_test)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

#$(STATEDIR)/start_prod_test.clean:
#	@$(call targetinfo)
#	@$(call clean_pkg, START_PROD_TEST)

# vim: syntax=make
