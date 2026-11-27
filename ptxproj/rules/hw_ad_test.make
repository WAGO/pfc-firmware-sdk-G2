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
PACKAGES-$(PTXCONF_HW_AD_TEST) += hw_ad_test

#
# Paths and names
#
HW_AD_TEST_VERSION	:= 1
HW_AD_TEST_MD5		:=
HW_AD_TEST		:= hw_ad_test
HW_AD_TEST_URL		:= file://$(PTXDIST_WORKSPACE)/wago_intern/tools/TP600-Produktion/$(HW_AD_TEST)
HW_AD_TEST_DIR		:= $(BUILDDIR)/$(HW_AD_TEST)
HW_AD_TEST_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

#$(STATEDIR)/hw_ad_test.extract:
#	@$(call targetinfo)
#	@$(call clean, $(HW_AD_TEST_DIR))
#	@$(call extract, HW_AD_TEST)
#	@$(call patchin, HW_AD_TEST)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#HW_AD_TEST_PATH	:= PATH=$(CROSS_PATH)
HW_AD_TEST_CONF_TOOL	:= NO
HW_AD_TEST_MAKE_ENV	:= $(CROSS_ENV)

#$(STATEDIR)/hw_ad_test.prepare:
#	@$(call targetinfo)
#	@$(call world/prepare, HW_AD_TEST)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/hw_ad_test.compile:
#	@$(call targetinfo)
#	@$(call world/compile, HW_AD_TEST)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/hw_ad_test.install:
#	@$(call targetinfo)
#	@$(call world/install, HW_AD_TEST)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/hw_ad_test.targetinstall:
	@$(call targetinfo)

	@$(call install_init, hw_ad_test)
	@$(call install_fixup, hw_ad_test,PRIORITY,optional)
	@$(call install_fixup, hw_ad_test,SECTION,base)
	@$(call install_fixup, hw_ad_test,AUTHOR,"<elrest>")
	@$(call install_fixup, hw_ad_test,DESCRIPTION,missing)

#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_copy, hw_ad_test, 0, 0, 0755, $(HW_AD_TEST_DIR)/hw_ad_test, /usr/bin/hw_ad_test)

	@$(call install_finish, hw_ad_test)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/hw_ad_test.clean:
	@$(call targetinfo)
	@-cd $(HW_AD_TEST_DIR) && \
		$(HW_AD_TEST_MAKE_ENV) $(HW_AD_TEST_PATH) $(MAKE) clean
	@$(call clean_pkg, HW_AD_TEST)

# vim: syntax=make
