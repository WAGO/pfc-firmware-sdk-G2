# -*-makefile-*-
#
# Copyright (C) 2013 by <elrest>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_SMDUMP) += smdump

#
# Paths and names
#
SMDUMP_VERSION	:= 0.0.1
SMDUMP_MD5		:=
SMDUMP		:= smdump
SMDUMP_URL		:= lndir://$(PTXDIST_WORKSPACE)/local_src/$(SMDUMP)
SMDUMP_DIR		:= $(BUILDDIR)/$(SMDUMP)
SMDUMP_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

#$(STATEDIR)/smdump.extract:
#	@$(call targetinfo)
#	@$(call clean, $(SMDUMP_DIR))
#	@$(call extract, SMDUMP)
#	@$(call patchin, LIBLIOCLIENTTest)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#SMDUMP_PATH	:= PATH=$(CROSS_PATH)
SMDUMP_CONF_TOOL	:= NO
SMDUMP_MAKE_ENV	:= $(CROSS_ENV)

#$(STATEDIR)/smdump.prepare:
#	@$(call targetinfo)
#	@$(call world/prepare, SMDUMP)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/smdump.compile:
#	@$(call targetinfo)
#	@$(call world/compile, SMDUMP)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/smdump.install:
#	@$(call targetinfo)
#	@$(call world/install, SMDUMP)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/smdump.targetinstall:
	@$(call targetinfo)

	@$(call install_init, smdump)
	@$(call install_fixup, smdump,PRIORITY,optional)
	@$(call install_fixup, smdump,SECTION,base)
	@$(call install_fixup, smdump,AUTHOR,"<elrest>")
	@$(call install_fixup, smdump,DESCRIPTION,missing)

#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_copy, smdump, 0, 0, 0755, $(SMDUMP_DIR)/smdump, /usr/bin/smdump)
	@$(call install_finish, smdump)
	@$(call touch)


# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/smdump.clean:
	@$(call targetinfo)
	@-cd $(SMDUMP_DIR) && \
		$(SMDUMP_MAKE_ENV) $(SMDUMP_PATH) $(MAKE) clean
	@$(call clean_pkg, SMDUMP)

# vim: syntax=make
