# -*-makefile-*-
#
# Copyright (C) 2014 by <RG>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_ADC101C027) += adc101c027

#
# Paths and names
#
ADC101C027_VERSION	:= 1
ADC101C027_MD5		:=
ADC101C027		:= adc101c027
ADC101C027_URL		:= file://local_src/$(ADC101C027)
ADC101C027_DIR		:= $(BUILDDIR)/$(ADC101C027)
ADC101C027_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

#$(STATEDIR)/adc101c027.extract:
#	@$(call targetinfo)
#	@$(call clean, $(ADC101C027_DIR))
#	@$(call extract, ADC101C027)
#	@$(call patchin, ADC101C027)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#ADC101C027_PATH	:= PATH=$(CROSS_PATH)
ADC101C027_CONF_TOOL	:= NO
ADC101C027_MAKE_ENV	:= $(CROSS_ENV)

#$(STATEDIR)/adc101c027.prepare:
#	@$(call targetinfo)
#	@$(call world/prepare, ADC101C027)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/adc101c027.compile:
#	@$(call targetinfo)
#	@$(call world/compile, ADC101C027)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/adc101c027.install:
#	@$(call targetinfo)
#	@$(call world/install, ADC101C027)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/adc101c027.targetinstall:
	@$(call targetinfo)

	@$(call install_init, adc101c027)
	@$(call install_fixup, adc101c027,PRIORITY,optional)
	@$(call install_fixup, adc101c027,SECTION,base)
	@$(call install_fixup, adc101c027,AUTHOR,"<RG>")
	@$(call install_fixup, adc101c027,DESCRIPTION,missing)

#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_copy, adc101c027, 0, 0, 0755, $(ADC101C027_DIR)/adc101c027, /usr/bin/adc101c027)

	@$(call install_finish, adc101c027)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/adc101c027.clean:
	@$(call targetinfo)
	@-cd $(ADC101C027_DIR) && \
		$(ADC101C027_MAKE_ENV) $(ADC101C027_PATH) $(MAKE) clean
	@$(call clean_pkg, ADC101C027)

# vim: syntax=make
