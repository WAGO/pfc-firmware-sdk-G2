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
PACKAGES-$(PTXCONF_XORG_DRIVER_INPUT_LIBINPUT) += xorg-driver-input-libinput

#
# Paths and names
#
XORG_DRIVER_INPUT_LIBINPUT_VERSION	:= 0.27.1
XORG_DRIVER_INPUT_LIBINPUT_MD5		:= 45a678eaf631ba668e10e298f24fb5ea
XORG_DRIVER_INPUT_LIBINPUT			:= xf86-input-libinput
XORG_DRIVER_INPUT_LIBINPUT_SUFFIX	:= tar.gz
XORG_DRIVER_INPUT_LIBINPUT_URL		:= https://www.x.org/releases/individual/driver/$(XORG_DRIVER_INPUT_LIBINPUT)-$(XORG_DRIVER_INPUT_LIBINPUT_VERSION).$(XORG_DRIVER_INPUT_LIBINPUT_SUFFIX)
XORG_DRIVER_INPUT_LIBINPUT_SOURCE	:= $(SRCDIR)/$(XORG_DRIVER_INPUT_LIBINPUT)-$(XORG_DRIVER_INPUT_LIBINPUT_VERSION).$(XORG_DRIVER_INPUT_LIBINPUT_SUFFIX)
XORG_DRIVER_INPUT_LIBINPUT_DIR		:= $(BUILDDIR)/$(XORG_DRIVER_INPUT_LIBINPUT)
XORG_DRIVER_INPUT_LIBINPUT_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

#XORG_DRIVER_INPUT_LIBINPUT_PATH	:= PATH=$(CROSS_PATH)
#XORG_DRIVER_INPUT_LIBINPUT_CONF_TOOL	:= NO
#XORG_DRIVER_INPUT_LIBINPUT_MAKE_ENV	:= $(CROSS_ENV)

$(STATEDIR)/xorg-driver-input-libinput.extract:
	@$(call targetinfo)
	@$(call clean, $(XORG_DRIVER_INPUT_LIBINPUT_DIR))
	@$(call extract, XORG_DRIVER_INPUT_LIBINPUT)
	@$(call patchin, XORG_DRIVER_INPUT_LIBINPUT)
	@$(call touch)


# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

XORG_DRIVER_INPUT_LIBINPUT_PATH	:= PATH=$(CROSS_PATH)
XORG_DRIVER_INPUT_LIBINPUT_ENV 	:= $(CROSS_ENV)

#
# autoconf
#
XORG_DRIVER_INPUT_LIBINPUT_AUTOCONF := $(CROSS_AUTOCONF_USR)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/xorg-driver-input-libinput.targetinstall:
	@$(call targetinfo)

	@$(call install_init, xorg-driver-input-libinput)
	@$(call install_fixup, xorg-driver-input-libinput,PRIORITY,optional)
	@$(call install_fixup, xorg-driver-input-libinput,SECTION,base)
	@$(call install_fixup, xorg-driver-input-libinput,AUTHOR,"<elrest>")
	@$(call install_fixup, xorg-driver-input-libinput,DESCRIPTION,missing)

	@$(call install_copy, xorg-driver-input-libinput, 0, 0, 0755, -, \
		/usr/lib/xorg/modules/input/libinput_drv.so)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/xorg-driver-input-libinput.clean:
	@$(call targetinfo)
	@$(call clean_pkg, XORG_DRIVER_INPUT_LIBINPUT)

# vim: syntax=make
