# -*-makefile-*-
#
# Copyright (C) 2015 by <HFS>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_TINYLEDSERVER) += tinyledserver

#
# Paths and names
#
TINYLEDSERVER_VERSION	:= 0.1
TINYLEDSERVER_MD5		:=
TINYLEDSERVER		:= tinyledserver
TINYLEDSERVER_SRC               := $(PTXDIST_WORKSPACE)/local_src/$(TINYLEDSERVER)
TINYLEDSERVER_URL		:= file://local_src/$(TINYLEDSERVER)
TINYLEDSERVER_DIR		:= $(BUILDDIR)/$(TINYLEDSERVER)
TINYLEDSERVER_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

$(STATEDIR)/tinyledserver.extract:
	@$(call targetinfo)
	@$(call clean, $(TINYLEDSERVER_DIR))
	@mkdir -p $(TINYLEDSERVER_DIR)
	@rsync -a --exclude=".project" --exclude=".cproject"  $(TINYLEDSERVER_SRC) $(BUILDDIR)
	@$(call patchin, TINYLEDSERVER)
	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#TINYLEDSERVER_PATH	:= PATH=$(CROSS_PATH)
TINYLEDSERVER_CONF_TOOL	:= NO
TINYLEDSERVER_MAKE_ENV	:= $(CROSS_ENV)

#$(STATEDIR)/tinyledserver.prepare:
#	@$(call targetinfo)
#	@$(call world/prepare, TINYLEDSERVER)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/tinyledserver.compile:
#	@$(call targetinfo)
#	@$(call world/compile, TINYLEDSERVER)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/tinyledserver.install:
#	@$(call targetinfo)
#	@$(call world/install, TINYLEDSERVER)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/tinyledserver.targetinstall:
	@$(call targetinfo)

	@$(call install_init, tinyledserver)
	@$(call install_fixup, tinyledserver,PRIORITY,optional)
	@$(call install_fixup, tinyledserver,SECTION,base)
	@$(call install_fixup, tinyledserver,AUTHOR,"<HFS>")
	@$(call install_fixup, tinyledserver,DESCRIPTION,missing)

#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_copy, tinyledserver, 0, 0, 0755, $(TINYLEDSERVER_DIR)/tinyledserver, /usr/bin/tinyledserver)
	@$(call install_copy, tinyledserver, 0, 0, 0755, $(TINYLEDSERVER_DIR)/ledctrl, /usr/bin/ledctrl)

	@$(call install_finish, tinyledserver)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/tinyledserver.clean:
	@$(call targetinfo)
	@-cd $(TINYLEDSERVER_DIR) && \
		$(TINYLEDSERVER_MAKE_ENV) $(TINYLEDSERVER_PATH) $(MAKE) clean
	@$(call clean_pkg, TINYLEDSERVER)

# vim: syntax=make
