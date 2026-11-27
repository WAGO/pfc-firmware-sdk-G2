# -*-makefile-*-
#
# Copyright (C) 2014 by WAGO GmbH & Co. KG
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_WAGO_TOUCHWBM) += wago-touchwbm

#
# Paths and names
#
WAGO_TOUCHWBM_VERSION	:= trunk
WAGO_TOUCHWBM		:= WagoWBM-$(WAGO_TOUCHWBM_VERSION)
WAGO_TOUCHWBM_SUFFIX	:= zip
WAGO_TOUCHWBM_MD5	= $(shell echo "fetching checksum of touchwbm" && wget --timeout=1 -q -O - "$$@" http://svsv01003.wago.local/wbm/$(WAGO_TOUCHWBM).$(WAGO_TOUCHWBM_SUFFIX).md5 | sed -e 's/*$(WAGO_TOUCHWBM).$(WAGO_TOUCHWBM_SUFFIX)//g')
WAGO_TOUCHWBM_URL	:= http://svsv01003.wago.local/wbm/$(WAGO_TOUCHWBM).$(WAGO_TOUCHWBM_SUFFIX)
WAGO_TOUCHWBM_SOURCE	:= $(SRCDIR)/$(WAGO_TOUCHWBM).$(WAGO_TOUCHWBM_SUFFIX)
WAGO_TOUCHWBM_DIR		:= $(BUILDDIR)/$(WAGO_TOUCHWBM)
WAGO_TOUCHWBM_LICENSE	:= unknown

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

#$(WAGO_TOUCHWBM_SOURCE):
#	@$(call targetinfo)
#	@$(call get, WAGO_TOUCHWBM)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------
$(STATEDIR)/wago-touchwbm.prepare:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/wago-touchwbm.compile:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/wago-touchwbm.install:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/wago-touchwbm.targetinstall:
	@$(call targetinfo)

	@$(call install_init, wago-touchwbm)
	@$(call install_fixup, wago-touchwbm,PRIORITY,optional)
	@$(call install_fixup, wago-touchwbm,SECTION,base)
	@$(call install_fixup, wago-touchwbm,AUTHOR,"WAGO GmbH \& Co. KG")
	@$(call install_fixup, wago-touchwbm,DESCRIPTION,missing)

	@$(call install_copy, wago-touchwbm, 0, 0, 0755, $(WAGO_TOUCHWBM_DIR)/app.js, /var/www/WagoWBM/app.js)
	@$(call install_copy, wago-touchwbm, 0, 0, 0755, $(WAGO_TOUCHWBM_DIR)/index.html, /var/www/WagoWBM/index.html)
	@$(call install_tree, wago-touchwbm, 0, 0, $(WAGO_TOUCHWBM_DIR)/resources, /var/www/WagoWBM/resources)
	$(call install_link, wago-touchwbm, /var/www/WagoWBM, /var/www/app);


	@$(call install_finish, wago-touchwbm)

	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/wago-touchwbm.clean:
	@$(call targetinfo)
	@$(shell rm src/$(WAGO_TOUCHWBM).$(WAGO_TOUCHWBM_SUFFIX))
	@$(call clean_pkg, WAGO_TOUCHWBM)

vim: syntax=make
