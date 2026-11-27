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
PACKAGES-$(PTXCONF_HW_EVENT_LISTENER) += hw_event_listener

#
# Paths and names
#
HW_EVENT_LISTENER_VERSION	:= 1
HW_EVENT_LISTENER_MD5		:=
HW_EVENT_LISTENER		:= hw_event_listener
HW_EVENT_LISTENER_URL		:= file://$(PTXDIST_WORKSPACE)/wago_intern/tools/TP600-Produktion/$(HW_EVENT_LISTENER)
HW_EVENT_LISTENER_DIR		:= $(BUILDDIR)/$(HW_EVENT_LISTENER)
HW_EVENT_LISTENER_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

#$(STATEDIR)/hw_event_listener.extract:
#	@$(call targetinfo)
#	@$(call clean, $(HW_EVENT_LISTENER_DIR))
#	@$(call extract, HW_EVENT_LISTENER)
#	@$(call patchin, HW_EVENT_LISTENER)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

#HW_EVENT_LISTENER_PATH	:= PATH=$(CROSS_PATH)
HW_EVENT_LISTENER_CONF_TOOL	:= NO
HW_EVENT_LISTENER_MAKE_ENV	:= $(CROSS_ENV)

#$(STATEDIR)/hw_event_listener.prepare:
#	@$(call targetinfo)
#	@$(call world/prepare, HW_EVENT_LISTENER)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

#$(STATEDIR)/hw_event_listener.compile:
#	@$(call targetinfo)
#	@$(call world/compile, HW_EVENT_LISTENER)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

#$(STATEDIR)/hw_event_listener.install:
#	@$(call targetinfo)
#	@$(call world/install, HW_EVENT_LISTENER)
#	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/hw_event_listener.targetinstall:
	@$(call targetinfo)

	@$(call install_init, hw_event_listener)
	@$(call install_fixup, hw_event_listener,PRIORITY,optional)
	@$(call install_fixup, hw_event_listener,SECTION,base)
	@$(call install_fixup, hw_event_listener,AUTHOR,"<elrest>")
	@$(call install_fixup, hw_event_listener,DESCRIPTION,missing)

#
# TODO: Add here all files that should be copied to the target
# Note: Add everything before(!) call to macro install_finish
#
	@$(call install_copy, hw_event_listener, 0, 0, 0755, $(HW_EVENT_LISTENER_DIR)/hw_event_listener, /usr/bin/hw_event_listener)

	@$(call install_finish, hw_event_listener)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/hw_event_listener.clean:
	@$(call targetinfo)
	@-cd $(HW_EVENT_LISTENER_DIR) && \
		$(HW_EVENT_LISTENER_MAKE_ENV) $(HW_EVENT_LISTENER_PATH) $(MAKE) clean
	@$(call clean_pkg, HW_EVENT_LISTENER)

# vim: syntax=make
