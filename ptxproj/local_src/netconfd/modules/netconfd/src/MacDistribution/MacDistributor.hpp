// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "IDeviceTypeLabel.hpp"
#include "IMacDistributor.hpp"
#include "INetDevManager.hpp"
#include "NetDev.hpp"
#include "Types.hpp"

namespace netconf {

class MacDistributor : public IMacDistributor {
 public:
  MacDistributor(MacAddress mac_address, uint32_t mac_inc, INetDevManager &netdev_manager);
  ~MacDistributor() override = default;

  MacDistributor(const MacDistributor &) = delete;
  MacDistributor &operator=(const MacDistributor &) = delete;
  MacDistributor(const MacDistributor &&)           = delete;
  MacDistributor &operator=(const MacDistributor &&) = delete;

  void AssignMacs(NetDevs &net_devs) override;

 private:
  MacAddress base_mac_address_;
  uint32_t mac_inc_;

  INetDevManager &netdev_manager_;

  uint32_t mac_counter_;

  void AssignFullMacSupport(NetDevs &net_devs);
  void AssignSingleMacSupport(NetDevs &net_devs);
  void AssignMultipleMacSupport(NetDevs &net_devs);

  void AssignMac(NetDevPtr &net_dev, MacAddress mac);
  void AssignMac(NetDevPtr &net_dev);
  void AssignMacAndIncrement(NetDevPtr &net_dev);

  bool IsMacAddressAssignmentMultiple(uint32_t mac_count, uint32_t port_count) const;
  bool IsMacAddressAssignmentFull(uint32_t mac_count, uint32_t port_count) const;
  bool UsePnCompatibleLastBridgeMacLayout(const NetDevs &net_devs, const NetDevPtr &last_bridge) const;
  NetDevPtr GetLastBridge(const NetDevs &net_devs) const;

  uint32_t GetAssignedPortCount(const NetDevPtr &net_dev) const;
  bool BridgeHasMoreThenOneAssignedPort(NetDevPtr& net_dev) const;
  bool BridgeHasOneAssignedPort(NetDevPtr& net_dev) const;

};

}  // namespace netconf
