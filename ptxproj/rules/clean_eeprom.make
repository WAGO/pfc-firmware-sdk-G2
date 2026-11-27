# -*-makefile-*-
#
# Copyright (C) 2019 by <RG>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_CLEAN_EEPROM) += clean_eeprom

#
# Paths and names
#
CLEAN_EEPROM_VERSION	:= 1.0
CLEAN_EEPROM_MD5		:=
CLEAN_EEPROM			:= clean_eeprom-$(CLEAN_EEPROM_VERSION)
CLEAN_EEPROM_URL		:= file://$(PTXDIST_WORKSPACE)/wago_intern/tools/TP600-Produktion/clean_eeprom
CLEAN_EEPROM_DIR		:= $(BUILDDIR)/$(CLEAN_EEPROM)
CLEAN_EEPROM_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

#$(STATEDIR)/clean_eeprom.extract:
#	@$(call targetinfo)
#	@$(call clean, $(CLEAN_EEPROM_DIR))
#	@$(call extract, CLEAN_EEPROM)
#	@$(call patchin, CLEAN_EEPROM)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#CLEAN_EEPROM_PATH	:= PATH=$(CROSS_PATH)
CLEAN_EEPROM_CONF_TOOL	:= NO
CLEAN_EEPROM_MAKE_ENV	:= $(CROSS_ENV)

#$(STATEDIR)/clean_eeprom.prepare:
#	@$(call targetinfo)
#	@$(call world/prepare, CLEAN_EEPROM)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/clean_eeprom.compile:
#	@$(call targetinfo)
#	@$(call world/compile, CLEAN_EEPROM)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/clean_eeprom.install:
#	@$(call targetinfo)
#	@$(call world/install, CLEAN_EEPROM)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/clean_eeprom.targetinstall:
	@$(call targetinfo)

	@$(call install_init, clean_eeprom)
	@$(call install_fixup, clean_eeprom,PRIORITY,optional)
	@$(call install_fixup, clean_eeprom,SECTION,base)
	@$(call install_fixup, clean_eeprom,AUTHOR,"<RG>")
	@$(call install_fixup, clean_eeprom,DESCRIPTION,missing)

#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_copy, clean_eeprom, 0, 0, 0755, $(CLEAN_EEPROM_DIR)/clean_eeprom, /usr/bin/clean_eeprom)

	@$(call install_finish, clean_eeprom)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/clean_eeprom.clean:
	@$(call targetinfo)
	@-cd $(CLEAN_EEPROM_DIR) && \
		$(CLEAN_EEPROM_ENV) $(CLEAN_EEPROM_PATH) $(MAKE) clean
	@$(call clean_pkg, CLEAN_EEPROM)

# vim: syntax=make
