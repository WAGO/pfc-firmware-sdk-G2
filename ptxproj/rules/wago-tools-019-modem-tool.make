# -*-makefile-*-
#
# Copyright (C) 2018 by <TBi>
#
# See CREDITS for details about who has contributed to this project.
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_MODEM_EVAL_TOOL) += modem-eval-tool

#
# Paths and names
#
MODEM_EVAL_TOOL_VERSION			:= 0.0.1
MODEM_EVAL_TOOL_NAME			:= modem-eval-tool
MODEM_EVAL_TOOL					:= $(MODEM_EVAL_TOOL_NAME)
MODEM_EVAL_TOOL_SRC_DIR			:= $(PTXDIST_WORKSPACE)/wago_intern/utils/$(MODEM_EVAL_TOOL)

# ----------------------------------------------------------------------------
# Extract
# ----------------------------------------------------------------------------

$(STATEDIR)/$(MODEM_EVAL_TOOL).extract:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Prepare
# ----------------------------------------------------------------------------

$(STATEDIR)/$(MODEM_EVAL_TOOL).prepare:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Compile
# ----------------------------------------------------------------------------

$(STATEDIR)/$(MODEM_EVAL_TOOL).compile:
	@$(call targetinfo)
	@cd $(MODEM_EVAL_TOOL_SRC_DIR) && \
		$(CROSS_ENV) $(MAKE) SYSROOT=$(PTXDIST_SYSROOT_TARGET)
	@$(call touch)

# ----------------------------------------------------------------------------
# Install
# ----------------------------------------------------------------------------

$(STATEDIR)/$(MODEM_EVAL_TOOL).install:
	@$(call targetinfo)
	@$(call touch)

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/$(MODEM_EVAL_TOOL).targetinstall:
	@$(call targetinfo)
	@$(call install_init, $(MODEM_EVAL_TOOL))

	@$(call install_fixup, $(MODEM_EVAL_TOOL), PRIORITY, optional)
	@$(call install_fixup, $(MODEM_EVAL_TOOL), SECTION, base)
	@$(call install_fixup, $(MODEM_EVAL_TOOL), AUTHOR, "<TBi>")
	@$(call install_fixup, $(MODEM_EVAL_TOOL), DESCRIPTION, missing)

	@$(call install_copy, $(MODEM_EVAL_TOOL), 0, 0, 0755, /etc/$(MODEM_EVAL_TOOL))
	@$(call install_copy, $(MODEM_EVAL_TOOL), 0, 0, 0644, $(MODEM_EVAL_TOOL_SRC_DIR)/config_files/parameter_file.txt, /etc/$(MODEM_EVAL_TOOL)/parameter_file.txt)
	@$(call install_copy, $(MODEM_EVAL_TOOL), 0, 0, 0644, $(MODEM_EVAL_TOOL_SRC_DIR)/config_files/mapping_file.txt, /etc/$(MODEM_EVAL_TOOL)/mapping_file.txt)
	@$(call install_copy, $(MODEM_EVAL_TOOL), 0, 0, 0755, $(MODEM_EVAL_TOOL_SRC_DIR)/$(MODEM_EVAL_TOOL), /usr/bin/$(MODEM_EVAL_TOOL))

	@$(call install_finish, $(MODEM_EVAL_TOOL))
	@$(call touch)

# ----------------------------------------------------------------------------
# Clean
# ----------------------------------------------------------------------------

$(STATEDIR)/$(MODEM_EVAL_TOOL).clean:
	@$(call targetinfo)
	@$(call world/clean, MODEM_EVAL_TOOL)
	@cd $(MODEM_EVAL_TOOL_SRC_DIR) && \
		$(MAKE) clean
	@$(call clean_pkg, MODEM_EVAL_TOOL)
	@rm -rf $(ROOTDIR)/etc/$(MODEM_EVAL_TOOL)
	rm -f $(ROOTDIR)/usr/bin/$(MODEM_EVAL_TOOL)

# vim: syntax=make

