# -*-makefile-*-
# todo: header
#
#
# We provide this package
#
IMAGE_PACKAGES-$(PTXCONF_IMAGE_PRODUCTION_ARTIFACTS_ZIP) += image-production-artifacts-zip
# note: name has to start with "image-" otherwise PTXdist will ignore it

#
# Paths and names
#
IMAGE_PRODUCTION_ARTIFACTS_MODEM_FW_MD5  := 293e9d0aa27fccd875d7d5b119805702
IMAGE_PRODUCTION_ARTIFACTS_ZIP		     := image-production-artifacts-zip
IMAGE_PRODUCTION_ARTIFACTS_ZIP_PATH	     := $(IMAGEDIR)/$(IMAGE_PRODUCTION_ARTIFACTS_ZIP)
IMAGE_PRODUCTION_ARTIFACTS_DOWNLOAD_PATH := wago_intern/artifactory_sources

ifndef PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES

IMAGE_PRODUCTION_ARTIFACTS_HEX_RAW	:= firmware.tar
SVNREV = $(call assert,$(shell ptxd_get_svn_revision | sed -e 's/svn/r/g'),"Error: cannot determine SVN revision. Aborting!")
FWREV = $(call ptx/get-alternative, projectroot, etc/REVISIONS)
FWVER = $(call assert,$(shell cat "$(FWREV)" | sed -e 's/FIRMWARE=/V/g' -e 's/\.//g' -e 's/\x28/_/g' -e 's/\x29//g'), "Error: cannot determine FW version. Aborting!")

NAME_PTXCONF := PFC-G2
ARTIFACTORY_BASE_URL			:= $(call remove_quotes, ${PTXCONF_ARTIFACTORY_BASE_URL})
MODEM_FW_IMAGE_DE := EC25EFAR06A21M4G_20.300.20.300.mfw
MODEM_FW_IMAGE_GLOBAL := EG25GGBR07A08M2G_01.002.01.002.mfw
PROD_ARTIFACTS_MODEM_FW_IMAGE_DE := ${ARTIFACTORY_BASE_URL}/modem-firmware-generic-prod/quectel/EC25E/$(MODEM_FW_IMAGE_DE)
PROD_ARTIFACTS_MODEM_FW_IMAGE_GLOBAL := ${ARTIFACTORY_BASE_URL}/modem-firmware-generic-prod/quectel/EG25G/$(MODEM_FW_IMAGE_GLOBAL)

IMAGE_PRODUCTION_ARTIFACTS_EMMC_HDIMG	:= emmc-wago-production-pfc200v3.hdimg emmc-wago-production-pfc100g2.hdimg

IMAGE_PRODUCTION_ARTIFACTS_ZIP_ARCHIVE = $(IMAGEDIR)/production-artifacts_$(NAME_PTXCONF)_$(FWVER)_$(SVNREV).zip
IMAGE_PRODUCTION_ARTIFACTS_HEX_NAME = firmware_$(FWVER)_$(SVNREV)_development.hex
IMAGE_PRODUCTION_ARTIFACTS_ZIP_IMAGE = production-artifacts_$(NAME_PTXCONF)_*.zip

$(IMAGE_PRODUCTION_ARTIFACTS_ZIP_IMAGE):
	@$(call targetinfo)

	# prepare: copy all necessary production artifacts to images/production-artifacts-zip
	@mkdir -p $(IMAGEDIR)/$(IMAGE_PRODUCTION_ARTIFACTS_ZIP)
	${PTXDIST_WORKSPACE}/scripts/production-helpers/download_modem_fw.sh \
		'${PTXDIST_WORKSPACE}' \
		'$(IMAGE_PRODUCTION_ARTIFACTS_DOWNLOAD_PATH)' \
		'$(PROD_ARTIFACTS_MODEM_FW_IMAGE_DE)' \
		'$(PROD_ARTIFACTS_MODEM_FW_IMAGE_GLOBAL)'
	cp $(IMAGEDIR)/$(IMAGE_PRODUCTION_ARTIFACTS_HEX_RAW) $(IMAGE_PRODUCTION_ARTIFACTS_ZIP_PATH)/$(IMAGE_PRODUCTION_ARTIFACTS_HEX_NAME)

	# copy emmc files
	@for emmc_image in $(IMAGE_PRODUCTION_ARTIFACTS_EMMC_HDIMG) ; do \
		cp $(IMAGEDIR)/$$emmc_image $(IMAGE_PRODUCTION_ARTIFACTS_ZIP_PATH)/$$(sed 's/\(emmc-wago-production-pfc.*\).*\.hdimg/\1_$(FWVER)_$(SVNREV)_development.img/' <<< $$emmc_image); \
	done

	# modem fw files
	cp $(IMAGE_PRODUCTION_ARTIFACTS_DOWNLOAD_PATH)/$(MODEM_FW_IMAGE_DE) $(IMAGE_PRODUCTION_ARTIFACTS_ZIP_PATH)/
	cp $(IMAGE_PRODUCTION_ARTIFACTS_DOWNLOAD_PATH)/$(MODEM_FW_IMAGE_GLOBAL) $(IMAGE_PRODUCTION_ARTIFACTS_ZIP_PATH)/

	# zip artifacts
	cd $(IMAGE_PRODUCTION_ARTIFACTS_ZIP_PATH) && zip -r $(IMAGE_PRODUCTION_ARTIFACTS_ZIP_ARCHIVE) *
	@rm -rf $(IMAGEDIR)/$(IMAGE_PRODUCTION_ARTIFACTS_ZIP)

	@$(call finish)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/image-production-artifacts-zip.clean:
	@$(call targetinfo)
	@$(call clean_pkg, IMAGE_PRODUCTION_ARTIFACTS_ZIP)
	@rm -rf $(IMAGEDIR)/$(IMAGE_PRODUCTION_ARTIFACTS_ZIP)
	@rm -rf $(IMAGEDIR)/production-artifacts_*.zip

endif # PTXCONF_WAGO_TOOLS_BUILD_VERSION_BINARIES

# vim: syntax=make
