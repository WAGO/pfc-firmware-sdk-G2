// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "Types.hpp"
#include "DipSwitch.hpp"
#include "IPersistenceProvider.hpp"
#include "IFileEditor.hpp"
#include "IBackupRestore.hpp"
#include "IPersistence.hpp"

namespace netconf {

class PersistenceExecutor : public IPersistenceProvider, public IPersistence<InterfaceConfigs> {
 public:
  PersistenceExecutor(const ::std::string &persistence_path, IFileEditor &file_editor, IBackupRestore &backup_restore,
                      IBackupRestore &legacy_restore, IDipSwitch &dip_switch);
  ~PersistenceExecutor() override = default;

  PersistenceExecutor(const PersistenceExecutor&) = delete;
  PersistenceExecutor& operator=(const PersistenceExecutor&) = delete;
  PersistenceExecutor(const PersistenceExecutor&&) = delete;
  PersistenceExecutor& operator=(const PersistenceExecutor&&) = delete;

  Status Write(const BridgeConfig &config) override;
  Status Read(BridgeConfig &config) override;

  Status Write(const IPConfigs &configs) override;
  Status Read(IPConfigs &configs) override;

  Status Write(const InterfaceConfigs &configs) override;
  Status Read(InterfaceConfigs &configs) override;

  Status Write(const DipSwitchIpConfig &config) override;
  Status Read(DipSwitchIpConfig &config) override;

  Status Write(const Interfaces &config) override;
  void Read(Interfaces &config) override;

  Status Read(BridgeConfig &config, IPConfigs &configs, Interfaces& interfaces) override;

  Status Backup(const std::string &file_path, const std::string &targetversion) override;
  Status Restore(const ::std::string &file_path, BridgeConfig &bridge_config, IPConfigs &ip_configs,
                 InterfaceConfigs &interface_configs, DipSwitchIpConfig &dip_switch_config, Interfaces &interfaces)
                     override;
  uint32_t GetBackupParameterCount() const override;

 private:
  const ::std::uint32_t persistence_version_ = 1;
  ::std::string persistence_path_;
  ::std::string interface_config_file_path_;
  IFileEditor &file_editor_;
  IBackupRestore &backup_restore_;
  IBackupRestore &legacy_restore_;

  InterfaceConfigs current_interface_configs_;
  IPConfigs current_ip_configs_;
  DipSwitchIpConfig current_dip_switch_config_;
  BridgeConfig current_bridge_config_;
  Interfaces current_interfaces_;

  IDipSwitch &dip_switch_;

  Status UpdateNetconfdJson() const;
  Status ReadNetconfdJson();
  Status ReadInterfaceConfigJson();

  // Reads and parses the caller provided backup file, no internal persistence file is touched here.
  Status ParseBackupFile(const ::std::string &file_path, BridgeConfig &bridge_config, IPConfigs &ip_configs,
                         InterfaceConfigs &interface_configs, DipSwitchIpConfig &dip_switch_config,
                         Interfaces &interfaces);

  void ModifyBr0AddressToDipSwitch(IPConfigs &current_ip_configs);
};

} /* namespace netconf */
