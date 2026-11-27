# -*-makefile-*-
#
# Copyright (C) 2013 by Heinrich Toews <heinrich.toews@wago.com>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_PFC200_TEST_KSZ8863) += pfc200-test-ksz8863

#
# Paths and names
#
ifdef PTXCONF_PFC200_TEST_KSZ8863_TRUNK
PFC200_TEST_KSZ8863_VERSION	:= trunk
PFC200_TEST_KSZ8863		:= pfc200-test-ksz8863-$(PFC200_TEST_KSZ8863_VERSION)
PFC200_TEST_KSZ8863_URL		:= file://$(PTXDIST_WORKSPACE)/local_src/$(PFC200_TEST_KSZ8863)
else
PFC200_TEST_KSZ8863_VERSION	:= 0.0.1
PFC200_TEST_KSZ8863		:= pfc200-test-ksz8863-$(PFC200_TEST_KSZ8863_VERSION)
PFC200_TEST_KSZ8863_URL		:= /
endif
PFC200_TEST_KSZ8863_SUFFIX   	:= tar.gz
PFC200_TEST_KSZ8863_SOURCE	:= $(SRCDIR)/$(PFC200_TEST_KSZ8863).$(PFC200_TEST_KSZ8863_SUFFIX)
PFC200_TEST_KSZ8863_DIR		:= $(BUILDDIR)/$(PFC200_TEST_KSZ8863)
PFC200_TEST_KSZ8863_BUILD_OOT	:= YES
PFC200_TEST_KSZ8863_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

ifdef PTXCONF_PFC200_TEST_KSZ8863_TRUNK
$(STATEDIR)/pfc200-test-ksz8863.extract: $(STATEDIR)/autogen-tools
endif

$(STATEDIR)/pfc200-test-ksz8863.extract:
	@$(call targetinfo)
	@$(call clean, $(PFC200_TEST_KSZ8863_DIR))
	@$(call extract, PFC200_TEST_KSZ8863)
ifdef PTXCONF_PFC200_TEST_KSZ8863_TRUNK
	cd $(PFC200_TEST_KSZ8863_DIR) && sh autogen.sh
else
	cd $(PFC200_TEST_KSZ8863_DIR) && [ -f configure ] || sh autogen.sh
endif
	@$(call patchin, PFC200_TEST_KSZ8863)
	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/pfc200-test-ksz8863.targetinstall:
	@$(call targetinfo)

	@$(call install_init, pfc200-test-ksz8863)
	@$(call install_fixup, pfc200-test-ksz8863, PRIORITY, optional)
	@$(call install_fixup, pfc200-test-ksz8863, SECTION, base)
	@$(call install_fixup, pfc200-test-ksz8863, AUTHOR, "Heinrich Toews <heinrich.toews@wago.com>")
	@$(call install_fixup, pfc200-test-ksz8863, DESCRIPTION, missing)

	@$(call install_copy, pfc200-test-ksz8863, 0, 0, 0755, -, /usr/bin/pfc200_test_ksz8863)

	@$(call install_finish, pfc200-test-ksz8863)
	@$(call touch)

# vim: syntax=make
