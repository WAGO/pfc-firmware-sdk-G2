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
HOST_PACKAGES-$(PTXCONF_HOST_LIBPCIACCESS) += host-libpciaccess

#
# Paths and names
#
HOST_LIBPCIACCESS_DIR	= $(HOST_BUILDDIR)/$(LIBPCIACCESS)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

HOST_LIBPCIACCESS_PATH	:= PATH=$(HOST_PATH)
HOST_LIBPCIACCESS_ENV 	:= $(HOST_ENV)

#
# autoconf
#
#HOST_LIBPCIACCESS_AUTOCONF	:= $(HOST_LIBPCIACCESS)

HOST_LIBPCIACCESS_CONF_OPT := \
	$(HOST_AUTOCONF)

# vim: syntax=make
