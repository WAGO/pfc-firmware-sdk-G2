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
PACKAGES-$(PTXCONF_MAX14906_DRV) += max14906_drv

#
# Paths and names and versions
#
MAX14906_DRV_VERSION	:= 1.0
MAX14906_DRV		:= max14906_drv-$(MAX14906_DRV_VERSION)
MAX14906_DRV_URL		:= lndir://local_src/max14906_drv
MAX14906_DRV_DIR		:= $(BUILDDIR)/$(MAX14906_DRV)
MAX14906_DRV_LICENSE	:= unknown

ifneq ($(filter $(if $(PTX_COLLECTION),y,y m),$(PTXCONF_MAX14906_DRV)),)
$(STATEDIR)/kernel.targetinstall.post: $(STATEDIR)/max14906_drv.targetinstall
endif

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

MAX14906_DRV_WRAPPER_BLACKLIST = $(KERNEL_WRAPPER_BLACKLIST)

MAX14906_DRV_CONF_TOOL := NO

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/max14906_drv.compile:
	@$(call targetinfo)
	$(KERNEL_PATH) $(KERNEL_ENV) $(MAKE) $(KERNEL_MAKEVARS) \
		-C $(KERNEL_DIR) \
		M=$(MAX14906_DRV_DIR) \
		modules
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/max14906_drv.install:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/max14906_drv.targetinstall:
	@$(call targetinfo)
	$(KERNEL_PATH) $(KERNEL_ENV) $(MAKE) $(KERNEL_MAKEVARS) \
		-C $(KERNEL_DIR) \
		M=$(MAX14906_DRV_DIR) \
		modules_install
	@$(call touch)

# vim: syntax=make
