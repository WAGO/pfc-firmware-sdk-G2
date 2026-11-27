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
PACKAGES-$(PTXCONF_SET_XORG_CONF) += set_xorg_conf

#
# Paths and names
#
SET_XORG_CONF_VERSION	:= 1
SET_XORG_CONF_MD5		:=
SET_XORG_CONF		:= set_xorg_conf
SET_XORG_CONF_URL		:= file://local_src/$(SET_XORG_CONF)
SET_XORG_CONF_DIR		:= $(BUILDDIR)/$(SET_XORG_CONF)
SET_XORG_CONF_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

#$(STATEDIR)/set_xorg_conf.extract:
#	@$(call targetinfo)
#	@$(call clean, $(SET_XORG_CONF_DIR))
#	@$(call extract, SET_XORG_CONF)
#	@$(call patchin, SET_XORG_CONF)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#SET_XORG_CONF_PATH	:= PATH=$(CROSS_PATH)
SET_XORG_CONF_CONF_TOOL	:= NO
SET_XORG_CONF_MAKE_ENV	:= $(CROSS_ENV)

#$(STATEDIR)/set_xorg_conf.prepare:
#	@$(call targetinfo)
#	@$(call world/prepare, SET_XORG_CONF)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/set_xorg_conf.compile:
	@$(call targetinfo)
	cd $(SET_XORG_CONF_DIR) && \
	$(MAKE) CFLAGS=-I$(BUILDDIR)/../sysroot-target/usr/include LD=$(COMPILER_PREFIX)ld\
  CC=$(COMPILER_PREFIX)gcc CFLAGS="-I$(BUILDDIR)/../sysroot-target/usr/include"\
  LDADD="$(BUILDDIR)/../sysroot-target/usr/lib/lconfparse.so"\
  LDFLAGS="-lconfparse -L$(BUILDDIR)/../sysroot-target/usr/lib"
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/set_xorg_conf.install:
#	@$(call targetinfo)
#	@$(call world/install, SET_XORG_CONF)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/set_xorg_conf.targetinstall:
	@$(call targetinfo)

	@$(call install_init, set_xorg_conf)
	@$(call install_fixup, set_xorg_conf,PRIORITY,optional)
	@$(call install_fixup, set_xorg_conf,SECTION,base)
	@$(call install_fixup, set_xorg_conf,AUTHOR,"<elrest>")
	@$(call install_fixup, set_xorg_conf,DESCRIPTION,missing)

#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_copy, set_xorg_conf, 0, 0, 0755, $(SET_XORG_CONF_DIR)/set_xorg_conf, /usr/bin/set_xorg_conf)

	@$(call install_finish, set_xorg_conf)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/set_xorg_conf.clean:
	@$(call targetinfo)
	@-cd $(SET_XORG_CONF_DIR) && \
		$(SET_XORG_CONF_MAKE_ENV) $(SET_XORG_CONF_PATH) $(MAKE) clean
	@$(call clean_pkg, SET_XORG_CONF)

# vim: syntax=make
