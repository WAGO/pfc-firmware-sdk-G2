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
PACKAGES-$(PTXCONF_PRODUCTION_MESSAGE) += production_message

#
# Paths and names
#
PRODUCTION_MESSAGE_VERSION	:= 1
PRODUCTION_MESSAGE_MD5		:=
PRODUCTION_MESSAGE		:= production_message
PRODUCTION_MESSAGE_URL		:= lndir://$(PTXDIST_WORKSPACE)/wago_intern/tools/TP600-Produktion/$(PRODUCTION_MESSAGE)
PRODUCTION_MESSAGE_DIR		:= $(BUILDDIR)/$(PRODUCTION_MESSAGE)
PRODUCTION_MESSAGE_BUILD_OOT	:= YES
PRODUCTION_MESSAGE_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

#$(PRODUCTION_MESSAGE_SOURCE):
#	@$(call targetinfo)
#	@$(call targetinfo)
#	sed -i s/"-lXinerama -lfontconfig -lXrandr"/"-lXinerama -lfontconfig -lXrandr -lSM -lICE -lXcursor"/ $(PTXCONF_SYSROOT_TARGET)/usr/mkspecs/linux-ptx-g++/qmake.conf
#	@$(call touch)
#	@$(call get, PRODUCTION_MESSAGE)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#PRODUCTION_MESSAGE_CONF_ENV	:= $(CROSS_ENV)

#
# qmake
#
ifdef PTXCONF_PRODUCTION_MESSAGE_USE_QT6
	PRODUCTION_MESSAGE_PATH		:= PATH=$(PTXDIST_SYSROOT_CROSS)/bin/qt6:$(CROSS_PATH)
else
	PRODUCTION_MESSAGE_PATH		:= PATH=$(PTXDIST_SYSROOT_CROSS)/bin/qt5:$(CROSS_PATH)
endif
PRODUCTION_MESSAGE_CONF_TOOL	:= qmake
PRODUCTION_MESSAGE_CONF_OPT	:= $(CROSS_QMAKE_OPT) PREFIX=/usr

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/production_message.targetinstall:
	@$(call targetinfo)

	@$(call install_init, production_message)
	@$(call install_fixup, production_message, PRIORITY, optional)
	@$(call install_fixup, production_message, SECTION, base)
	@$(call install_fixup, production_message, AUTHOR, "<elrest>")
	@$(call install_fixup, production_message, DESCRIPTION, missing)

#	#
#	# example code:; copy all binaries
#	#

	@for i in $(shell cd $(PRODUCTION_MESSAGE_PKGDIR) && find bin sbin usr/bin usr/sbin -type f); do \
		$(call install_copy, production_message, 0, 0, 0755, -, /$$i); \
	done

#	#
#	# FIXME: add all necessary things here
#	#

	@$(call install_finish, production_message)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

#$(STATEDIR)/production_message.clean:
#	@$(call targetinfo)
#	@$(call clean_pkg, PRODUCTION_MESSAGE)

# vim: syntax=make
