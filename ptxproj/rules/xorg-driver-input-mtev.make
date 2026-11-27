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
PACKAGES-$(PTXCONF_XORG_DRIVER_INPUT_MTEV) += xorg-driver-input-mtev

#
# Paths and names
#
XORG_DRIVER_INPUT_MTEV_VERSION	:= 0.1.12
XORG_DRIVER_INPUT_MTEV		:= xorg-driver-input-mtev
XORG_DRIVER_INPUT_MTEV_URL		:= file://local_src/$(XORG_DRIVER_INPUT_MTEV)
#XORG_DRIVER_INPUT_MTEV_DIR		:= $(SRCDIR)/$(XORG_DRIVER_INPUT_MTEV)
XORG_DRIVER_INPUT_MTEV_DIR		:= $(BUILDDIR)/$(XORG_DRIVER_INPUT_MTEV)
XORG_DRIVER_INPUT_MTEV_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

#$(STATEDIR)/xorg-driver-input-mtev.extract:
#	@$(call targetinfo)
#	@$(call clean, $(XORG_DRIVER_INPUT_MTEV_DIR))
#	@$(call extract, XORG_DRIVER_INPUT_MTEV)
#	@$(call patchin, XORG_DRIVER_INPUT_MTEV)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#XORG_DRIVER_INPUT_MTEV_PATH	:= PATH=$(CROSS_PATH)
XORG_DRIVER_INPUT_MTEV_CONF_TOOL	:= NO
XORG_DRIVER_INPUT_MTEV_MAKE_ENV	:= $(CROSS_ENV)

$(STATEDIR)/xorg-driver-input-mtev.prepare:
	@$(call targetinfo)
	cd $(XORG_DRIVER_INPUT_MTEV_DIR) && $(MAKE) clean
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/xorg-driver-input-mtev.compile:
	@$(call targetinfo)
#	@$(call world/compile, XORG_DRIVER_INPUT_MTEV)
	cd $(XORG_DRIVER_INPUT_MTEV_DIR) && \
	CROSS_COMPILE=$(COMPILER_PREFIX) INC_PATH=$(BUILDDIR)/../sysroot-target/usr/include $(MAKE) CFLAGS="-I$(BUILDDIR)/../sysroot-target/usr/include"
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/xorg-driver-input-mtev.install:
#	@$(call targetinfo)
#	@$(call world/install, XORG_DRIVER_INPUT_MTEV)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/xorg-driver-input-mtev.targetinstall:
	@$(call targetinfo)

	@$(call install_init, xorg-driver-input-mtev)
	@$(call install_fixup, xorg-driver-input-mtev,PRIORITY,optional)
	@$(call install_fixup, xorg-driver-input-mtev,SECTION,base)
	@$(call install_fixup, xorg-driver-input-mtev,AUTHOR,"<elrest>")
	@$(call install_fixup, xorg-driver-input-mtev,DESCRIPTION,missing)

#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_copy, xorg-driver-input-mtev, 0, 0, 0755, $(XORG_DRIVER_INPUT_MTEV_DIR)/obj/mtev.so, /usr/lib/xorg/modules/input/mtev.so)
#	cd $(XORG_DRIVER_INPUT_MTEV_DIR)/obj && cp -f mtev.so $(ROOTDIR)/usr/lib/xorg/modules/input

	@$(call install_finish, xorg-driver-input-mtev)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/xorg-driver-input-mtev.clean:
	@$(call targetinfo)
	@-cd $(XORG_DRIVER_INPUT_MTEV_DIR) && \
		$(XORG_DRIVER_INPUT_MTEV_MAKE_ENV) $(XORG_DRIVER_INPUT_MTEV_PATH) $(MAKE) clean
	@$(call clean_pkg, XORG_DRIVER_INPUT_MTEV)

# vim: syntax=make
