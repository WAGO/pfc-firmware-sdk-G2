# -*-makefile-*-
#
# Copyright (C) 2013 by <elrest>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_CONFIG_AUTOSTART) += config_autostart

#
# Paths and names
#
CONFIG_AUTOSTART_VERSION	:= 1
CONFIG_AUTOSTART_MD5		:=
CONFIG_AUTOSTART		:= config_autostart
CONFIG_AUTOSTART_URL		:= file://local_src/$(CONFIG_AUTOSTART)
CONFIG_AUTOSTART_DIR		:= $(BUILDDIR)/$(CONFIG_AUTOSTART)
CONFIG_AUTOSTART_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

#$(STATEDIR)/config_autostart.extract:
#	@$(call targetinfo)
#	@$(call clean, $(CONFIG_AUTOSTART_DIR))
#	@$(call extract, CONFIG_AUTOSTART)
#	@$(call patchin, CONFIG_AUTOSTART)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#CONFIG_AUTOSTART_PATH	:= PATH=$(CROSS_PATH)
CONFIG_AUTOSTART_CONF_TOOL	:= NO
CONFIG_AUTOSTART_MAKE_ENV	:= $(CROSS_ENV)

#$(STATEDIR)/config_autostart.prepare:
#	@$(call targetinfo)
#	@$(call world/prepare, CONFIG_AUTOSTART)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/config_autostart.compile:
#	@$(call targetinfo)
#	@$(call world/compile, CONFIG_AUTOSTART)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/config_autostart.install:
#	@$(call targetinfo)
#	@$(call world/install, CONFIG_AUTOSTART)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/config_autostart.targetinstall:
	@$(call targetinfo)

	@$(call install_init, config_autostart)
	@$(call install_fixup, config_autostart,PRIORITY,optional)
	@$(call install_fixup, config_autostart,SECTION,base)
	@$(call install_fixup, config_autostart,AUTHOR,"<elrest>")
	@$(call install_fixup, config_autostart,DESCRIPTION,missing)

#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_copy, config_autostart, 0, 0, 0750, $(CONFIG_AUTOSTART_DIR)/config_autostart, /etc/config-tools/config_autostart)

	@$(call install_finish, config_autostart)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/config_autostart.clean:
	@$(call targetinfo)
	cd $(CONFIG_AUTOSTART_DIR) && rm -f *.o $(CONFIG_AUTOSTART)	
	@-cd $(CONFIG_AUTOSTART_DIR) && \
		$(CONFIG_AUTOSTART_MAKE_ENV) $(CONFIG_AUTOSTART_PATH) $(MAKE) clean
	@$(call clean_pkg, CONFIG_AUTOSTART)

# vim: syntax=make
