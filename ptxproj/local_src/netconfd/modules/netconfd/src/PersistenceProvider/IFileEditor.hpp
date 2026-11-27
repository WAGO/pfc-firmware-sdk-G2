// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "Status.hpp"

namespace netconf {

class IFileEditor {
 public:

  IFileEditor() = default;
  virtual ~IFileEditor() = default;

  IFileEditor(const IFileEditor&) = default;
  IFileEditor& operator=(const IFileEditor&) = default;
  IFileEditor(IFileEditor&&) = default;
  IFileEditor& operator=(IFileEditor&&) = default;

  // Read and Append tolerate untrusted paths, Write and WriteAndReplace do not.
  // Read fails with FILE_READ for anything larger than 8 MiB, which is far above the size of
  // every file netconfd reads; data is left empty on every failure.
  virtual Status Read(const ::std::string &file_path, ::std::string &data) const =0;
  virtual Status Write(const ::std::string &file_path, const ::std::string &data) const =0;
  virtual Status WriteAndReplace(const ::std::string &file_path, const ::std::string &data) const =0;
  virtual Status Append(const ::std::string &file_path, const ::std::string &data) const =0;

};

}  // namespace netconf
