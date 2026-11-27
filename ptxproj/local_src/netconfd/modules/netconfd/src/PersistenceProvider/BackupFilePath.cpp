// SPDX-License-Identifier: GPL-2.0-or-later

#include "BackupFilePath.hpp"

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#include <array>
#include <climits>
#include <filesystem>
#include <system_error>
#include <utility>

namespace netconf {

namespace {

namespace fs = ::std::filesystem;

constexpr ::std::array PERMITTED_BACKUP_DIRECTORIES = { "/tmp", "/var/tmp", "/home", "/media", "/mnt",
    "/etc/config-tools/default-settings", "/settings" };

Status Reject(const ::std::string &reason) {
  return Status { StatusCode::BACKUP_FILE_INVALID, reason };
}

bool IsPermittedBackupDirectory(const fs::path &directory) {
  for (const auto *permitted_directory : PERMITTED_BACKUP_DIRECTORIES) {
    ::std::error_code error_code;
    auto canonical_permitted_directory = fs::canonical(permitted_directory, error_code);
    if (error_code) {
      continue;
    }
    if (IsRootOrBelow(directory, canonical_permitted_directory)) {
      return true;
    }
  }
  return false;
}

}  // namespace

bool IsRootOrBelow(const fs::path &path, const fs::path &root) {
  auto path_part = path.begin();
  for (const auto &root_part : root) {
    if (path_part == path.end() || *path_part != root_part) {
      return false;
    }
    ++path_part;
  }
  return true;
}

Status ResolveBackupFilePath(const ::std::string &raw_path, BackupFile &backup_file) {

  backup_file.Reset(-1, {});

  if (raw_path.empty()) {
    return Reject("path is empty");
  }
  if (raw_path.find('\0') != ::std::string::npos) {
    return Reject("path contains a NUL character");
  }
  if (raw_path.size() >= PATH_MAX) {
    return Reject("path is too long");
  }

  const fs::path path { raw_path };

  if (not path.is_absolute()) {
    return Reject("path is not absolute: " + raw_path);
  }

  for (const auto &part : path) {
    if (part == "..") {
      return Reject("path contains a '..' component: " + raw_path);
    }
  }

  const auto file_name = path.filename();
  if (file_name.empty() || file_name == ".") {
    return Reject("path does not denote a file: " + raw_path);
  }

  ::std::error_code error_code;
  const auto directory = fs::canonical(path.parent_path(), error_code);
  if (error_code) {
    return Reject("directory of the file does not exist: " + raw_path);
  }

  if (not IsPermittedBackupDirectory(directory)) {
    return Reject("file is not located in a permitted backup directory: " + raw_path);
  }

  /* From here on the directory is addressed by this descriptor only. Checking and later opening
   * the file through it keeps a renamed or replaced directory component from redirecting the
   * operation outside the permitted backup directories. */
  const int directory_descriptor = ::open(directory.c_str(),  // NOLINT(cppcoreguidelines-pro-type-vararg)
                                          O_PATH | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
  if (directory_descriptor < 0) {
    return Reject("unable to open the directory of the file: " + raw_path);
  }

  backup_file.Reset(directory_descriptor, file_name.string());

  struct stat file_info { };
  if (::fstatat(directory_descriptor, file_name.c_str(), &file_info, AT_SYMLINK_NOFOLLOW) != 0) {
    backup_file.Reset(-1, {});
    return Reject("file does not exist: " + raw_path);
  }

  const auto reject_file = [&backup_file](const ::std::string &reason) {
    backup_file.Reset(-1, {});
    return Reject(reason);
  };

  if (S_ISLNK(file_info.st_mode)) {
    return reject_file("file is a symbolic link: " + raw_path);
  }
  if (not S_ISREG(file_info.st_mode)) {
    return reject_file("file is not a regular file: " + raw_path);
  }
  if (file_info.st_nlink != 1) {
    return reject_file("file is hard linked: " + raw_path);
  }

  return {};
}

BackupFile::~BackupFile() {
  Close();
}

BackupFile::BackupFile(BackupFile &&other) noexcept
    : directory_descriptor_ { other.directory_descriptor_ },
      file_path_ { ::std::move(other.file_path_) } {
  other.directory_descriptor_ = -1;
  other.file_path_.clear();
}

BackupFile& BackupFile::operator=(BackupFile &&other) noexcept {
  if (this != &other) {
    Close();
    directory_descriptor_ = other.directory_descriptor_;
    file_path_ = ::std::move(other.file_path_);
    other.directory_descriptor_ = -1;
    other.file_path_.clear();
  }
  return *this;
}

const ::std::string& BackupFile::GetFilePath() const {
  return file_path_;
}

void BackupFile::Reset(int directory_descriptor, const ::std::string &file_name) {
  Close();
  directory_descriptor_ = directory_descriptor;
  file_path_.clear();
  if (directory_descriptor_ >= 0) {
    file_path_ = "/proc/self/fd/" + ::std::to_string(directory_descriptor_) + "/" + file_name;
  }
}

void BackupFile::Close() {
  if (directory_descriptor_ >= 0) {
    ::close(directory_descriptor_);
    directory_descriptor_ = -1;
  }
}

}  // namespace netconf
