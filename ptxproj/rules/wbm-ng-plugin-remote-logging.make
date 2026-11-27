# -*-makefile-*-
#
# Copyright (C) 2025 WAGO GmbH & Co. KG
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_WBM_NG_PLUGIN_REMOTE_LOGGING) += wbm-ng-plugin-remote-logging

#
# Paths and names
#
WBM_NG_PLUGIN_REMOTE_LOGGING_VERSION        := 1.0.2
WBM_NG_PLUGIN_REMOTE_LOGGING                := wbm-remote-logging-$(WBM_NG_PLUGIN_REMOTE_LOGGING_VERSION)
WBM_NG_PLUGIN_REMOTE_LOGGING_URL            := $(call jfrog_template_to_url, WBM_NG_PLUGIN_REMOTE_LOGGING)
WBM_NG_PLUGIN_REMOTE_LOGGING_SUFFIX         := $(suffix $(WBM_NG_PLUGIN_REMOTE_LOGGING_URL))
WBM_NG_PLUGIN_REMOTE_LOGGING_SOURCE         := $(SRCDIR)/$(WBM_NG_PLUGIN_REMOTE_LOGGING)$(WBM_NG_PLUGIN_REMOTE_LOGGING_SUFFIX)
WBM_NG_PLUGIN_REMOTE_LOGGING_MD5             = $(shell [ -f $(WBM_NG_PLUGIN_REMOTE_LOGGING_MD5_FILE) ] && cat $(WBM_NG_PLUGIN_REMOTE_LOGGING_MD5_FILE))
WBM_NG_PLUGIN_REMOTE_LOGGING_MD5_FILE       := $(WBM_NG_PLUGIN_REMOTE_LOGGING_SOURCE).md5
WBM_NG_PLUGIN_REMOTE_LOGGING_ARTIFACT        = $(call jfrog_get_filename,$(WBM_NG_PLUGIN_REMOTE_LOGGING_URL))
WBM_NG_PLUGIN_REMOTE_LOGGING_BUILDROOT_DIR  := $(BUILDDIR)/wbm-ng-plugin-remote-logging
WBM_NG_PLUGIN_REMOTE_LOGGING_DIR            := $(WBM_NG_PLUGIN_REMOTE_LOGGING_BUILDROOT_DIR)
WBM_NG_PLUGIN_REMOTE_LOGGING_LICENSE        := unknown
WBM_NG_PLUGIN_REMOTE_LOGGING_MAKE_ENV       :=
ifeq ($(PTXCONF_WBM),y)
	WBM_NG_PLUGIN_REMOTE_LOGGING_TARGET_DIR     := /var/www/wbm-ng/plugins/wbm-remote-logging
else
	WBM_NG_PLUGIN_REMOTE_LOGGING_TARGET_DIR     := /var/www/wbm/plugins/wbm-remote-logging
endif

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

$(WBM_NG_PLUGIN_REMOTE_LOGGING_SOURCE):
	@$(call targetinfo)
	$(call ptx/in-path, PTXDIST_PATH, scripts/wago/artifactory.sh) fetch \
	'$(WBM_NG_PLUGIN_REMOTE_LOGGING_URL)' '$@' '$(WBM_NG_PLUGIN_REMOTE_LOGGING_MD5_FILE)'

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

# use ptxdist default

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

$(STATEDIR)/wbm-ng-plugin-remote-logging.prepare:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/wbm-ng-plugin-remote-logging.compile:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/wbm-ng-plugin-remote-logging.install:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/wbm-ng-plugin-remote-logging.targetinstall:
	@$(call targetinfo)

ifdef PTXCONF_CONFIG_REMOTE_LOGGING
	@$(call install_init, wbm-ng-plugin-remote-logging)
	@$(call install_fixup, wbm-ng-plugin-remote-logging, PRIORITY, optional)
	@$(call install_fixup, wbm-ng-plugin-remote-logging, SECTION, base)
	@$(call install_fixup, wbm-ng-plugin-remote-logging, AUTHOR,"WAGO GmbH \& Co. KG")
	@$(call install_fixup, wbm-ng-plugin-remote-logging, DESCRIPTION, missing)

	# create target directory itself
	@$(call install_copy, wbm-ng-plugin-remote-logging, 0, 0, 0755, $(WBM_NG_PLUGIN_REMOTE_LOGGING_TARGET_DIR))

	# loop over all files and subdirectories (deep)
	@cd $(WBM_NG_PLUGIN_REMOTE_LOGGING_DIR) && \
	for object in $$( find ./* \( -path './series' -o -path './.ptxdist*' -o -path './.pc*' \) -prune -o -print ); do \
		if test -f $$object -a ! -h $$object; then \
			$(call install_copy, wbm-ng-plugin-remote-logging, 0, 0, 0644, $(WBM_NG_PLUGIN_REMOTE_LOGGING_DIR)/$$object, $(WBM_NG_PLUGIN_REMOTE_LOGGING_TARGET_DIR)/$$object); \
		elif test -d $$object -a ! -h $$object; then \
			$(call install_copy, wbm-ng-plugin-remote-logging, 0, 0, 0755, $(WBM_NG_PLUGIN_REMOTE_LOGGING_TARGET_DIR)/$$object); \
		fi; \
	done;

	# install the sudoers file
	@$(call install_copy, wbm-ng-plugin-remote-logging, 0, 0, 0444, $(WBM_NG_PLUGIN_REMOTE_LOGGING_DIR)/etc/sudoers.d/config_remote_logging, /etc/sudoers.d/config_remote_logging)
endif

	@$(call install_finish, wbm-ng-plugin-remote-logging)
	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/wbm-ng-plugin-remote-logging.clean:
	@$(call targetinfo)
	@rm -rf $(PTXCONF_SYSROOT_TARGET)$(WBM_NG_PLUGIN_REMOTE_LOGGING_TARGET_DIR)
	@$(call clean_pkg, WBM_NG_PLUGIN_REMOTE_LOGGING)
	@rm -rf $(WBM_NG_PLUGIN_REMOTE_LOGGING_BUILDROOT_DIR)

# vim: syntax=make
