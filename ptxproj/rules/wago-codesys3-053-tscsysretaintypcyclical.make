# -*-makefile-*-
# $Id$
#
# Copyright (C) 2013 by WAGO GmbH & Co. KG
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_CDS3_TSCSYSRETAINTYPCYCLICAL) += cds3-tscsysretaintypcyclical

CDS3_TSCSYSRETAINTYPCYCLICAL_VERSION	:= 1.0.1
CDS3_TSCSYSRETAINTYPCYCLICAL           := TscSysRetaintypCyclical
CDS3_TSCSYSRETAINTYPCYCLICAL_DIR       := $(BUILDDIR)/$(CDS3_TSCSYSRETAINTYPCYCLICAL)
CDS3_TSCSYSRETAINTYPCYCLICAL_URL       := file://$(PTXDIST_WORKSPACE)/wago_intern/codesys3-Component/$(CDS3_TSCSYSRETAINTYPCYCLICAL)
CDS3_TSCSYSRETAINTYPCYCLICAL_SRC_DIR   := $(PTXDIST_WORKSPACE)/wago_intern/codesys3-Component/$(CDS3_TSCSYSRETAINTYPCYCLICAL)
CDS3_TSCSYSRETAINTYPCYCLICAL_SRC       := $(CDS3_TSCSYSRETAINTYPCYCLICAL_SRC_DIR)/$(CDS3_TSCSYSRETAINTYPCYCLICAL)
CDS3_TSCSYSRETAINTYPCYCLICAL_BIN       := lib$(CDS3_TSCSYSRETAINTYPCYCLICAL).so.$(CDS3_TSCSYSRETAINTYPCYCLICAL_VERSION)

CDS3_TSCSYSRETAINTYPCYCLICAL_PACKAGE_NAME := cds3-tscsysretaintypcyclical_$(CDS3_TSCSYSRETAINTYPCYCLICAL_VERSION)_$(PTXDIST_IPKG_ARCH_STRING)
CDS3_TSCSYSRETAINTYPCYCLICAL_PLATFORMCONFIGPACKAGEDIR := $(PTXDIST_PLATFORMCONFIGDIR)/packages
CDS3_TSCSYSRETAINTYPCYCLICAL_PACKAGE_DIR := $(PTXDIST_TEMPDIR)/package/$(CDS3_TSCSYSRETAINTYPCYCLICAL_PACKAGE_NAME)

#CDS3_IODRVDAL_CMP_INCLUDE:=$(PLCLINUXRT_V3_DIR)/Components/
#CDS3_IODRVDAL_PLATFORM_INCLUDE:=$(PLCLINUXRT_V3_DIR)/Platforms/Linux/

# ----------------------------------------------------------------------------
# Get
# ----------------------------------------------------------------------------

$(STATEDIR)/cds3-tscsysretaintypcyclical.get:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

$(STATEDIR)/cds3-tscsysretaintypcyclical.extract:
	@$(call targetinfo)
	mkdir -p $(CDS3_TSCSYSRETAINTYPCYCLICAL_DIR)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
 	# WAGO_TOOLS_BUILD_VERSION_TRUNK | WAGO_TOOLS_BUILD_VERSION_RELEASE

#normally this is needed to use but the old schroot does not have unzip so we have to go a workaround via tar.gz
	rsync -a --exclude=.svn/ \
		--exclude=".*" \
		--exclude="*.d" \
		--exclude="*.o" \
		--exclude="*.pdf"  \
		--exclude="*tar.bz2" \
		$(CDS3_TSCSYSRETAINTYPCYCLICAL_SRC_DIR)/ $(CDS3_TSCSYSRETAINTYPCYCLICAL_DIR)/

#	$(call patchin, CDS3_IODRVDAL)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------


$(STATEDIR)/cds3-tscsysretaintypcyclical.prepare:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	$(MAKE) -C $(CDS3_TSCSYSRETAINTYPCYCLICAL_DIR) SYSROOT=$(PTXCONF_SYSROOT_TARGET) itf
	$(MAKE) -C $(CDS3_TSCSYSRETAINTYPCYCLICAL_DIR) SYSROOT=$(PTXCONF_SYSROOT_TARGET) dep
endif
	@$(call touch)


# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------
CDS3_TSCSYSRETAINTYPCYCLICAL_PATH      := PATH=$(CROSS_PATH)
CDS3_TSCSYSRETAINTYPCYCLICAL_MAKE_ENV  := $(CROSS_ENV)
CDS3_TSCSYSRETAINTYPCYCLICAL_MAKE_OPT  := CC=$(CROSS_CC)

$(STATEDIR)/cds3-tscsysretaintypcyclical.compile:
	@$(call targetinfo)
ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	$(call world/compile, CDS3_TSCSYSRETAINTYPCYCLICAL)
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

TSCSYSRETAINTYPCYCLICAL_SYSROOT_INCLUDES= $(PTXCONF_SYSROOT_TARGET)/usr/include/TscSysRetaintypCyclical
$(STATEDIR)/cds3-tscsysretaintypcyclical.install:
	@$(call targetinfo)

	@mkdir -p $(TSCSYSRETAINTYPCYCLICAL_SYSROOT_INCLUDES)

ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES
	# WAGO_TOOLS_BUILD_VERSION_TRUNK | WAGO_TOOLS_BUILD_VERSION_RELEASE
	@cp $(CDS3_TSCSYSRETAINTYPCYCLICAL_DIR)/*.h $(TSCSYSRETAINTYPCYCLICAL_SYSROOT_INCLUDES)/
	@cp $(CDS3_TSCSYSRETAINTYPCYCLICAL_DIR)/*Itf.h $(PTXCONF_SYSROOT_TARGET)/usr/include/codesys3/
ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_RELEASE
	@cd $(CDS3_TSCSYSRETAINTYPCYCLICAL_DIR) && tar cvzf $(CDS3_TSCSYSRETAINTYPCYCLICAL_PLATFORMCONFIGPACKAGEDIR)/$(CDS3_TSCSYSRETAINTYPCYCLICAL_PACKAGE_NAME).tgz *.h
endif
else
	#PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES - Install header from archive
	@tar -xzvf $(CDS3_TSCSYSRETAINTYPCYCLICAL_PLATFORMCONFIGPACKAGEDIR)/$(CDS3_TSCSYSRETAINTYPCYCLICAL_PACKAGE_NAME).tgz -C $(TSCSYSRETAINTYPCYCLICAL_SYSROOT_INCLUDES)
endif
	@$(call touch)


# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/cds3-tscsysretaintypcyclical.targetinstall:
	@$(call targetinfo)
	@$(call install_init, cds3-tscsysretaintypcyclical)

	@$(call install_fixup,cds3-tscsysretaintypcyclical,PRIORITY,optional)
	@$(call install_fixup,cds3-tscsysretaintypcyclical,SECTION,base)
	@$(call install_fixup,cds3-tscsysretaintypcyclical,AUTHOR,"WAGO")
	@$(call install_fixup,cds3-tscsysretaintypcyclical,DESCRIPTION,missing)

ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES

	# Extract precompiled binaries from archive
	mkdir -p $(CDS3_TSCSYSRETAINTYPCYCLICAL_PACKAGE_DIR)
	cd $(CDS3_TSCSYSRETAINTYPCYCLICAL_PACKAGE_DIR) && \
	ar -xov $(CDS3_TSCSYSRETAINTYPCYCLICAL_PLATFORMCONFIGPACKAGEDIR)/$(CDS3_TSCSYSRETAINTYPCYCLICAL_PACKAGE_NAME).ipk
	@$(call install_archive, cds3-tscsysretaintypcyclical, 0, 0, $(CDS3_TSCSYSRETAINTYPCYCLICAL_PACKAGE_DIR)/data.tar.gz, )
else
	# WAGO_TOOLS_BUILD_VERSION_TRUNK | WAGO_TOOLS_BUILD_VERSION_RELEASE

	@$(call install_copy, cds3-tscsysretaintypcyclical, 0, 0, 0750, $(CDS3_TSCSYSRETAINTYPCYCLICAL_DIR)/$(CDS3_TSCSYSRETAINTYPCYCLICAL_BIN), /usr/lib/$(CDS3_TSCSYSRETAINTYPCYCLICAL_BIN))
	@$(call install_link, cds3-tscsysretaintypcyclical, ./$(CDS3_TSCSYSRETAINTYPCYCLICAL_BIN), /usr/lib/lib$(CDS3_TSCSYSRETAINTYPCYCLICAL).so);
	@$(call install_link, cds3-tscsysretaintypcyclical, ../$(CDS3_TSCSYSRETAINTYPCYCLICAL_BIN), /usr/lib/cds3-custom-components/lib$(CDS3_TSCSYSRETAINTYPCYCLICAL).so);
#	@$(call install_copy, cds3-tscsysretaintypcyclical, 0, 0, 0644, $(CDS3_TSCSYSRETAINTYPCYCLICAL_DIR)/$(CDS3_TSCSYSRETAINTYPCYCLICAL).cfg, $(PTXCONF_CDS3_PLCCONFIGDIR)/$(CDS3_TSCSYSRETAINTYPCYCLICAL).cfg, n)

	@$(call install_alternative, cds3-tscsysretaintypcyclical, 0, 0, 0644, /etc/codesys3.d/SysRetaintypCyclical.cfg)

endif
	@$(call install_finish,cds3-tscsysretaintypcyclical)
ifdef PTXCONF_WAGO_TOOLS_BUILD_VERSION_RELEASE
	# Backup binaries in configs/@platform@/packages/
	cp $(PKGDIR)/$(CDS3_TSCSYSRETAINTYPCYCLICAL_PACKAGE_NAME).ipk $(CDS3_TSCSYSRETAINTYPCYCLICAL_PLATFORMCONFIGPACKAGEDIR)/
endif
	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/cds3-tscsysretaintypcyclical.clean:
	rm -rf $(STATEDIR)/cds3-tscsysretaintypcyclical.*
	rm -rf $(PKGDIR)/cds3-tscsysretaintypcyclical_*
	rm -rf $(CDS3_TSCSYSRETAINTYPCYCLICAL_DIR)
