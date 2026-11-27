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
PACKAGES-$(PTXCONF_GET_AUTOSTART) += get_autostart

#
# Paths and names
#
GET_AUTOSTART_VERSION	:= 1
GET_AUTOSTART_MD5		:=
GET_AUTOSTART		:= get_autostart
GET_AUTOSTART_URL		:= file://local_src/$(GET_AUTOSTART)
GET_AUTOSTART_DIR		:= $(BUILDDIR)/$(GET_AUTOSTART)
GET_AUTOSTART_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

#$(STATEDIR)/get_autostart.extract:
#	@$(call targetinfo)
#	@$(call clean, $(GET_AUTOSTART_DIR))
#	@$(call extract, GET_AUTOSTART)
#	@$(call patchin, GET_AUTOSTART)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#GET_AUTOSTART_PATH	:= PATH=$(CROSS_PATH)
GET_AUTOSTART_CONF_TOOL	:= NO
GET_AUTOSTART_MAKE_ENV	:= $(CROSS_ENV)

#$(STATEDIR)/get_autostart.prepare:
#	@$(call targetinfo)
#	@$(call world/prepare, GET_AUTOSTART)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/get_autostart.compile:
#	@$(call targetinfo)
#	@$(call world/compile, GET_AUTOSTART)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/get_autostart.install:
#	@$(call targetinfo)
#	@$(call world/install, GET_AUTOSTART)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/get_autostart.targetinstall:
	@$(call targetinfo)

	@$(call install_init, get_autostart)
	@$(call install_fixup, get_autostart,PRIORITY,optional)
	@$(call install_fixup, get_autostart,SECTION,base)
	@$(call install_fixup, get_autostart,AUTHOR,"<elrest>")
	@$(call install_fixup, get_autostart,DESCRIPTION,missing)

#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_copy, get_autostart, 0, 0, 0755, $(GET_AUTOSTART_DIR)/get_autostart, /etc/config-tools/get_autostart)

	@$(call install_finish, get_autostart)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/get_autostart.clean:
	@$(call targetinfo)
	cd $(GET_AUTOSTART_DIR) && rm -f *.o $(GET_AUTOSTART)
	@-cd $(GET_AUTOSTART_DIR) && \
		$(GET_AUTOSTART_MAKE_ENV) $(GET_AUTOSTART_PATH) $(MAKE) clean
	@$(call clean_pkg, GET_AUTOSTART)

# vim: syntax=make
