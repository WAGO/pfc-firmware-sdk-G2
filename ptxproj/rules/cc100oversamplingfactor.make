# -*-makefile-*-
#
# Copyright (C) 2023 by <elrest Automationssysteme GmbH>
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_CC100OVERSAMPLINGFACTOR) += cc100oversamplingfactor

CC100OVERSAMPLINGFACTOR_VERSION	:= 1.0.0

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

#$(STATEDIR)/cc100oversamplingfactor.get:
#	@$(call targetinfo)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

#$(STATEDIR)/cc100oversamplingfactor.extract:
#	@$(call targetinfo)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#$(STATEDIR)/cc100oversamplingfactor.prepare:
#	@$(call targetinfo)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/cc100oversamplingfactor.compile:
#	@$(call targetinfo)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/cc100oversamplingfactor.install:
#	@$(call targetinfo)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/cc100oversamplingfactor.targetinstall:
	@$(call targetinfo)

	@$(call install_init, cc100oversamplingfactor)
	@$(call install_fixup,cc100oversamplingfactor,PRIORITY,optional)
	@$(call install_fixup,cc100oversamplingfactor,SECTION,base)
	@$(call install_fixup,cc100oversamplingfactor,AUTHOR,"<elrest Automationssysteme GmbH>")
	@$(call install_fixup,cc100oversamplingfactor,DESCRIPTION,missing)
#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_alternative, cc100oversamplingfactor, 0, 0, 0755, /etc/init.d/config_oversampling)
	@$(call install_link, cc100oversamplingfactor, ../init.d/config_oversampling, /etc/rc.d/S19_config_oversampling)

	@$(call install_finish,cc100oversamplingfactor)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

#$(STATEDIR)/cc100oversamplingfactor.clean:
#	@$(call targetinfo)
#	@$(call clean_pkg, CC100OVERSAMPLINGFACTOR)

# vim: syntax=make
