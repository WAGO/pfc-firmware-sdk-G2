# -*-makefile-*-
#
# Copyright (C) 2004 by Robert Schwebel
#                       Marc Kleine-Budde <kleine-budde@gmx.de>
#               2005-2008 by Marc Kleine-Budde <mkl@pengutronix.de>, Pengutronix
#           (C) 2010 by Michael Olbrich <m.olbrich@pengutronix.de>
#
# For further information about the PTXdist project and license conditions
# see the README file.
#

#
# We provide this package
#
PACKAGES-$(PTXCONF_GCCLIBS) += gcclibs

ifdef PTXCONF_GCCLIBS
GCCLIBS_VERSION	:= $(or $(call ptx/force-sh, $(CROSS_CC) -dumpversion),unknown)
endif
# for license information
-include $(PTXDIST_PLATFORMDIR)/selected_toolchain/../share/compliance/gcclibs.make

# ----------------------------------------------------------------------------
# Target-Install
# ----------------------------------------------------------------------------

$(STATEDIR)/gcclibs.targetinstall:
	@$(call targetinfo)

	@$(call install_init, gcclibs)
	@$(call install_fixup, gcclibs,PRIORITY,optional)
	@$(call install_fixup, gcclibs,SECTION,base)
	@$(call install_fixup, gcclibs,AUTHOR,"Robert Schwebel <r.schwebel@pengutronix.de>")
	@$(call install_fixup, gcclibs,DESCRIPTION,missing)

ifdef PTXCONF_GCCLIBS_GCC_S
	@$(call install_copy_toolchain_lib, gcclibs, libgcc_s.so.1)
endif

ifdef PTXCONF_GCCLIBS_CXX
	@$(call install_copy_toolchain_lib, gcclibs, libstdc++.so)
endif

ifdef PTXCONF_GCCLIBS_ATOMIC
	@$(call install_copy_toolchain_lib, gcclibs, libatomic.so)
endif

ifdef PTXCONF_GCCLIBS_GCJ
	@$(call install_copy_toolchain_lib, gcclibs, libgcj.so)
endif

ifdef PTXCONF_GCCLIBS_GFORTRAN
	@$(call install_copy_toolchain_lib, gcclibs, libgfortran.so)
endif

ifdef PTXCONF_GCCLIBS_GOMP
	@$(call install_copy_toolchain_lib, gcclibs, libgomp.so)
endif

ifdef PTXCONF_ARCH_X86
# the libarary does not exist on other architectures
ifdef PTXCONF_GCCLIBS_QUADMATH
	@$(call install_copy_toolchain_lib, gcclibs, libquadmath.so)
endif
endif

ifdef PTXCONF_GCCLIBS_LIBASAN
	@$(call install_copy_toolchain_lib, gcclibs, libasan.so)
endif

ifdef PTXCONF_GCCLIBS_LIBLSAN
	@$(call install_copy_toolchain_lib, gcclibs, liblsan.so)
endif

ifdef PTXCONF_GCCLIBS_LIBTSAN
	@$(call install_copy_toolchain_lib, gcclibs, libtsan.so)
endif

ifdef PTXCONF_GCCLIBS_LIBUBSAN
	@$(call install_copy_toolchain_lib, gcclibs, libubsan.so)
endif

	@$(call install_copy, gcclibs, 0, 0, 0644, \
		$(PTXDIST_WORKSPACE)/projectroot/usr/share/licenses/license.gcclibs_$(GCCLIBS_VERSION).txt, \
		/usr/share/licenses/oss/license.gcclibs_$(GCCLIBS_VERSION).txt)

	@$(call install_finish, gcclibs)

	@$(call touch)

# vim: syntax=make
