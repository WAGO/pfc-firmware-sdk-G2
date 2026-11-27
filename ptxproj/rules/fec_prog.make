# -*-makefile-*-
#
# Copyright (C) 2025 by <elrest GmbH>
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_FEC_PROG) += fec_prog

#
# Paths and names
#
FEC_PROG_VERSION	:= 1.0
FEC_PROG		:= fec_prog-$(FEC_PROG_VERSION)
FEC_PROG_URL		:= file://local_src/fec_prog
FEC_PROG_DIR		:= $(BUILDDIR)/$(FEC_PROG)
FEC_PROG_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

#$(STATEDIR)/fec_prog.extract:
#	@$(call targetinfo)
#	@$(call clean, $(FEC_PROG_DIR))
#	@$(call extract, FEC_PROG)
#	@$(call patchin, FEC_PROG)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#FEC_PROG_PATH	:= PATH=$(CROSS_PATH)
FEC_PROG_CONF_TOOL	:= NO
FEC_PROG_MAKE_ENV	:= $(CROSS_ENV)

#$(STATEDIR)/fec_prog.prepare:
#	@$(call targetinfo)
#	@$(call world/prepare, FEC_PROG)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/fec_prog.compile:
#	@$(call targetinfo)
#	@$(call world/compile, FEC_PROG)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/fec_prog.install:
#	@$(call targetinfo)
#	@$(call world/install, FEC_PROG)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/fec_prog.targetinstall:
	@$(call targetinfo)

	@$(call install_init, fec_prog)
	@$(call install_fixup, fec_prog,PRIORITY,optional)
	@$(call install_fixup, fec_prog,SECTION,base)
	@$(call install_fixup, fec_prog,AUTHOR,"<elrest GmbH>")
	@$(call install_fixup, fec_prog,DESCRIPTION,missing)

#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_copy, fec_prog, 0, 0, 0755, $(FEC_PROG_DIR)/fec_prog, /usr/bin/fec_prog)

	@$(call install_finish, fec_prog)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/fec_prog.clean:
	@$(call targetinfo)
	@-cd $(FEC_PROG_DIR) && \
		$(FEC_PROG_ENV) $(FEC_PROG_PATH) $(MAKE) clean
	@$(call clean_pkg, FEC_PROG)

# vim: syntax=make
