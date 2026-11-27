# -*-makefile-*-
#
# Copyright (C) 2023 by <elrest GmbH>
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_TERMINATION_RES_SWITCH_DRV) += termination_res_switch_drv

#
# Paths and names and versions
#
TERMINATION_RES_SWITCH_DRV_VERSION	:= 1.0
TERMINATION_RES_SWITCH_DRV		:= termination_res_switch_drv-$(TERMINATION_RES_SWITCH_DRV_VERSION)
TERMINATION_RES_SWITCH_DRV_URL		:= lndir://local_src/termination_res_switch_drv
TERMINATION_RES_SWITCH_DRV_DIR		:= $(BUILDDIR)/$(TERMINATION_RES_SWITCH_DRV)
TERMINATION_RES_SWITCH_DRV_LICENSE	:= unknown

ifneq ($(filter $(if $(PTX_COLLECTION),y,y m),$(PTXCONF_TERMINATION_RES_SWITCH_DRV)),)
$(STATEDIR)/kernel.targetinstall.post: $(STATEDIR)/termination_res_switch_drv.targetinstall
endif

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

TERMINATION_RES_SWITCH_DRV_WRAPPER_BLACKLIST = $(KERNEL_WRAPPER_BLACKLIST)

TERMINATION_RES_SWITCH_DRV_CONF_TOOL := NO

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/termination_res_switch_drv.compile:
	@$(call targetinfo)
	$(KERNEL_PATH) $(KERNEL_ENV) $(MAKE) $(KERNEL_MAKEVARS) \
		-C $(KERNEL_DIR) \
		M=$(TERMINATION_RES_SWITCH_DRV_DIR) \
		modules
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/termination_res_switch_drv.install:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/termination_res_switch_drv.targetinstall:
	@$(call targetinfo)
	$(KERNEL_PATH) $(KERNEL_ENV) $(MAKE) $(KERNEL_MAKEVARS) \
		-C $(KERNEL_DIR) \
		M=$(TERMINATION_RES_SWITCH_DRV_DIR) \
		modules_install
	@$(call touch)

# vim: syntax=make
