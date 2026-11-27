# -*-makefile-*-
#
# Copyright (C) 2017 by <RG>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_AVRDUDE) += avrdude

#
# Paths and names
#
AVRDUDE_VERSION	:= 6.4
AVRDUDE_MD5		:= a19321b2563fd5ed60fbc1e687b020dc
AVRDUDE			:= avrdude-$(AVRDUDE_VERSION)
AVRDUDE-SUFFIX	:= tar.gz
AVRDUDE_URL		:= https://download.savannah.gnu.org/releases/avrdude/$(AVRDUDE).$(AVRDUDE-SUFFIX)
AVRDUDE_SOURCE	:= $(SRCDIR)/$(AVRDUDE).$(AVRDUDE-SUFFIX)
AVRDUDE_DIR		:= $(BUILDDIR)/$(AVRDUDE)
#AVRDUDE_BUILD_OOT	:= NO
AVRDUDE_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

$(STATEDIR)/avrdude.extract: $(STATEDIR)/autogen-tools
	@$(call targetinfo)
	@$(call clean, $(AVRDUDE_DIR))
	@$(call extract, AVRDUDE)
	cd $(AVRDUDE_DIR) && ./bootstrap
	@$(call patchin, AVRDUDE)
	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

AVRDUDE_CONF_ENV	:= $(CROSS_ENV)
AVRDUDE_CONF_OPT	:= $(CROSS_AUTOCONF_USR)

$(STATEDIR)/avrdude.prepare:
	@$(call targetinfo)
	cd $(AVRDUDE_DIR) && \
	CC=$(CROSS_CC)  LD=$(CROSS_LD) AR=$(CROSS_AR) \
	./configure --build=i686-pc-linux-gnu --host=arm-linux --prefix=/usr --enable-linuxgpio --enable-linuxspi \
	CFLAGS="-I$(PTXCONF_SYSROOT_TARGET)/usr/include  -I$(PTXCONF_SYSROOT_TARGET)/usr/lib/include -I$(PTXCONF_SYSROOT_TARGET)/usr/include/libusb-1.0" \
	LDFLAGS="-L$(PTXCONF_SYSROOT_TARGET)/usr/lib" && \
	make clean
	@$(call touch)

# 
# ac_cv_func_malloc_0_nonnull=yes ac_cv_func_realloc_0_nonnull=yes
# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/avrdude.compile:
	@$(call targetinfo)
	cd $(AVRDUDE_DIR) && make
	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/avrdude.targetinstall:
	@$(call targetinfo)

	@$(call install_init, avrdude)
	@$(call install_fixup, avrdude, PRIORITY, optional)
	@$(call install_fixup, avrdude, SECTION, base)
	@$(call install_fixup, avrdude, AUTHOR, "<RG>")
	@$(call install_fixup, avrdude, DESCRIPTION, missing)
	@$(call install_copy, avrdude, 0, 0, 0755, -, /usr/bin/avrdude)
	@$(call install_lib, avrdude, 0, 0, 0644, libavrdude)
	@$(call install_alternative, avrdude, 0, 0, 0644, /etc/avrdude.conf)
	@$(call install_finish, avrdude)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

#$(STATEDIR)/avrdude.clean:
#	@$(call targetinfo)
#	@$(call clean_pkg, AVRDUDE)

# vim: syntax=make
