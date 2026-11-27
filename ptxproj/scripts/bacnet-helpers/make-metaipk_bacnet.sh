#!/usr/bin/env bash

# Build repo for installing BACnet on pfc firmware
#
# WAGO GmbH & Co. KG

# Arguments:
while [[ $# -gt 0 ]]; do
  case $1 in
    -v|--version)
      BACNET_VERSION="$2"
      ;;
    -r|--revision)
      BACNET_REV="$2"
      ;;
    -u|--url)
      PTXCONF_OPKG_OPKG_CONF_URL="$2"
      ;;
    --isarm64)
      IS_ARM64="$2"
      ;;
    --libwebsockets)
      WITH_LIBWEBSOCKETS="$2"
      ;;
    --libbacnetstack)
      WITH_BACNETSTACK="$2"
      ;;
    --libbacnet)
      WITH_LIBBACNET="$2"
      ;;
    --libbacnetconfig)
      WITH_BACNETCONFIG="$2"
      ;;
    --cds3tsciobacnet)
      WITH_TSCIOBACNET="$2"
      ;;
    --cds3iodrvbacnet)
      WITH_IODRVBACNET="$2"
      ;;
    --wbmbacnet)
      WITH_WBMBACNET="$2"
      ;;
    --bacnetnative)
      WITH_BACNETNATIVE="$2"
      ;;
    --ppbacnet)
      WITH_PPBACNET="$2"
      ;;
    --pcaplog)
      WITH_PCAPLOG="$2"
      ;;
    --wbmdiagnostic)
      WITH_WBMDIAGNOSTIC="$2"
      ;;
    -d|--wdddir)
      WDDDIR="$2"
      ;;
    -m|--wdmdir)
      WDMDIR="$2"
      ;;
    -*|--*)
      echo "!!! Unknown option $1"
      exit 1
      ;;
  esac
  shift # past argument
  shift # past value
done

if [ -z "$WITH_LIBWEBSOCKETS" ] || \
   [ -z "$WITH_BACNETSTACK" ] || \
   [ -z "$WITH_LIBBACNET" ] || \
   [ -z "$WITH_BACNETCONFIG" ] || \
   [ -z "$WITH_TSCIOBACNET" ] || \
   [ -z "$WITH_IODRVBACNET" ] || \
   [ -z "$WITH_WBMBACNET" ] || \
   [ -z "$WITH_BACNETNATIVE" ] || \
   [ -z "$WITH_PPBACNET" ] || \
   [ -z "$WITH_PCAPLOG" ] || \
   [ -z "$WITH_WBMDIAGNOSTIC" ]; then
  echo "!!! Missing value for one or more packages"
  exit 1
fi

# Prepare URL for sed ()
PTXCONF_OPKG_OPKG_CONF_URL_SED=${PTXCONF_OPKG_OPKG_CONF_URL//$'/'/$'\/'}

# PTXdist defines:
PTXPROJ=$(pwd)
PTX_WORKSPACE="$PTXDIST_WORKSPACE"
PTX_PLATFORMDIR="$PTXDIST_PLATFORMDIR"

# Local defines:
BUILD_DIR=$PTXDIST_PLATFORMDIR/packages/
FW_VERSION=$(cat  $PTXDIST_WORKSPACE/projectroot/etc/REVISIONS | grep "FIRMWARE=" | cut -d= -f2 | sed -e 's/(/_/g;s/)//g')

if [ "$WITH_LIBWEBSOCKETS" = "y" ]; then
  LIB_WEBSOCKETS_IPK=$(ls $PTXDIST_PLATFORMDIR/packages | grep libwebsockets_ | cut -f2)
  if [ "$LIB_WEBSOCKETS_IPK" = "" ]; then
    echo !!! LIB_WEBSOCKETS_IPK not found
    exit 1
  fi
fi

if [ "$WITH_BACNETSTACK" = "y" ]; then
  LIB_BACNET_STACK_IPK=$(ls $PTXDIST_PLATFORMDIR/packages | grep libbacnetstack_ | cut -f2)
  if [ "$LIB_BACNET_STACK_IPK" = "" ]; then
    echo !!! LIB_BACNET_STACK_IPK not found
    exit 1
  fi
fi

if [ "$WITH_LIBBACNET" = "y" ]; then
  LIB_BACNET_IPK=$(ls $PTXDIST_PLATFORMDIR/packages | grep libbacnet_ | cut -f2)
  if [ "$LIB_BACNET_IPK" = "" ]; then
    echo !!! LIB_BACNET_IPK not found
    exit 1
  fi
fi

if [ "$WITH_BACNETCONFIG" = "y" ]; then
  LIB_BACNET_CONFIG_IPK=$(ls $PTXDIST_PLATFORMDIR/packages | grep libbacnetconfig_ | cut -f2 )
  if [ "$LIB_BACNET_CONFIG_IPK" = "" ]; then
    echo !!! LIB_BACNET_CONFIG_IPK not found
    exit 1
  fi
fi

if [ "$WITH_TSCIOBACNET" = "y" ]; then
  CDS3_TSCIO_BACNET_IPK=$(ls $PTXDIST_PLATFORMDIR/packages | grep cds3-tsciobacnet_ | cut -f2 )
  if [ "$CDS3_TSCIO_BACNET_IPK" = "" ]; then
    echo !!! CDS3_TSCIO_BACNET_IPK not found
    exit 1
  fi
fi

if [ "$WITH_IODRVBACNET" = "y" ]; then
  CDS3_IODRV_BACNET_IPK=$(ls $PTXDIST_PLATFORMDIR/packages | grep cds3-iodrvbacnet_ | cut -f2 )
  if [ "$CDS3_IODRV_BACNET_IPK" = "" ]; then
    echo !!! CDS3_IODRV_BACNET_IPK not found
    exit 1
  fi
fi

if [ "$WITH_WBMBACNET" = "y" ]; then
  WAGO_NG_PLUGIN_BACNET_IPK=$(ls $PTXDIST_PLATFORMDIR/packages | grep wbm-ng-plugin-bacnet_ | cut -f2 )
  if [ "$WAGO_NG_PLUGIN_BACNET_IPK" = "" ]; then
    echo !!! WAGO_NG_PLUGIN_BACNET_IPK not found
    exit 1
  fi
fi

if [ "$WITH_BACNETNATIVE" = "y" ]; then
  BACNET_NATIVE_IPK=$(ls $PTXDIST_PLATFORMDIR/packages | grep bacnetnative_ | cut -f2 )
  if [ "$BACNET_NATIVE_IPK" = "" ]; then
    echo !!! BACNET_NATIVE_IPK not found
    exit 1
  fi
fi

if [ "$WITH_PPBACNET" = "y" ]; then
  PP_BACNET_IPK=$(ls $PTXDIST_PLATFORMDIR/packages | grep pp-bacnet_ | cut -f2 )
  if [ "$PP_BACNET_IPK" = "" ]; then
    echo !!! PP_BACNET_IPK not found
    exit 1
  fi

  if [ -z "$WDDDIR" ] || [ -z "$WDMDIR" ]; then
    echo "!!! Wdm or Wdd path not found"
    exit 1
  fi
fi

if [ "$WITH_PCAPLOG" = "y" ]; then
  PCAP_LOG_IPK=$(ls $PTXDIST_PLATFORMDIR/packages | grep pcap-log_ | cut -f2 )
  if [ "$PCAP_LOG_IPK" = "" ]; then
    echo !!! PCAP_LOG_IPK not found
    exit 1
  fi
fi

if [ "$WITH_WBMDIAGNOSTIC" = "y" ]; then
  WAGO_NG_PLUGIN_DIAGNOSTIC_IPK=$(ls $PTXDIST_PLATFORMDIR/packages | grep wbm-ng-plugin-diagnostic_ | cut -f2 )
  if [ "$WAGO_NG_PLUGIN_DIAGNOSTIC_IPK" = "" ]; then
    echo !!! WAGO_NG_PLUGIN_DIAGNOSTIC_IPK not found
    exit 1
  fi
fi

PACKAGES="$LIB_BACNET_IPK $LIB_BACNET_CONFIG_IPK $CDS3_TSCIO_BACNET_IPK $CDS3_IODRV_BACNET_IPK $WAGO_NG_PLUGIN_BACNET_IPK $LIB_BACNET_STACK_IPK $BACNET_NATIVE_IPK $PP_BACNET_IPK $LIB_WEBSOCKETS_IPK $PCAP_LOG_IPK $WAGO_NG_PLUGIN_DIAGNOSTIC_IPK"
VERSION="${BACNET_VERSION}"
REPO_NAME="bacnet_rev${BACNET_REV}_${VERSION}_FW${FW_VERSION}.repo"

ARCH_STRING=armhf
if [ "$IS_ARM64" = "y" ]; then
  ARCH_STRING=arm64
fi

DATA_DIR_LOCAL=/root/bacnet_repo_data
OLD_DATA_DIR_LOCAL=/root

#--------------------------------------
# Firewall scripts
#--------------------------------------
FIREWALL_CDS_DEST_LOCAL="/etc/config-tools/events/codesys/firewall"
FIREWALL_CDS_SOURCE_LOCAL="${DATA_DIR_LOCAL}/firewall"
FIREWALL_APPLY_DEST_LOCAL="/etc/config-tools/firewall_apply.sh"
FIREWALL_APPLY_SOURCE_LOCAL="${DATA_DIR_LOCAL}/firewall_apply.sh"

#--------------------------------------
# WDD Path
#--------------------------------------
WDD_DEST_DIR_LOCAL="/etc/wdx/wdd"
WDD_SOURCE_DIR_LOCAL="${DATA_DIR_LOCAL}/wddFiles"

#--------------------------------------
# WDM Path
#--------------------------------------
WDM_DEST_DIR_LOCAL="/etc/wdx/wdm"
WDM_SOURCE_DIR_LOCAL="${DATA_DIR_LOCAL}/wdmFiles"

#--------------------------------------
# WDD Feature
#--------------------------------------
CURRENT_WDM_BAC_FEAT=BACnet_V4
CURRENT_WDM_BAC_HOTRELOAD_FEAT=BACnetHotReload

#--------------------------------------
# Print variables
#--------------------------------------
echo PTXPROJ=$PTXPROJ
echo PTX_WORKSPACE=$PTX_WORKSPACE
echo PTX_PLATFORMDIR=$PTX_PLATFORMDIR

echo BACNET_VERSION=$BACNET_VERSION
echo BACNET_REV=$BACNET_REV
echo CURRENT_WDM_BAC_FEAT=$CURRENT_WDM_BAC_FEAT
echo CURRENT_WDM_BAC_HOTRELOAD_FEAT=$CURRENT_WDM_BAC_HOTRELOAD_FEAT
echo WDD_SOURCE_DIR_LOCAL=$WDD_SOURCE_DIR_LOCAL
echo WDD_DEST_DIR_LOCAL=$WDD_DEST_DIR_LOCAL
echo WDM_SOURCE_DIR_LOCAL=$WDM_SOURCE_DIR_LOCAL
echo WDM_DEST_DIR_LOCAL=$WDM_DEST_DIR_LOCAL

echo PTXCONF_OPKG_OPKG_CONF_URL=$PTXCONF_OPKG_OPKG_CONF_URL
echo PTXCONF_OPKG_OPKG_CONF_URL_SED=$PTXCONF_OPKG_OPKG_CONF_URL_SED

echo BUILD_DIR=$BUILD_DIR
echo FW_VERSION=$FW_VERSION
echo PACKAGES=$PACKAGES
echo VERSION=$VERSION
echo REPO_NAME=$REPO_NAME
echo ARCH_STRING=$ARCH_STRING
echo DATA_DIR_LOCAL=$DATA_DIR_LOCAL

#--------------------------------------
# Cleanup function
#--------------------------------------
function cleanup
{
  echo "Cleaning up temporary files"
  rm -rf ${BUILD_DIR}bacnet-repo-src ${BUILD_DIR}bacnet-repo
}

#--------------------------------------
# Create folder
#--------------------------------------
(umask u=rwx,g=,o= && mkdir -p "${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}")
mkdir -p "${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages"
mkdir -p "${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/wddFiles"
mkdir -p "${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/wdmFiles"
mkdir -p "${BUILD_DIR}bacnet-repo-src/control"


#---------------------------------------------------------
#get ipk files stored in this meta packet
#---------------------------------------------------------
for PACKAGE in $PACKAGES; do
  if [ ! -f "$PTXDIST_PLATFORMDIR/packages/$PACKAGE" ]; then
    echo "ERROR: Could not find package $PTXDIST_PLATFORMDIR/packages/$PACKAGE"
    cleanup
    exit 1
  fi
  #echo "INFO  get package $PACKAGE"
  cp "$PTXDIST_PLATFORMDIR/packages/$PACKAGE" "${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages"
done

#---------------------------------------------------------
#get firewall files stored in this meta packet
#---------------------------------------------------------
cp $PTXDIST_WORKSPACE/projectroot/etc/config-tools/events/codesys/firewall "${BUILD_DIR}bacnet-repo-src/data${FIREWALL_CDS_SOURCE_LOCAL}"
cp $PTXDIST_WORKSPACE/projectroot/etc/config-tools/firewall_apply.sh "${BUILD_DIR}bacnet-repo-src/data${FIREWALL_APPLY_SOURCE_LOCAL}"

#---------------------------------------------------------
#get json files stored in this meta packet
#---------------------------------------------------------
# WDD Files
WDD_SRC_DIR="$WDDDIR"
WDD_IPK_DIR="${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/wddFiles"
# WDM Files
WDM_SRC_DIR="$WDMDIR"
WDM_IPK_DIR="${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/wdmFiles"

found_bac_feats=FALSE
for f in "${WDD_SRC_DIR}"/*.wdd.json; do
  if grep -q "$CURRENT_WDM_BAC_FEAT" "$f" && grep -q "$CURRENT_WDM_BAC_HOTRELOAD_FEAT" "$f"; then
    found_bac_feats=TRUE
    echo "Copy from $f to $WDD_IPK_DIR"
    cp "$f" "$WDD_IPK_DIR"
  fi
done
if [ "$found_bac_feats" != "TRUE" ]; then
  echo "ERROR: $WDD_SRC_DIR does not seem to contain any *.wdd.json files with the features '$CURRENT_WDM_BAC_FEAT' and '$CURRENT_WDM_BAC_HOTRELOAD_FEAT'"
  cleanup
  exit 1
fi

found_bac_feats=FALSE
for f in "${WDM_SRC_DIR}"/*.wdm.json; do
  if grep -q "$CURRENT_WDM_BAC_FEAT" "$f" && grep -q "$CURRENT_WDM_BAC_HOTRELOAD_FEAT" "$f"; then
    found_bac_feats=TRUE
    echo "Copy from $f to $WDM_IPK_DIR"
    cp "$f" "$WDM_IPK_DIR"
  fi
done
if [ "$found_bac_feats" != "TRUE" ]; then
  echo "ERROR: $WDM_SRC_DIR does not seem to contain any *.wdm.json files with the features '$CURRENT_WDM_BAC_FEAT' and '$CURRENT_WDM_BAC_HOTRELOAD_FEAT'"
  cleanup
  exit 1
fi

#---------------------------------------------------------
#create repository file
#---------------------------------------------------------
echo '#!/usr/bin/env bash'                         > ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo 'set -e'                                     >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo ''                                           >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo 'pkg_dir=$1'                                 >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo ' '                                          >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo ' if [ -z $pkg_dir ] || [ ! -d $pkg_dir ]; then'             >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   echo "Usage: ipkg-make-index <package_directory>" >&2'   >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   exit 1'                                  >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo ' fi'                                        >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo ' '                                          >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo ' which md5sum >/dev/null 2>&1 || alias md5sum=md5'          >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo ' empty=1'                                   >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo ' '                                          >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo ' for pkg in `find $pkg_dir -name '\''*.ipk'\'' | sort`; do' >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   empty='                                  >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   name="${pkg##*/}"'                       >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   name="${name%%_*}"'                      >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo ' # [[ "$name" = "kernel" ]] && continue'    >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo ' # [[ "$name" = "libc" ]] && continue'      >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   echo "Generating index for package $pkg" >&2'            >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   file_size=$(stat -c "%s" $pkg)'                          >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   md5sum=$(md5sum $pkg | awk '\''{print $1}'\'')'          >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   sha256sumvar=$(sha256sum $pkg | awk '\''{print $1}'\'')' >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   # Take pains to make variable value sed-safe'            >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   sed_safe_pkg=`echo $pkg | sed -e '\''s/^\.\///g'\'' -e '\''s/\\//\\\\\\//g'\''`' >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   ar x $pkg ./control.tar.gz '             >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   tar xzf ./control.tar.gz ./control'      >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   cat ./control | sed -e "s/^Description:/Filename: $sed_safe_pkg\\' >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo 'Size: $file_size\\'                         >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo 'MD5Sum: $md5sum\\'                          >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo 'SHA256sum: $sha256sumvar\\'                 >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo 'Description:/"'                             >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   rm -f ./control.tar.gz'                  >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   rm -f ./control'                         >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo '   echo ""'                                 >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo ' done'                                      >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo ' [ -n "$empty" ] && echo'                   >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh
echo ' exit 0'                                    >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh

chmod +x ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh

cd ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages
./ipkg-make-index.sh ./ > Packages
gzip Packages

cd $PTXPROJ
rm ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/packages/ipkg-make-index.sh

#---------------------------------------------------------
#create control file
#---------------------------------------------------------
echo "Package: bacnet_repo"                                      > ${BUILD_DIR}bacnet-repo-src/control/control
echo "Priority: optional"                                       >> ${BUILD_DIR}bacnet-repo-src/control/control
echo "Version:  $VERSION"                                       >> ${BUILD_DIR}bacnet-repo-src/control/control
echo "Section:    base"                                         >> ${BUILD_DIR}bacnet-repo-src/control/control
echo "Architecture: $ARCH_STRING"                               >> ${BUILD_DIR}bacnet-repo-src/control/control
echo "Maintainer: \"WAGO GmbH & Co. KG (SEp)\" " >> ${BUILD_DIR}bacnet-repo-src/control/control
echo "Depends: "                                                >> ${BUILD_DIR}bacnet-repo-src/control/control
echo "Source: "                                                 >> ${BUILD_DIR}bacnet-repo-src/control/control
echo "Description:  Installation for WAGO BACnet. This packet is a meta packet including all parts needed for BACnet." >> ${BUILD_DIR}bacnet-repo-src/control/control
echo "              This packet is built for Firmware Version $FW_VERSION" >> ${BUILD_DIR}bacnet-repo-src/control/control
echo "              The following packets are included."        >> ${BUILD_DIR}bacnet-repo-src/control/control
for PACKAGE in $PACKAGES; do
echo "              $PACKAGE"                                   >> ${BUILD_DIR}bacnet-repo-src/control/control
done
echo "              The packet installs a local repo only. Use opkg update and opkg install to install BACnet." >> ${BUILD_DIR}bacnet-repo-src/control/control

#---------------------------------------------------------
#create postinst file
#---------------------------------------------------------
echo "#!/bin/bash"                                               > ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "#"                                                        >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "# WAGO GmbH & Co. KG"                                     >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo ""                                                         >> ${BUILD_DIR}bacnet-repo-src/control/postinst
# patch opkg repo url (1. from our old path to the new one, 2. from ptxdist default to our local path)
echo "sed -i -e \"s/src\/gz local file:\/\/${OLD_DATA_DIR_LOCAL//\//\\\/}\/packages/src\/gz local file:\/\/${DATA_DIR_LOCAL//\//\\\/}\/packages/g\" /etc/opkg/opkg.conf" >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "sed -i -e \"s/$PTXCONF_OPKG_OPKG_CONF_URL_SED/src\/gz local file:\/\/${DATA_DIR_LOCAL//\//\\\/}\/packages/g\" /etc/opkg/opkg.conf" >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "source /etc/profile &>/dev/null"                          >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "function start_update"                                    >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "{"                                                        >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "    local PID_OF_IPKG=\$1"                                >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "    while ps -p \$PID_OF_IPKG > /dev/null"                >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "    do"                                                   >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "        usleep 100000"                                    >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "    done"                                                 >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "    export PREPARE_MODE=@PREPARE_MODE@"                   >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "    ${DATA_DIR_LOCAL}/install_bacnet.sh 2>&1 |  tee -a /var/log/bacnet_install.log" >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "    sync"                                                 >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "}"                                                        >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo ""                                                         >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "function update_firewall"                                 >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "{"                                                        >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "    local CONTENT=\"        <rule state=\\\"on\\\" proto=\\\"tcp\\\" dst_port=\\\"47808\\\"\/>\"" >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "    local FILE=\"/etc/firewall/services/bacnet.xml\""     >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "    if ! grep -q \"tcp\" \$FILE; then"                    >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "        sed -i \"/<\/rules>/ s/.*/\$CONTENT\n&/\" \$FILE" >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "    fi"                                                   >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "    sync"                                                 >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "}"                                                        >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo ""                                                         >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "PID_OF_IPKG=\$(pidof opkg)"                               >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "start_update \$PID_OF_IPKG &"                             >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "update_firewall"                                          >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo ""                                                         >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo "exit 0"                                                   >> ${BUILD_DIR}bacnet-repo-src/control/postinst
echo ""                                                         >> ${BUILD_DIR}bacnet-repo-src/control/postinst

chmod +x ${BUILD_DIR}bacnet-repo-src/control/postinst

#---------------------------------------------------------
#create install_bacnet.sh
#---------------------------------------------------------
echo "#!/bin/sh"                                           > ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo ""                                                   >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "/etc/init.d/runtime stop"                           >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "/etc/init.d/bacnet stop"                            >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "opkg update"                                        >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
# remove packages
for PACKAGE in $PACKAGES; do
echo "opkg remove --force-depends $(echo $PACKAGE | cut -f1 -d"_")" >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
done
echo "opkg clean"                                         >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "opkg update"                                        >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
# install packages
for PACKAGE in $PACKAGES; do
echo "opkg install --force-depends $(echo $PACKAGE | cut -f1 -d"_")" >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
done

if [ "$WITH_PPBACNET" = "y" ]; then
#---------------------------------------------------------
# add bacnet feature to WDx files if missing
#---------------------------------------------------------
# Check the paths
echo ""                                                   >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "WDXPATH_OK=TRUE"                                    >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh

echo "if [ ! -d "${WDD_SOURCE_DIR_LOCAL}" ]; then"        >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "  echo ERROR: "${WDD_SOURCE_DIR_LOCAL}" does not exist">> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "  WDXPATH_OK=FALSE"                                 >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "fi"                                                 >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh

echo ""                                                   >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "if [ ! -d "${WDM_SOURCE_DIR_LOCAL}" ]; then"        >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "  echo ERROR: "${WDM_SOURCE_DIR_LOCAL}" does not exist">> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "  WDXPATH_OK=FALSE"                                 >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "fi"                                                 >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo ""                                                   >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh

echo 'if [ "$WDXPATH_OK" = "TRUE" ]; then'                >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
#---------------------------------------------------------
# Remove the old WDx files
#---------------------------------------------------------
echo "  rm -f \"$WDD_DEST_DIR_LOCAL\"/*"                  >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "  rm -f \"$WDM_DEST_DIR_LOCAL\"/*"                  >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
#---------------------------------------------------------
# Add the new WDx files
#---------------------------------------------------------
echo "  for f in "${WDD_SOURCE_DIR_LOCAL}"/*; do"         >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "    cp \"\$f\" "${WDD_DEST_DIR_LOCAL}""             >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "  done"                                             >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "  echo The WDD files were added successfully."      >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "  for f in "${WDM_SOURCE_DIR_LOCAL}"/*; do"         >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "    cp \"\$f\" "${WDM_DEST_DIR_LOCAL}""             >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "  done"                                             >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "  echo The WDM files were added successfully."      >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "  /etc/init.d/paramd restart"                       >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "  /etc/init.d/pp_bacnet restart"                    >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "fi"                                                 >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
#---------------------------------------------------------
# Add patched firewall scripts
#---------------------------------------------------------
echo "cp \"${FIREWALL_CDS_SOURCE_LOCAL}\" \"${FIREWALL_CDS_DEST_LOCAL}\"">> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "cp \"${FIREWALL_APPLY_SOURCE_LOCAL}\" \"${FIREWALL_APPLY_DEST_LOCAL}\"">> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh

fi
echo ""                                                   >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh

echo "rm -r ${DATA_DIR_LOCAL}"                            >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo "/etc/init.d/bacnet restart"                         >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh

#---------------------------------------------------------
# Return error in case of any WDx related problems
#---------------------------------------------------------
echo 'if [ "$WDXPATH_OK" = "TRUE" ]; then'                >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo '  echo WDD/WDM file updates were successfully completed.'>> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo 'else'                                               >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo '  echo WDD/WDM file updates failed.'                >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo '  exit 1'                                           >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh
echo 'fi'                                                 >> ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh

chmod +x ${BUILD_DIR}bacnet-repo-src/data${DATA_DIR_LOCAL}/install_bacnet.sh

#---------------------------------------------------------
#create files to store in ipk
#---------------------------------------------------------
mkdir -p ${BUILD_DIR}bacnet-repo
tar --owner=root --group=root -C ${BUILD_DIR}bacnet-repo-src/control -czf ${BUILD_DIR}bacnet-repo/control.tar.gz .
tar --owner=root --group=root -C ${BUILD_DIR}bacnet-repo-src/data -czf ${BUILD_DIR}bacnet-repo/data.tar.gz .
echo "2.0" > ${BUILD_DIR}bacnet-repo/debian-binary

#---------------------------------------------------------
#create ipk file
#---------------------------------------------------------
rm -f $REPO_NAME
cd ${BUILD_DIR}bacnet-repo
echo "OPKG  create package $REPO_NAME"
ar r ../$REPO_NAME debian-binary data.tar.gz control.tar.gz 2> /dev/null
cd $PTXPROJ

# cleanup BUILD_DIR
cleanup
exit 0
