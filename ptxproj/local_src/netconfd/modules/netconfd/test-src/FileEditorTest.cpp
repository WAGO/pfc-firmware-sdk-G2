// SPDX-License-Identifier: GPL-2.0-or-later
//------------------------------------------------------------------------------
///  \file     AJsonParser.cpp
///
///  \brief    <short description of the file contents>
///
///  \author   <author> : WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------

#include "CommonTestDependencies.hpp"
#include <cstdio>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <fstream>
#include <iostream>
#include <memory>

#include "FileEditor.hpp"
#include "Status.hpp"

namespace netconf {

class AFileEditor : public testing::Test {
 public:
  ::std::unique_ptr<FileEditor> file_editor;

  const ::std::string path_         = "persistence_provider_test.json";
  const ::std::string empty_path_   = "";
  const ::std::string missing_path_ = "persistence_provider_test.json.missing";

  AFileEditor() {
    file_editor = ::std::make_unique<FileEditor>();
  }

  void SetUp() override {
    remove(path_.c_str());
    remove(missing_path_.c_str());
  }

  void TearDown() override {
  }

  ::std::string data_ = R"(
    "XXX"
    "YYY"
  )";

  void WriteConfigFile(const ::std::string& file, const ::std::string& content) {
    ::std::ofstream config_stream(file);
    config_stream << content;
    config_stream.close();
  }

  ::std::string ReadConfigFile(const ::std::string& file) {
    ::std::ifstream config_stream(file);
    ::std::string json_config((std::istreambuf_iterator<char>(config_stream)), std::istreambuf_iterator<char>());
    config_stream.close();

    return json_config;
  }
};

TEST_F(AFileEditor, ReadsAConfiguration) {
  WriteConfigFile(path_, data_);

  ::std::string data;
  Status status = file_editor->Read(path_, data);

  EXPECT_EQ(data, data_);
  EXPECT_TRUE(status.IsOk());
}

TEST_F(AFileEditor, TriesToReadAMissingFile) {
  ::std::string data;
  Status status = file_editor->Read(missing_path_, data);

  EXPECT_EQ(data.size(), 0);
  EXPECT_EQ(StatusCode::FILE_READ, status.GetStatusCode());
}

TEST_F(AFileEditor, WritesAConfiguration) {
  Status status = file_editor->WriteAndReplace(path_, data_);
  EXPECT_TRUE(status.IsOk());

  EXPECT_EQ(data_, ReadConfigFile(path_));
}

TEST_F(AFileEditor, AppensAConfiguration) {
  WriteConfigFile(path_, data_);

  Status status = file_editor->Append(path_, data_);

  EXPECT_TRUE(status.IsOk());
  EXPECT_EQ(data_ + data_, ReadConfigFile(path_));
}

TEST_F(AFileEditor, TriesToAppendAMissingFile) {
  Status status = file_editor->Append(missing_path_, data_);

  EXPECT_EQ(StatusCode::FILE_WRITE, status.GetStatusCode());
}

TEST_F(AFileEditor, DoesNotFollowASymbolicLinkOnRead) {
  WriteConfigFile(path_, data_);
  const ::std::string link_path = path_ + ".link";
  remove(link_path.c_str());
  ASSERT_EQ(0, symlink(path_.c_str(), link_path.c_str()));

  ::std::string data;
  Status status = file_editor->Read(link_path, data);

  EXPECT_EQ(StatusCode::FILE_READ, status.GetStatusCode());
  EXPECT_EQ(data.size(), 0);

  remove(link_path.c_str());
}

TEST_F(AFileEditor, DoesNotFollowASymbolicLinkOnAppend) {
  WriteConfigFile(path_, data_);
  const ::std::string link_path = path_ + ".link";
  remove(link_path.c_str());
  ASSERT_EQ(0, symlink(path_.c_str(), link_path.c_str()));

  Status status = file_editor->Append(link_path, data_);

  EXPECT_EQ(StatusCode::FILE_WRITE, status.GetStatusCode());
  EXPECT_EQ(data_, ReadConfigFile(path_));

  remove(link_path.c_str());
}

TEST_F(AFileEditor, DoesNotReadAFifo) {
  const ::std::string fifo_path = path_ + ".fifo";
  remove(fifo_path.c_str());
  ASSERT_EQ(0, mkfifo(fifo_path.c_str(), 0600));

  // Without O_NONBLOCK plus the regular file check this call would block forever.
  ::std::string data;
  Status status = file_editor->Read(fifo_path, data);

  EXPECT_EQ(StatusCode::FILE_READ, status.GetStatusCode());
  EXPECT_TRUE(data.empty());

  remove(fifo_path.c_str());
}

TEST_F(AFileEditor, DoesNotAppendToAFifo) {
  const ::std::string fifo_path = path_ + ".fifo";
  remove(fifo_path.c_str());
  ASSERT_EQ(0, mkfifo(fifo_path.c_str(), 0600));

  Status status = file_editor->Append(fifo_path, data_);

  EXPECT_EQ(StatusCode::FILE_WRITE, status.GetStatusCode());

  remove(fifo_path.c_str());
}

TEST_F(AFileEditor, RefusesToReadAnOversizedFile) {
  constexpr ::std::size_t max_read_size = 8U * 1024U * 1024U;
  {
    ::std::ofstream stream(path_, ::std::ios::binary);
    const ::std::string chunk(1024U * 1024U, 'A');
    for (int i = 0; i < 9; ++i) {
      stream << chunk;
    }
  }
  ASSERT_GT(ReadConfigFile(path_).size(), max_read_size);

  ::std::string data;
  Status status = file_editor->Read(path_, data);

  EXPECT_EQ(StatusCode::FILE_READ, status.GetStatusCode());
  EXPECT_TRUE(data.empty());
}

TEST_F(AFileEditor, ReadsAFileOfTheSizeNetconfdActuallyUses) {
  // The size limit must not get in the way of the persistence files or of procfs, which reports
  // a size of zero.
  const ::std::string persistence_sized_content(256U * 1024U, 'X');
  WriteConfigFile(path_, persistence_sized_content);

  ::std::string data;
  Status status = file_editor->Read(path_, data);

  EXPECT_TRUE(status.IsOk()) << status.ToString();
  EXPECT_EQ(persistence_sized_content, data);

  ::std::string hostname;
  EXPECT_TRUE(file_editor->Read("/proc/sys/kernel/hostname", hostname).IsOk());
  EXPECT_FALSE(hostname.empty());
}

TEST_F(AFileEditor, EmptiesTheTargetOnAFailedRead) {
  ::std::string data = "content of a previous read";

  Status status = file_editor->Read(missing_path_, data);

  EXPECT_EQ(StatusCode::FILE_READ, status.GetStatusCode());
  EXPECT_TRUE(data.empty());
}

}  // namespace netconf
