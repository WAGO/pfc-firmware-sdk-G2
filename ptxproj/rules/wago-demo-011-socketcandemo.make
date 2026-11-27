# -*-makefile-*-
# $Id$
#
# Copyright (C) 2008 by 
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_SOCKETCANDEMO) +=socketcandemo

#
# Paths and names
#
SOCKETCANDEMO_VERSION	:= 0.2
SOCKETCANDEMO		:= socketcandemo
SOCKETCANDEMO_URL	:= file://../ipc-dist/src/socketcandemo
SOCKETCANDEMO_DIR	:= $(BUILDDIR)/$(SOCKETCANDEMO)
SOCKETCANDEMO_SOURCE	:= $(SRCDIR)/$(SOCKETCANDEMO)

CDUP = ..

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

$(STATEDIR)/socketcandemo.get:
	@$(call targetinfo, $@)
	@$(call touch, $@)

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

$(STATEDIR)/socketcandemo.extract:
	@$(call targetinfo, $@)
	@$(call clean, $(SOCKETCANDEMO_DIR))
	cp -rd $(SOCKETCANDEMO_SOURCE) $(SOCKETCANDEMO_DIR)
	@$(call touch, $@)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

SOCKETCANDEMO_PATH	:= PATH=$(CROSS_PATH)
SOCKETCANDEMO_ENV 	:= $(CROSS_ENV)

$(STATEDIR)/socketcandemo.prepare:
	@$(call targetinfo, $@)
	@$(call touch, $@)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/socketcandemo.compile:
	@$(call targetinfo, $@)
	@cd $(SOCKETCANDEMO_DIR) && \
		$(SOCKETCANDEMO_ENV) $(SOCKETCANDEMO_PATH) DIST_DIR=$(PTXDIST_PLATFORMDIR) \
		env \
		DIST_DIR=$(PTXDIST_PLATFORMDIR) CROSS_COMPILE=$(COMPILER_PREFIX) \
		$(MAKE)		
		@$(call touch, $@)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/socketcandemo.install:
	@$(call targetinfo, $@)

	@$(call touch, $@)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/socketcandemo.targetinstall:
	@$(call targetinfo, $@)

	@$(call install_init, socketcandemo)
	@$(call install_fixup,socketcandemo,PRIORITY,optional)
	@$(call install_fixup,socketcandemo,VERSION,$(SOCKETCANDEMO_VERSION))	
	@$(call install_fixup,socketcandemo,SECTION,base)
	@$(call install_fixup,socketcandemo,AUTHOR,"Charline Wueste")
	
#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_copy, socketcandemo, 0, 0, 0755, $(SOCKETCANDEMO_DIR)/socketcandemo, /usr/sbin/socketcandemo)
	@$(call install_finish,socketcandemo)

	@$(call touch, $@)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

socketcandemo_clean:
	rm -rf $(STATEDIR)/socketcandemo.*
	
# vim: syntax=make
