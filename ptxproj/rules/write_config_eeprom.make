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
PACKAGES-$(PTXCONF_WRITE_CONFIG_EEPROM) += write_config_eeprom

#
# Paths and names
#
WRITE_CONFIG_EEPROM_VERSION	:= 1
WRITE_CONFIG_EEPROM_MD5		:=
WRITE_CONFIG_EEPROM		:= write_config_eeprom
WRITE_CONFIG_EEPROM_URL		:= file://$(PTXDIST_WORKSPACE)/wago_intern/tools/TP600-Produktion/$(WRITE_CONFIG_EEPROM)
WRITE_CONFIG_EEPROM_DIR		:= $(BUILDDIR)/$(WRITE_CONFIG_EEPROM)
WRITE_CONFIG_EEPROM_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

#$(STATEDIR)/write_config_eeprom.extract:
#	@$(call targetinfo)
#	@$(call clean, $(WRITE_CONFIG_EEPROM_DIR))
#	@$(call extract, WRITE_CONFIG_EEPROM)
#	@$(call patchin, WRITE_CONFIG_EEPROM)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#WRITE_CONFIG_EEPROM_PATH	:= PATH=$(CROSS_PATH)
WRITE_CONFIG_EEPROM_CONF_TOOL	:= NO
WRITE_CONFIG_EEPROM_MAKE_ENV	:= $(CROSS_ENV)

#$(STATEDIR)/write_config_eeprom.prepare:
#	@$(call targetinfo)
#	@$(call world/prepare, WRITE_CONFIG_EEPROM)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/write_config_eeprom.compile:
#	@$(call targetinfo)
#	@$(call world/compile, WRITE_CONFIG_EEPROM)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/write_config_eeprom.install:
#	@$(call targetinfo)
#	@$(call world/install, WRITE_CONFIG_EEPROM)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/write_config_eeprom.targetinstall:
	@$(call targetinfo)

	@$(call install_init, write_config_eeprom)
	@$(call install_fixup, write_config_eeprom,PRIORITY,optional)
	@$(call install_fixup, write_config_eeprom,SECTION,base)
	@$(call install_fixup, write_config_eeprom,AUTHOR,"<elrest>")
	@$(call install_fixup, write_config_eeprom,DESCRIPTION,missing)

#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_copy, write_config_eeprom, 0, 0, 0755, $(WRITE_CONFIG_EEPROM_DIR)/write_config_eeprom, /usr/bin/write_config_eeprom)

	@$(call install_finish, write_config_eeprom)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/write_config_eeprom.clean:
	@$(call targetinfo)
	@-cd $(WRITE_CONFIG_EEPROM_DIR) && \
		$(WRITE_CONFIG_EEPROM_MAKE_ENV) $(WRITE_CONFIG_EEPROM_PATH) $(MAKE) clean
	@$(call clean_pkg, WRITE_CONFIG_EEPROM)

# vim: syntax=make
