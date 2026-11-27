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
PACKAGES-$(PTXCONF_AO_PWM_DRV) += ao_pwm_drv

#
# Paths and names and versions
#
AO_PWM_DRV_VERSION	:= 1
AO_PWM_DRV		:= ao_pwm_drv-$(AO_PWM_DRV_VERSION)
AO_PWM_DRV_URL		:= lndir://$(PTXDIST_WORKSPACE)/local_src/$(AO_PWM_DRV)
AO_PWM_DRV_DIR		:= $(BUILDDIR)/$(AO_PWM_DRV)
AO_PWM_DRV_LICENSE	:= unknown

ifdef PTXCONF_AO_PWM_DRV
$(STATEDIR)/kernel.targetinstall.post: $(STATEDIR)/ao_pwm_drv.targetinstall
endif

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

$(STATEDIR)/ao_pwm_drv.prepare:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/ao_pwm_drv.compile:
	@$(call targetinfo)
	$(KERNEL_PATH) $(KERNEL_ENV) $(MAKE) $(KERNEL_MAKEVARS) \
		-C $(KERNEL_DIR) \
		M=$(AO_PWM_DRV_DIR) \
		modules
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/ao_pwm_drv.install:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/ao_pwm_drv.targetinstall:
	@$(call targetinfo)
	$(KERNEL_PATH) $(KERNEL_ENV) $(MAKE) $(KERNEL_MAKEVARS) \
		-C $(KERNEL_DIR) \
		M=$(AO_PWM_DRV_DIR) \
		modules_install
	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

#$(STATEDIR)/ao_pwm_drv.clean:
#	@$(call targetinfo)
#	@$(call clean_pkg, AO_PWM_DRV)

# vim: syntax=make
