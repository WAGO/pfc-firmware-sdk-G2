# -*-makefile-*-
#
# Copyright (C) 2016 by <elrest>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_WRITE_PMIC_CONFIG) += write_pmic_config

#
# Paths and names
#
WRITE_PMIC_CONFIG_VERSION	:= 1
WRITE_PMIC_CONFIG_MD5		:=
WRITE_PMIC_CONFIG			:= write_pmic_config
WRITE_PMIC_CONFIG_URL		:= file://$(PTXDIST_WORKSPACE)/wago_intern/tools/TP600-Produktion/$(WRITE_PMIC_CONFIG)-$(WRITE_PMIC_CONFIG_VERSION)
WRITE_PMIC_CONFIG_DIR		:= $(BUILDDIR)/$(WRITE_PMIC_CONFIG)
WRITE_PMIC_CONFIG_BUILD_OOT	:= YES
WRITE_PMIC_CONFIG_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

#$(WRITE_PMIC_CONFIG_SOURCE):
#	@$(call targetinfo)
#	@$(call get, WRITE_PMIC_CONFIG)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#WRITE_PMIC_CONFIG_CONF_ENV	:= $(CROSS_ENV)

#
# qmake
#
WRITE_PMIC_CONFIG_PATH		:= PATH=$(PTXDIST_SYSROOT_CROSS)/bin/qt5:$(CROSS_PATH)
WRITE_PMIC_CONFIG_CONF_TOOL	:= qmake
WRITE_PMIC_CONFIG_CONF_OPT	:= $(CROSS_QMAKE_OPT) PREFIX=/usr

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/write_pmic_config.targetinstall:
	@$(call targetinfo)

	@$(call install_init, write_pmic_config)
	@$(call install_fixup, write_pmic_config, PRIORITY, optional)
	@$(call install_fixup, write_pmic_config, SECTION, base)
	@$(call install_fixup, write_pmic_config, AUTHOR, "<elrest>")
	@$(call install_fixup, write_pmic_config, DESCRIPTION, missing)

	@for i in $(shell cd $(WRITE_PMIC_CONFIG_PKGDIR) && find bin sbin usr/bin usr/sbin -type f); do \
		$(call install_copy, write_pmic_config, 0, 0, 0755, -, /$$i); \
	done

	@$(call install_finish, write_pmic_config)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

#$(STATEDIR)/write_pmic_config.clean:
#	@$(call targetinfo)
#	@$(call clean_pkg, WRITE_PMIC_CONFIG)

# vim: syntax=make
