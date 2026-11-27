// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <filesystem>
#include <string>

#include "Status.hpp"

namespace netconf {

/**
 * Checks component wise whether path is root itself or located below root.
 * Both paths have to be canonical. A component wise comparison is necessary
 * because a plain string comparison would e.g. accept /tmpfoo for the root /tmp.
 *
 * Declared here so that the comparison can be tested without a matching directory layout,
 * ResolveBackupFilePath is the only production caller.
 */
bool IsRootOrBelow(const ::std::filesystem::path& path, const ::std::filesystem::path& root);

/**
 * A validated backup file. It owns an open descriptor for the directory the file was found in,
 * so that for as long as this object lives, GetFilePath() resolves through that very directory
 * inode. Renaming or replacing a directory component after the validation therefore cannot
 * redirect the file operations somewhere outside the permitted backup directories.
 */
class BackupFile {
 public:
  BackupFile() = default;
  ~BackupFile();

  BackupFile(BackupFile&& other) noexcept;
  BackupFile& operator=(BackupFile&& other) noexcept;

  BackupFile(const BackupFile&) = delete;
  BackupFile& operator=(const BackupFile&) = delete;

  /** Path to be used for all file operations, only valid if the resolving status was ok. */
  const ::std::string& GetFilePath() const;

  void Reset(int directory_descriptor, const ::std::string& file_name);

 private:
  void Close();

  int directory_descriptor_ = -1;
  ::std::string file_path_;
};

/**
 * Validates a backup file path that was received from an untrusted caller
 * (e.g. via the D-Bus methods backup and restore) and resolves it to a form
 * that is pinned to the validated directory.
 *
 * A path is only accepted if all of the following conditions are met:
 *  - it is not empty, contains no NUL character and is not longer than PATH_MAX,
 *  - it is absolute,
 *  - it does not contain any '..' component,
 *  - its canonical parent directory is one of the permitted backup directories
 *    or a descendant of one of them,
 *  - its last component is neither a symbolic link nor a directory, device or
 *    any other kind of special file, but an already existing regular file,
 *  - that file is not hard linked.
 *
 * @param raw_path    path as received from the caller.
 * @param backup_file receives the pinned directory and the path to use for all file operations,
 *                    only valid if the returned status is ok.
 * @return ok if the path is accepted, StatusCode::BACKUP_FILE_INVALID otherwise.
 *         The status parameter contains the rejection reason, it is meant for
 *         local logging only and must not be handed out to the caller.
 */
Status ResolveBackupFilePath(const ::std::string& raw_path, BackupFile& backup_file);

}  // namespace netconf
