// SPDX-License-Identifier: GPL-2.0-or-later

#include "CommonTestDependencies.hpp"

#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>

#include "BackupFilePath.hpp"
#include "Status.hpp"

namespace netconf {

namespace fs = ::std::filesystem;

class ABackupFilePath : public testing::Test {
 public:
  fs::path test_dir_;

  void SetUp() override {
    // mkdtemp keeps concurrently running test containers that share /tmp from colliding.
    ::std::string template_path = "/tmp/backup_file_path_test_XXXXXX";
    ASSERT_NE(nullptr, ::mkdtemp(template_path.data()));
    test_dir_ = fs::path { template_path };
  }

  void TearDown() override {
    ::std::error_code error_code;
    fs::remove_all(test_dir_, error_code);
  }

  fs::path CreateFile(const ::std::string &name) const {
    auto path = test_dir_ / name;
    ::std::ofstream stream(path.string());
    stream << "network.version=3\n";
    stream.close();
    return path;
  }

  static void ExpectRejected(const ::std::string &path) {
    BackupFile backup_file;
    auto status = ResolveBackupFilePath(path, backup_file);
    EXPECT_EQ(StatusCode::BACKUP_FILE_INVALID, status.GetStatusCode()) << "path: " << path;
    EXPECT_TRUE(backup_file.GetFilePath().empty()) << "path: " << path;
  }
};

TEST_F(ABackupFilePath, AcceptsAnExistingRegularFileInAPermittedDirectory) {
  auto file = CreateFile("backup.txt");

  BackupFile backup_file;
  auto status = ResolveBackupFilePath(file.string(), backup_file);

  EXPECT_TRUE(status.IsOk()) << status.ToString();
  // The resolved path goes through the pinned directory descriptor, it denotes the same file.
  EXPECT_EQ(fs::canonical(file), fs::canonical(backup_file.GetFilePath()));
}

TEST_F(ABackupFilePath, KeepsTheResolvedFileReachableWhenItsDirectoryIsReplaced) {
  auto directory = test_dir_ / "real";
  fs::create_directory(directory);
  ::std::ofstream stream((directory / "backup.txt").string());
  stream << "network.version=3\n";
  stream.close();

  BackupFile backup_file;
  auto status = ResolveBackupFilePath((directory / "backup.txt").string(), backup_file);
  ASSERT_TRUE(status.IsOk()) << status.ToString();

  // Swap the validated directory for a symlink to somewhere outside the permitted directories.
  ::std::error_code error_code;
  fs::rename(directory, test_dir_ / "moved", error_code);
  ASSERT_FALSE(error_code) << error_code.message();
  fs::create_directory_symlink("/etc", directory, error_code);
  ASSERT_FALSE(error_code) << error_code.message();

  EXPECT_EQ(fs::canonical(test_dir_ / "moved" / "backup.txt"), fs::canonical(backup_file.GetFilePath()));
}

TEST(ARootOrBelowCheck, AcceptsTheRootItselfAndItsDescendants) {
  EXPECT_TRUE(IsRootOrBelow("/tmp", "/tmp"));
  EXPECT_TRUE(IsRootOrBelow("/tmp/backup", "/tmp"));
  EXPECT_TRUE(IsRootOrBelow("/tmp/a/b/c", "/tmp"));
  EXPECT_TRUE(IsRootOrBelow("/etc/config-tools/default-settings", "/etc/config-tools/default-settings"));
}

TEST(ARootOrBelowCheck, RejectsADirectoryThatOnlyStartsLikeTheRoot) {
  EXPECT_FALSE(IsRootOrBelow("/tmpfoo", "/tmp"));
  EXPECT_FALSE(IsRootOrBelow("/tmpfoo/backup", "/tmp"));
  EXPECT_FALSE(IsRootOrBelow("/media2", "/media"));
}

TEST(ARootOrBelowCheck, RejectsAnUnrelatedOrShorterPath) {
  EXPECT_FALSE(IsRootOrBelow("/etc", "/tmp"));
  EXPECT_FALSE(IsRootOrBelow("/", "/tmp"));
  EXPECT_FALSE(IsRootOrBelow("/etc/config-tools", "/etc/config-tools/default-settings"));
}

TEST_F(ABackupFilePath, RejectsAnEmptyPath) {
  ExpectRejected("");
}

TEST_F(ABackupFilePath, RejectsARelativePath) {
  CreateFile("backup.txt");
  ExpectRejected("backup.txt");
  ExpectRejected("./backup.txt");
}

TEST_F(ABackupFilePath, RejectsAPathContainingADotDotComponent) {
  auto file = CreateFile("backup.txt");

  auto traversing_path = (test_dir_ / ".." / test_dir_.filename() / "backup.txt").string();
  ExpectRejected(traversing_path);
  ExpectRejected("/tmp/../etc/passwd");
}

TEST_F(ABackupFilePath, RejectsAFileOutsideThePermittedDirectories) {
  ExpectRejected("/etc/passwd");
  ExpectRejected("/etc/shadow");
  ExpectRejected("/etc/config-tools/network_config");
}

TEST_F(ABackupFilePath, RejectsAMissingFile) {
  ExpectRejected((test_dir_ / "missing.txt").string());
}

TEST_F(ABackupFilePath, RejectsAFileInAMissingDirectory) {
  ExpectRejected((test_dir_ / "missing_dir" / "backup.txt").string());
}

TEST_F(ABackupFilePath, RejectsADirectory) {
  ExpectRejected(test_dir_.string());

  auto sub_dir = test_dir_ / "sub";
  fs::create_directory(sub_dir);
  ExpectRejected(sub_dir.string());
}

TEST_F(ABackupFilePath, RejectsASpecialFile) {
  auto fifo = test_dir_ / "fifo";
  if (::mkfifo(fifo.c_str(), 0600) != 0) {
    GTEST_SKIP() << "unable to create a fifo";
  }
  ExpectRejected(fifo.string());
}

TEST_F(ABackupFilePath, RejectsASymbolicLink) {
  auto file = CreateFile("backup.txt");
  auto link = test_dir_ / "link.txt";
  fs::create_symlink(file, link);

  ExpectRejected(link.string());
}

TEST_F(ABackupFilePath, RejectsAFileReachedThroughASymlinkedDirectoryOutsideThePermittedDirectories) {
  auto link_dir = test_dir_ / "etc";
  ::std::error_code error_code;
  fs::create_directory_symlink("/etc", link_dir, error_code);
  if (error_code) {
    GTEST_SKIP() << "unable to create a directory symlink: " << error_code.message();
  }

  ExpectRejected((link_dir / "passwd").string());
}

TEST_F(ABackupFilePath, RejectsAHardLinkedFile) {
  auto file = CreateFile("backup.txt");
  auto hard_link = test_dir_ / "hard_link.txt";
  ::std::error_code error_code;
  fs::create_hard_link(file, hard_link, error_code);
  if (error_code) {
    GTEST_SKIP() << "unable to create a hard link: " << error_code.message();
  }

  ExpectRejected(hard_link.string());
  ExpectRejected(file.string());
}

TEST_F(ABackupFilePath, ResolvesSymlinkedDirectoriesWithinThePermittedDirectories) {
  auto real_dir = test_dir_ / "real";
  fs::create_directory(real_dir);

  ::std::ofstream stream((real_dir / "backup.txt").string());
  stream << "network.version=3\n";
  stream.close();

  auto link_dir = test_dir_ / "link";
  ::std::error_code error_code;
  fs::create_directory_symlink(real_dir, link_dir, error_code);
  if (error_code) {
    GTEST_SKIP() << "unable to create a directory symlink: " << error_code.message();
  }

  BackupFile backup_file;
  auto status = ResolveBackupFilePath((link_dir / "backup.txt").string(), backup_file);

  EXPECT_TRUE(status.IsOk()) << status.ToString();
  EXPECT_EQ(fs::canonical(real_dir / "backup.txt"), fs::canonical(backup_file.GetFilePath()));
}

TEST_F(ABackupFilePath, RejectsAPathContainingANulCharacter) {
  auto file = CreateFile("backup.txt");
  ::std::string path_with_nul = file.string();
  path_with_nul.push_back('\0');
  path_with_nul.append("ignored");

  ExpectRejected(path_with_nul);
}

}  // namespace netconf
