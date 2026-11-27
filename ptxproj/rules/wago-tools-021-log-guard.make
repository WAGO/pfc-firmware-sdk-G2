# -*-makefile-*-
#
# Copyright (C) 2026 WAGO GmbH & Co. KG
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_WAGO_LOG_GUARD) += wago-log-guard
WAGO_LOG_GUARD_VERSION  := 1.0.0
WAGO_LOG_GUARD_LICENSE	:= MPL-2.0


# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/wago-log-guard.targetinstall:
	@$(call targetinfo)

	@$(call install_init, wago-log-guard)
	@$(call install_fixup,wago-log-guard,PRIORITY,optional)
	@$(call install_fixup,wago-log-guard,SECTION,base)
	@$(call install_fixup,wago-log-guard,AUTHOR,"WAGO GmbH \& Co. KG")
	@$(call install_fixup,wago-log-guard,DESCRIPTION,missing)

	@$(call install_alternative, wago-log-guard, 0, 0, 0755, /usr/sbin/wago-log-guard.sh)

	@$(call install_finish,wago-log-guard)
	@$(call touch)

# vim: syntax=make
