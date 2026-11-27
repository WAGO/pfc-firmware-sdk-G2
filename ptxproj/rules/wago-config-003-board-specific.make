# -*-makefile-*-
#
# Copyright (C) 2012 by <Andrej.Gantvorg@wago.com>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_CT_BOARD_SPECIFIC_EXTENSIONS) += ct-board-specific-extensions

#
# Paths and names
#
CT_BOARD_SPECIFIC_EXTENSIONS_VERSION	:= 1.0.0
CT_BOARD_SPECIFIC_EXTENSIONS		:= ct-board-specific-extensions-$(CT_BOARD_SPECIFIC_EXTENSIONS_VERSION)
CT_BOARD_SPECIFIC_EXTENSIONS_SUFFIX	:=
CT_BOARD_SPECIFIC_EXTENSIONS_URL	:= /$(CT_BOARD_SPECIFIC_EXTENSIONS).$(CT_BOARD_SPECIFIC_EXTENSIONS_SUFFIX)
CT_BOARD_SPECIFIC_EXTENSIONS_SOURCE	:=
CT_BOARD_SPECIFIC_EXTENSIONS_DIR	:= $(BUILDDIR)/$(CT_BOARD_SPECIFIC_EXTENSIONS)
CT_BOARD_SPECIFIC_EXTENSIONS_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

$(CT_BOARD_SPECIFIC_EXTENSIONS_SOURCE):
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

$(STATEDIR)/ct-board-specific-extensions.extract:
	@$(call targetinfo)
	@$(call touch)

$(STATEDIR)/ct-board-specific-extensions.extract.post:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

$(STATEDIR)/ct-board-specific-extensions.prepare:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/ct-board-specific-extensions.compile:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/ct-board-specific-extensions.install:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

EXTENSION_SCRIPT_SUFFIXES := defines commons copy_data.sh copy_data_emmc_extensions.sh \
                             switch_boot_partition.sh get_inactive_system_partition.sh \
                             config_default_gateway.sh get_boot_project_location.sh \
                             sd_check_size.sh

ifdef PTXCONF_CT_BOARD_SPECIFIC_EXTENSIONS_SWITCH_EEPROM
	EXTENSION_SCRIPT_SUFFIXES := $(EXTENSION_SCRIPT_SUFFIXES) config_network_switch_eeprom.sh
endif

ifdef PTXCONF_CT_CONFIG_RS232
	EXTENSION_SCRIPT_SUFFIXES := $(EXTENSION_SCRIPT_SUFFIXES) config_rs232.sh
endif

ifdef PTXCONF_CT_FEATURE_UPDATE_BOOTLOADER_ON_TARGET
	EXTENSION_SCRIPT_SUFFIXES := $(EXTENSION_SCRIPT_SUFFIXES) update_bootloader.sh
endif


$(STATEDIR)/ct-board-specific-extensions.targetinstall:
	@$(call targetinfo)

	@$(call install_init, ct-board-specific-extensions)
	@$(call install_fixup, ct-board-specific-extensions,PRIORITY,optional)
	@$(call install_fixup, ct-board-specific-extensions,SECTION,base)
	@$(call install_fixup, ct-board-specific-extensions,AUTHOR,"<Andrej.Gantvorg@wago.com>")
	@$(call install_fixup, ct-board-specific-extensions,DESCRIPTION,missing)

	@$(call install_alternative, ct-board-specific-extensions, 0, 0, 0644, /etc/config-tools/board_specific_defines)
	@$(call install_replace, ct-board-specific-extensions, /etc/config-tools/board_specific_defines, @CT_EXTENSION_PREFIX@, $(PTXCONF_CT_EXTENSION_PREFIX))

	@$(foreach script, $(EXTENSION_SCRIPT_SUFFIXES), \
		$(call install_copy, ct-board-specific-extensions, 0, 0, 0755, \
			$(call ptx/get-alternative, projectroot, /usr/sbin/$(script)), /usr/sbin/$(PTXCONF_CT_EXTENSION_PREFIX)_$(script) \
		); \
		$(call install_replace, ct-board-specific-extensions, /usr/sbin/$(PTXCONF_CT_EXTENSION_PREFIX)_$(script), \
			@CT_EXTENSION_PREFIX@, $(PTXCONF_CT_EXTENSION_PREFIX) \
		); \
	)

	@$(call install_finish, ct-board-specific-extensions)
	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

#$(STATEDIR)/ct-board-specific-extensions.clean:
#	@$(call targetinfo)
#	@$(call clean_pkg, CT_BOARD_SPECIFIC_EXTENSIONS)

# vim: syntax=make
