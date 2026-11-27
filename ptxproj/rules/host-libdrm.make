# -*-makefile-*-
#
# Copyright (C) 2017, 2009 by Ralf Gliese <gliese@elrest.de>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
HOST_PACKAGES-$(PTXCONF_HOST_LIBDRM) += host-libdrm

#
# Paths and names
#
HOST_LIBDRM_DIR	= $(HOST_BUILDDIR)/$(LIBDRM)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

HOST_LIBDRM_PATH	:= PATH=$(HOST_PATH)
HOST_LIBDRM_ENV 	:= $(HOST_ENV)

HOST_LIBDRM_CONF_OPT := \
	$(HOST_AUTOCONF) \
	--enable-udev \
	--disable-libkms \
	--disable-install-test-programs \
	--disable-cairo-tests \
	--disable-manpages \
	--disable-valgrind \
	--without-xsltproc

# vim: syntax=make
