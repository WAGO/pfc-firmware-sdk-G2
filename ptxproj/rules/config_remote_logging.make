# -*-makefile-*-
#
# Copyright (C) 2026 by WAGO GmbH & Co. KG
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_CONFIG_REMOTE_LOGGING) += config_remote_logging

#
# Paths and names
#
CONFIG_REMOTE_LOGGING_VERSION     := 1.0.0
CONFIG_REMOTE_LOGGING_MD5         :=
CONFIG_REMOTE_LOGGING             := config_remote_logging
CONFIG_REMOTE_LOGGING_BUILDCONFIG := Release
CONFIG_REMOTE_LOGGING_URL         := file://local_src/$(CONFIG_REMOTE_LOGGING)
CONFIG_REMOTE_LOGGING_DIR         := $(BUILDDIR)/$(CONFIG_REMOTE_LOGGING)
CONFIG_REMOTE_LOGGING_BIN_DIR     := $(CONFIG_REMOTE_LOGGING_DIR)/bin/$(CONFIG_REMOTE_LOGGING_BUILDCONFIG)
CONFIG_REMOTE_LOGGING_CONF_FILE   := $(CONFIG_REMOTE_LOGGING_DIR)/etc/syslog-ng.conf.d/remote_logging.conf.inactive
CONFIG_REMOTE_LOGGING_LICENSE     := MPL-2.0
CONFIG_REMOTE_LOGGING_DEVPKG      := NO

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

CONFIG_REMOTE_LOGGING_CONF_TOOL := NO
CONFIG_REMOTE_LOGGING_MAKE_ENV  := $(CROSS_ENV) \
BUILDCONFIG=$(CONFIG_REMOTE_LOGGING_BUILDCONFIG) \
BIN_DIR=$(CONFIG_REMOTE_LOGGING_BIN_DIR) \
SCRIPT_DIR=$(PTXDIST_SYSROOT_HOST)/usr/lib/ct-build \

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/config_remote_logging.targetinstall:
	@$(call targetinfo)

	@$(call install_init, config_remote_logging)
	@$(call install_fixup, config_remote_logging,PRIORITY,optional)
	@$(call install_fixup, config_remote_logging,SECTION,base)
	@$(call install_fixup, config_remote_logging,AUTHOR,"WAGO GmbH \& Co. KG")
	@$(call install_fixup, config_remote_logging,DESCRIPTION,missing)

	@$(call install_copy, config_remote_logging, 0, 0, 0750, $(CONFIG_REMOTE_LOGGING_BIN_DIR)/config_remote_logging.elf, /etc/config-tools/config_remote_logging)
	@$(call install_copy, config_remote_logging, 0, 0, 0750, $(CONFIG_REMOTE_LOGGING_BIN_DIR)/backup_remote_logging.elf, /etc/config-tools/backup-restore/backup_remote_logging)
	@$(call install_copy, config_remote_logging, 0, 0, 0644, $(CONFIG_REMOTE_LOGGING_CONF_FILE), /etc/syslog-ng.conf.d/remote_logging.conf.inactive)

	@$(call install_finish, config_remote_logging)
	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/config_remote_logging.clean:
	@$(call targetinfo)
	@if [ -d $(CONFIG_REMOTE_LOGGING_DIR) ]; then \
		$(CONFIG_REMOTE_LOGGING_MAKE_ENV) $(CONFIG_REMOTE_LOGGING_PATH) $(MAKE) $(MFLAGS) -C $(CONFIG_REMOTE_LOGGING_DIR) clean; \
	fi
	@$(call clean_pkg, CONFIG_REMOTE_LOGGING)

# vim: syntax=make
