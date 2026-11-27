// SPDX-License-Identifier: GPL-2.0-or-later

#include "CommonTestDependencies.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <memory>
#include <string>

#include "IBridgeManager.hpp"
#include "IEthernetInterfaceFactory.hpp"
#include "IHostnameWillChange.hpp"
#include "IIPManager.hpp"
#include "InterfaceConfigManager.hpp"
#include "JsonConverter.hpp"
#include "MockIBridgeInformation.hpp"
#include "MockIDipSwitch.hpp"
#include "MockIEventManager.hpp"
#include "MockINetDevManager.hpp"
#include "MockIPersistencePortConfigs.hpp"
#include "MockIPersistenceProvider.hpp"
#include "NetworkConfigBrain.hpp"
#include "Status.hpp"

using testing::_;
using testing::NiceMock;
using testing::Return;

namespace netconf {

namespace fs = ::std::filesystem;

namespace {

class MockIBridgeManager : public IBridgeManager {
 public:
  MOCK_CONST_METHOD1(ApplyBridgeConfiguration, Status(BridgeConfig &config));
};

class MockIIPManager : public IIPManager {
 public:
  MOCK_METHOD0(ApplyTempFixIpConfiguration, Status());
  MOCK_METHOD1(ApplyIpConfiguration, Status(const IPConfigs &config));
  MOCK_METHOD1(ApplyDipConfiguration, Status(const DipSwitchIpConfig &dip_switch_ip_config));
  MOCK_METHOD2(ApplyIpConfiguration, Status(const IPConfigs &ip_configs,
          const DipSwitchIpConfig &dip_switch_ip_config));
  MOCK_CONST_METHOD2(ValidateIPConfigs, Status(const IPConfigs &configs, const Interfaces &interfaces));
  MOCK_CONST_METHOD0(GetIPConfigs, IPConfigs());
  MOCK_CONST_METHOD0(GetCurrentIPConfigs, IPConfigs());
  MOCK_METHOD2(OnDynamicIPEvent, void(const Interface &interface, DynamicIPEventAction action));
  MOCK_METHOD0(OnHostnameChanged, void());
};

class MockIHostnameWillChange : public IHostnameWillChange {
 public:
  MOCK_METHOD0(OnReloadHostConf, void());
};

class StubEthernetInterfaceFactory : public IEthernetInterfaceFactory {
 public:
  ::std::unique_ptr<IEthernetInterface> getEthernetInterface(Interface /*interface*/) override {
    return nullptr;
  }
};

}  // namespace

class ANetworkConfigBrain : public testing::Test {
 public:
  NiceMock<MockIBridgeManager> bridge_manager_;
  NiceMock<MockIInterfaceManagerInformation> bridge_information_;
  NiceMock<MockIIPManager> ip_manager_;
  NiceMock<MockIEventManager> event_manager_;
  NiceMock<MockIPersistenceProvider> persistence_provider_;
  NiceMock<MockIDipSwitch> dip_switch_;
  NiceMock<MockINetDevManager> netdev_manager_;
  NiceMock<MockIPersistencePortConfigs> interface_config_persistence_;
  NiceMock<MockIHostnameWillChange> hostname_manager_;
  StubEthernetInterfaceFactory eth_factory_;

  ::std::unique_ptr<InterfaceConfigManager> interface_config_manager_;
  ::std::unique_ptr<NetworkConfigBrain> brain_;

  fs::path test_dir_;
  ::std::string backup_file_;

  void SetUp() override {
    interface_config_manager_ = ::std::make_unique<InterfaceConfigManager>(netdev_manager_,
                                                                           interface_config_persistence_, eth_factory_,
                                                                           event_manager_);
    brain_ = ::std::make_unique<NetworkConfigBrain>(bridge_manager_, bridge_information_, ip_manager_, event_manager_,
                                                    persistence_provider_, dip_switch_, *interface_config_manager_,
                                                    netdev_manager_, hostname_manager_);

    ::std::string template_path = "/tmp/network_config_brain_test_XXXXXX";
    ASSERT_NE(nullptr, ::mkdtemp(template_path.data()));
    test_dir_ = fs::path { template_path };

    // /tmp is a permitted backup directory, so this path passes ResolveBackupFilePath.
    backup_file_ = (test_dir_ / "backup.txt").string();
    ::std::ofstream stream(backup_file_);
    stream << "netconfd.version=1\n";
    stream.close();
  }

  void TearDown() override {
    ::std::error_code error_code;
    fs::remove_all(test_dir_, error_code);
  }

  static Status StatusOfReply(const ::std::string &reply) {
    JsonConverter jc;
    Status reported;
    auto conversion = jc.FromJsonString(reply, reported);
    EXPECT_TRUE(conversion.IsOk()) << conversion.ToString();
    return reported;
  }

  static void ExpectGenericBackupFileError(const ::std::string &reply) {
    auto reported = StatusOfReply(reply);
    EXPECT_EQ(StatusCode::BACKUP_FILE_INVALID, reported.GetStatusCode());
    // The reason may quote the path or the content of the file, it must not leave the device.
    EXPECT_TRUE(reported.GetParameter().empty()) << reply;
  }
};

TEST_F(ANetworkConfigBrain, ReportsARejectedBackupPathWithoutTheRejectionReason) {
  ExpectGenericBackupFileError(brain_->Backup("/etc/passwd", ""));
}

TEST_F(ANetworkConfigBrain, ReportsARelativeBackupPathWithoutTheRejectionReason) {
  ExpectGenericBackupFileError(brain_->Backup("backup.txt", ""));
}

TEST_F(ANetworkConfigBrain, ReportsAFailedBackupWithoutTheFileDetails) {
  EXPECT_CALL(persistence_provider_, Backup(_, _)).WillOnce(
      Return(Status { StatusCode::BACKUP_FILE_INVALID, "Failed to write file " + backup_file_ }));

  ExpectGenericBackupFileError(brain_->Backup(backup_file_, ""));
}

TEST_F(ANetworkConfigBrain, ReportsARejectedRestorePathWithoutTheRejectionReason) {
  ExpectGenericBackupFileError(brain_->Restore("/etc/shadow"));
}

TEST_F(ANetworkConfigBrain, ReportsAnUnparsableBackupFileWithoutItsContent) {
  EXPECT_CALL(persistence_provider_, Read(_, _, _)).WillOnce(Return(Status { }));
  EXPECT_CALL(persistence_provider_, Restore(_, _, _, _, _, _)).WillOnce(
      Return(Status { StatusCode::BACKUP_FILE_INVALID,
          "JSON convert error: parse error at line 1, column 5: last read: 'secret'" }));

  ExpectGenericBackupFileError(brain_->Restore(backup_file_));
}

TEST_F(ANetworkConfigBrain, KeepsTheStatusOfAFailedInternalPersistenceWrite) {
  EXPECT_CALL(persistence_provider_, Read(_, _, _)).WillOnce(Return(Status { }));
  EXPECT_CALL(persistence_provider_, Restore(_, _, _, _, _, _)).WillOnce(
      Return(Status { StatusCode::FILE_WRITE, "/etc/specific/netconfd.json" }));

  auto reported = StatusOfReply(brain_->Restore(backup_file_));

  EXPECT_EQ(StatusCode::FILE_WRITE, reported.GetStatusCode());
}

}  // namespace netconf
