// SPDX-License-Identifier: GPL-2.0-or-later

#include "FileEditor.hpp"

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#include <array>
#include <cerrno>
#include <fstream>
#include <iostream>

namespace netconf {

namespace {

constexpr ::std::size_t MAX_READ_SIZE = 8U * 1024U * 1024U;

/**
 * Opens a regular file for a path that may be under the control of an untrusted caller.
 * O_NOFOLLOW rejects a symbolic link that was put in place after the path has been validated,
 * O_NONBLOCK prevents the call from blocking forever on a fifo or a device node that was swapped
 * in instead, and the fstat rejects everything that is not a regular file. O_NONBLOCK needs no
 * reset because it has no effect on regular file I/O.
 */
int OpenRegularFileNoFollow(const ::std::string &file_path, int flags, struct stat &file_info) {
  int file_descriptor = -1;
  do {
    file_descriptor = ::open(file_path.c_str(),  // NOLINT(cppcoreguidelines-pro-type-vararg)
                             flags | O_NOFOLLOW | O_CLOEXEC | O_NONBLOCK);
  } while (file_descriptor < 0 && errno == EINTR);

  if (file_descriptor < 0) {
    return -1;
  }

  if (::fstat(file_descriptor, &file_info) != 0 || not S_ISREG(file_info.st_mode)) {
    ::close(file_descriptor);
    return -1;
  }

  return file_descriptor;
}

}  // namespace

Status FileEditor::Read(const ::std::string& file_path, ::std::string& data) const {

  // Cleared up front so that no failure path can leave content of a previous read behind.
  data.clear();

  struct stat file_info { };
  int file_descriptor = OpenRegularFileNoFollow(file_path, O_RDONLY, file_info);
  if (file_descriptor < 0) {
    return Status{StatusCode::FILE_READ, file_path};
  }

  /* Procfs reports a size of zero, so the size is only used to reject an oversized file early
   * and to presize the buffer. The loop enforces the limit for everything else. */
  if (file_info.st_size > 0 && static_cast<::std::size_t>(file_info.st_size) > MAX_READ_SIZE) {
    ::close(file_descriptor);
    return Status{StatusCode::FILE_READ, file_path};
  }

  if (file_info.st_size > 0) {
    data.reserve(static_cast<::std::size_t>(file_info.st_size));
  }

  ::std::array<char, 4096> buffer { };
  bool read_failed = false;
  while (true) {
    auto read_count = ::read(file_descriptor, buffer.data(), buffer.size());
    if (read_count > 0) {
      if (data.size() + static_cast<::std::size_t>(read_count) > MAX_READ_SIZE) {
        read_failed = true;
        break;
      }
      data.append(buffer.data(), static_cast<::std::size_t>(read_count));
    } else if (read_count == 0) {
      break;
    } else if (errno != EINTR) {
      read_failed = true;
      break;
    }
  }

  ::close(file_descriptor);

  if (read_failed) {
    data.clear();
    return Status{StatusCode::FILE_READ, file_path};
  }

  return {};

}

Status FileEditor::Write(const ::std::string& file_path,
                         const ::std::string& data) const {
  Status status(StatusCode::OK);

  ::std::ofstream stream(file_path,::std::ofstream::trunc);

  if (stream.good()) {

    stream << data;
    stream.flush();
    stream.close();

  } else {
    return Status{StatusCode::FILE_WRITE, file_path};
  }

  return status;
}

Status FileEditor::WriteAndReplace(const ::std::string& file_path,
                         const ::std::string& data) const {
  Status status(StatusCode::OK);

  ::std::string file_path_tmp = file_path + ".tmp";

  umask(0022);

  ::std::ofstream stream(file_path_tmp);

  if (stream.good()) {

    stream << data;
    stream.flush();
    stream.close();

    sync();
    ::std::rename(file_path_tmp.c_str(), file_path.c_str());
    sync();

  } else {
    return Status{StatusCode::FILE_WRITE, file_path};
  }

  return status;
}

Status FileEditor::Append(const ::std::string& file_path,
                          const ::std::string& data) const {

  struct stat file_info { };
  int file_descriptor = OpenRegularFileNoFollow(file_path, O_WRONLY | O_APPEND, file_info);
  if (file_descriptor < 0) {
    return Status{StatusCode::FILE_WRITE, file_path };
  }

  bool write_failed = false;
  ::std::size_t written = 0;
  while (written < data.size()) {
    auto write_count = ::write(file_descriptor, data.data() + written, data.size() - written);
    if (write_count > 0) {
      written += static_cast<::std::size_t>(write_count);
    } else if (write_count < 0 && errno == EINTR) {
      continue;
    } else {
      write_failed = true;
      break;
    }
  }

  ::close(file_descriptor);

  if (write_failed) {
    return Status{StatusCode::FILE_WRITE, file_path };
  }

  sync();

  return {};
}

} /* namespace netconf */
