# -*-makefile-*-
#
# Copyright (C) 2015 Dr. Neuhaus Telekommunikation GmbH, Hamburg Germany, 
# Oliver Graute <oliver.gra...@neuhaus.de>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_SSCEP) += sscep

#
# Paths and names
#
SSCEP_VERSION  := 0.9.1
SSCEP_MD5      := 47b0670de6ac4c6c5baa596adec146bb
SSCEP          := sscep-$(SSCEP_VERSION)
SSCEP_SUFFIX   := tar.gz
SSCEP_URL      := https://github.com/certnanny/sscep/archive/v$(SSCEP_VERSION).$(SSCEP_SUFFIX)
SSCEP_SOURCE   := $(SRCDIR)/$(SSCEP).$(SSCEP_SUFFIX)
SSCEP_DIR      := $(BUILDDIR)/$(SSCEP)
SSCEP_LICENSE  := OpenSSL License, SSLeay, OpenOSP
SSCEP_DEVPKG   := NO


# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

SSCEP_CONF_TOOL := autoconf

SSCEP_CONF_OPT := $(CROSS_AUTOCONF_USR)

$(STATEDIR)/sscep.prepare:
	@$(call targetinfo)
	@$(call clean, $(SSCEP_DIR)/config.cache)
	cd $(SSCEP_DIR) && \
	./bootstrap.sh $(SSCEP_CONF_OPT) && \
        ./configure $(SSCEP_CONF_OPT)
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/sscep.compile:
	@$(call targetinfo)
	@$(call world/compile, SSCEP)
	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/sscep.targetinstall:
	@$(call targetinfo)

	@$(call install_init, sscep)
	@$(call install_fixup, sscep,PRIORITY,optional)
	@$(call install_fixup, sscep,SECTION,base)
	@$(call install_fixup, sscep,AUTHOR,"<oliver.gra...@neuhaus.de>")
	@$(call install_fixup, sscep,DESCRIPTION,missing)

	@$(call install_copy, sscep, 0, 0, 0750, $(SSCEP_DIR)/sscep, /usr/bin/sscep)
	@$(call install_copy, sscep, 0, 0, 0640, $(SSCEP_DIR)/sscep.conf, /etc/sscep/sscep.conf)

	@$(call install_finish, sscep)

	@$(call touch)

# vim: syntax=make
