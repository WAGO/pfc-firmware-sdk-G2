# -*-makefile-*-
# $Id: template-make 8509 2008-06-12 12:45:40Z mkl $
#
# Copyright (C) 2010 by WAGO
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_JPEG) += jpeg

#
# Paths and names
#
JPEG_VERSION	:= 1.0
JPEG_MD5 := 175564b32b9b98ab0672b934b18283f2
JPEG		:= jpeg-$(JPEG_VERSION)
JPEG_SUFFIX		:= tar.gz
JPEG_URL		:= 
JPEG_SOURCE		:= $(SRCDIR)/$(JPEG).$(JPEG_SUFFIX)
JPEG_DIR		:= $(BUILDDIR)/$(JPEG)

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

$(JPEG_SOURCE):
	@$(call targetinfo)
	@$(call get, JPEG)

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

$(STATEDIR)/jpeg.extract:
	@$(call targetinfo)
	@$(call clean, $(JPEG_DIR))
	@$(call extract, JPEG)
	@$(call patchin, JPEG)
	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

JPEG_PATH	:= PATH=$(CROSS_PATH)
JPEG_ENV 	:= $(CROSS_ENV)

#
# autoconf
#
JPEG_AUTOCONF := $(CROSS_AUTOCONF_USR)

$(STATEDIR)/jpeg.prepare:
	@$(call targetinfo)
	@$(call clean, $(JPEG_DIR)/config.cache)
	cd $(JPEG_DIR) && \
		$(JPEG_PATH) $(JPEG_ENV) \
		./configure $(JPEG_AUTOCONF) --enable-shared --enable-static --prefix=$(PTXCONF_SYSROOT_TARGET)
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/jpeg.compile:
	@$(call targetinfo)
	@$(call clean)
	cd $(JPEG_DIR) && $(JPEG_PATH) $(MAKE) $(PARALLELMFLAGS)
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/jpeg.install:
	echo "Nothing todo"
	@$(call targetinfo)
	@$(call install, JPEG)
	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/jpeg.targetinstall:
	@$(call targetinfo)

	@$(call install_init, jpeg)
	@$(call install_fixup, jpeg,PRIORITY,optional)
	@$(call install_fixup, jpeg,SECTION,base)
	@$(call install_fixup, jpeg,AUTHOR,"Robert Schwebel <r.schwebel\@pengutronix.de>")
	@$(call install_fixup, jpeg,DESCRIPTION,missing)

	echo libjpegdir: $(JPEG_DIR)
	@$(call install_copy, jpeg, 0, 0, 0755, $(JPEG_DIR)/.libs/libjpeg.so.62.0.0, /lib/libjpeg.so.62.0.0)

	@$(call install_copy, jpeg, 0, 0, 0644, $(JPEG_DIR)/.libs/libjpeg.a, /lib/libjpeg.a)
	@$(call install_copy, jpeg, 0, 0, 0644, $(JPEG_DIR)/libjpeg.la, /lib/libjpeg.la)

	@$(call install_link, jpeg, libjpeg.so.62.0.0, /lib/libjpeg.so.62)
	@$(call install_link, jpeg, libjpeg.so.62.0.0, /lib/libjpeg.so)

	@$(call install_finish, jpeg)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

jpeg_clean:
	rm -rf $(STATEDIR)/jpeg.*
	rm -rf $(PKGDIR)/jpeg_*
	rm -rf $(JPEG_DIR)

# vim: syntax=make
