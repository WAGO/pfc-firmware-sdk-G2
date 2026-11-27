#!/usr/bin/env bash
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at http://mozilla.org/MPL/2.0/.
#
# Copyright (c) 2026 WAGO Kontakttechnik GmbH & Co. KG

#-----------------------------------------------------------------------------#
# Script:   /etc/config-tools/wbm-lib.sh
#
# Brief:    Shared data and functions for WBM user/group config tools.
#           Source this file; do not execute directly.
#
# Author:   WAGO Kontakttechnik GmbH & Co. KG
#-----------------------------------------------------------------------------#

# bash include guard
if [[ "${_WBM_LIB_:-}" != "wbm-lib.sh" ]]; then
_WBM_LIB_="wbm-lib.sh"
readonly _WBM_LIB_


# --- editable list of predefined users ---
# shellcheck disable=SC2034  # used by wbm-* scripts (sourced)
PREDEFINED_USERS=("root" "admin" "user")

# --- supported groups (must match wbm-groups output) ---
# NOTE: 'wbm' is intentionally absent — it grants basic WBM login access but is
#       not user-selectable. It is managed automatically via WBM_REQUIRED_GROUPS
#       in wbm-usermod (add and remove side).
# NOTE: 'fwupdate' is optional — included only when the group exists on this system.
SUPPORTED_GROUPS=("sdcard" "codesyscontroladmin" "wagoupload" "wbmuser" "wbmadmin" "sshlogin" "wda")
grep -q '^fwupdate:' /etc/group && SUPPORTED_GROUPS=("fwupdate" "${SUPPORTED_GROUPS[@]}")

# --- admin groups: at least one member must remain across all admin groups ---
ADMIN_GROUPS=("wbmadmin")

# --- groups that imply mandatory SSH access (auto-added to 'sshlogin') ---
# shellcheck disable=SC2034  # used by wbm-usermod (sourced)
SSH_REQUIRED_GROUPS=("fwupdate" "wagoupload")

# --- groups that imply WBM login access (auto-added to 'wbm') ---
# shellcheck disable=SC2034  # used by wbm-usermod (sourced)
WBM_REQUIRED_GROUPS=("wbmadmin" "wbmuser")

# --- UID range populated by read_uid_range() ---
UID_MIN=''
UID_MAX=''


# Run a command; on failure report the error and exit with SHELL_ERROR.
# Usage: run_or_die <log_tag> <user_message> <command> [arg...]
function run_or_die
{
  local tag; tag="${1}"; shift
  local msg; msg="${1}"; shift
  # shellcheck disable=SC2154
  if ! "$@"; then
    die_error "${SHELL_ERROR}" "${tag}" "${msg}"
  fi
}


# Report an error and exit with <code>.
# Usage: die_error <exit_code> <log_tag> <user_message>
function die_error
{
  local code; code="${1}"; shift
  local tag;  tag="${1}";  shift
  local msg;  msg="${1}"
  ReportError "${code}" "(${tag})"
  SetLastError "${msg}"
  exit "${code}"
}


# Return 0 if <user> exists on the system (via id(1)), 1 otherwise.
function user_exists
{
  local user; user="${1}"
  id -- "${user}" &>/dev/null
}


# Read UID_MIN and UID_MAX from /etc/login.defs into the globals UID_MIN and UID_MAX.
# Exits with CONFIG_DATA_ERROR if the values are not found.
function read_uid_range
{
  read -r UID_MIN UID_MAX < <(awk '/^UID_MIN[[:space:]]/{min=$2} /^UID_MAX[[:space:]]/{max=$2} END{print min, max}' /etc/login.defs)

  if [[ -z "${UID_MIN}" || -z "${UID_MAX}" ]]; then
    # shellcheck disable=SC2154
    die_error "${CONFIG_DATA_ERROR}" "/etc/login.defs: UID_MIN/UID_MAX not found" \
      "Cannot read UID_MIN/UID_MAX from /etc/login.defs"
  fi
}


# Return 0 (true) if the given user account is locked, 1 (false) otherwise.
# Uses passwd -S: status field 'L' means locked.
function is_user_locked
{
  local user; user="${1}"
  local status
  status=$(passwd -S -- "${user}" 2>/dev/null | cut -d' ' -f2)  # --status
  [[ "${status}" == "L" ]]
}

# Return 0 if <user> is a member of any ADMIN_GROUP.
function is_admin_user
{
  local user; user="${1}"
  local group
  for group in "${ADMIN_GROUPS[@]}"; do
    if id -Gn -- "${user}" 2>/dev/null | grep -qwF "${group}"; then  # -G=--groups -n=--name
      return 0
    fi
  done
  return 1
}


# Return 0 if at least one user other than <excluded_user> is an unlocked member
# of any ADMIN_GROUP; 1 if locking <excluded_user> would leave no active admin.
function has_remaining_active_admin
{
  local excluded; excluded="${1}"
  local group
  local member
  for group in "${ADMIN_GROUPS[@]}"; do
    while IFS= read -r member; do
      [[ -n "${member}" ]] || continue
      [[ "${member}" == "${excluded}" ]] && continue
      is_user_locked "${member}" || return 0
    done < <(grep "^${group}:" /etc/group 2>/dev/null | cut -d: -f4 | tr ',' '\n')
  done
  return 1
}


# Return 0 if user's UID falls within [uid_min, uid_max], 1 otherwise.
function is_user_in_uid_range
{
  local user; user="${1}"
  local uid_min; uid_min="${2}"
  local uid_max; uid_max="${3}"
  local uid
  uid=$(id -u -- "${user}" 2>/dev/null) || return 1  # --user
  [[ "${uid}" -ge "${uid_min}" && "${uid}" -le "${uid_max}" ]]
}


# Verify that <group> is one of the supported WBM groups.
# Exits with INVALID_PARAMETER if the group is not supported.
function validate_group
{
  local group; group="${1}"
  # shellcheck disable=SC2154
  [[ " ${SUPPORTED_GROUPS[*]} " == *" ${group} "* ]] || \
    die_error "${INVALID_PARAMETER}" "unsupported group: ${group}" "Unsupported group: ${group}"
}


# Split a comma-separated group list into the global array SPLIT_GROUPS[].
# Exits with INVALID_PARAMETER on empty entries (leading/trailing/double commas).
function split_group_list
{
  local list; list="${1}"
  SPLIT_GROUPS=()
  IFS=',' read -ra SPLIT_GROUPS <<< "${list}"
  local g
  for g in "${SPLIT_GROUPS[@]}"; do
    [[ -n "${g}" ]] || die_error "${INVALID_PARAMETER}" "empty group in list: ${list}" \
      "Group list must not contain empty entries: ${list}"
  done
}


# Add <user> to a single group using usermod.
# Exits with SHELL_ERROR on failure.
function add_user_to_group
{
  local user; user="${1}"
  local group; group="${2}"
  # shadow-utils usermod/gpasswd support --; guards against names starting with '-'.
  run_or_die "usermod -aG ${group} ${user}" \
    "Failed to add ${user} to group ${group}" \
    usermod -aG "${group}" -- "${user}"  # --append --groups
}

fi # end include guard
