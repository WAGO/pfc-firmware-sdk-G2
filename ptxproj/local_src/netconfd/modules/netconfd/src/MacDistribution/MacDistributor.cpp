// SPDX-License-Identifier: GPL-2.0-or-later

#include "MacDistributor.hpp"

#include <optional>
#include <set>

#include <boost/algorithm/string.hpp>
#include <gsl/gsl>

#include "Logger.hpp"
#include "alphanum.hpp"

namespace netconf {

namespace {

int DetermineBridgeMacIncrement(Interface &interface) {
  auto last_index = interface.GetName().find_last_not_of("0123456789");
  if (last_index != ::std::string::npos) {
    try {
      return std::stoi(interface.GetName().substr(last_index + 1));
    } catch (...) {
      /* NOP */
    }
  }
  return -1;
}

}  // namespace

MacDistributor::MacDistributor(MacAddress mac_address, uint32_t mac_inc,
                               INetDevManager &netdev_manager)
    : base_mac_address_{mac_address},
      mac_inc_{mac_inc},
      netdev_manager_{netdev_manager},
      mac_counter_{0} {
}

void MacDistributor::AssignMacs(NetDevs &net_devs) {
  auto sort_alphanum = [](const NetDevPtr &lhs, const NetDevPtr &rhs) {
    return doj::alphanum_comp(lhs->GetInterface().GetName(), rhs->GetInterface().GetName()) < 0;
  };
  ::std::sort(net_devs.begin(), net_devs.end(), sort_alphanum);

  mac_counter_ = 0;

  auto port_count = static_cast<uint32_t>(::std::count_if(net_devs.begin(), net_devs.end(), [&](NetDevPtr netdev) {
    return DeviceTypeIsAnyOf(netdev->GetDeviceType(), DeviceType::Port);
  }));

  if (IsMacAddressAssignmentFull(mac_inc_, port_count)) {
    AssignFullMacSupport(net_devs);
  } else if (IsMacAddressAssignmentMultiple(mac_inc_, port_count)) {
    AssignMultipleMacSupport(net_devs);
  } else {
    AssignSingleMacSupport(net_devs);
  }
}

void MacDistributor::AssignMac(NetDevPtr &net_dev, MacAddress mac) {
  netdev_manager_.SetMac(net_dev, mac.ToString());
}

void MacDistributor::AssignMac(NetDevPtr &net_dev) {
  auto mac = base_mac_address_.Increment(mac_counter_);
  AssignMac(net_dev, mac);
}

void MacDistributor::AssignMacAndIncrement(NetDevPtr &net_dev) {
  auto mac = base_mac_address_.Increment(mac_counter_);
  AssignMac(net_dev, mac);
  mac_counter_++;
}

void MacDistributor::AssignSingleMacSupport(NetDevs &net_devs) {
  auto assign_macs = [&](NetDevPtr &net_dev) {
    if (net_dev->GetDeviceType() == DeviceType::Bridge || net_dev->GetDeviceType() == DeviceType::Port) {
      AssignMac(net_dev, base_mac_address_);
    }
  };

  ::std::for_each(net_devs.begin(), net_devs.end(), assign_macs);
}

void MacDistributor::AssignMultipleMacSupport(NetDevs &net_devs) {
  auto assign_mac_to_bridge = [&](NetDevPtr &net_dev) {
    if (net_dev->GetDeviceType() == DeviceType::Bridge) {
      AssignMac(net_dev, base_mac_address_);
    }
  };

  ::std::for_each(net_devs.begin(), net_devs.end(), assign_mac_to_bridge);
  mac_counter_++;

  auto assign_mac_to_ports = [&](NetDevPtr &net_dev) {
    if (net_dev->GetDeviceType() == DeviceType::Port) {
      AssignMacAndIncrement(net_dev);
    }
  };

  ::std::for_each(net_devs.begin(), net_devs.end(), assign_mac_to_ports);
}

void MacDistributor::AssignFullMacSupport(NetDevs &net_devs) {
  auto last_bridge = GetLastBridge(net_devs);
  auto use_pn_compatible_last_bridge = UsePnCompatibleLastBridgeMacLayout(net_devs, last_bridge);

  ::std::set<uint32_t> used_incs;
  ::std::list<uint32_t> available_incs;
  for (uint32_t i = 0; i < mac_inc_; ++i) {
    available_incs.push_back(i);
  }

  ::std::optional<uint32_t> last_bridge_increment;
  ::std::list<uint32_t> pn_reserved_incs;

  auto assign_mac_to_bridge = [&](NetDevPtr &net_dev) {
    if (net_dev->GetDeviceType() == DeviceType::Bridge) {
      LOG_DEBUG("assign_mac_to_bridge: " << net_dev->GetName());

      auto name    = net_dev->GetInterface();
      auto inc_num = DetermineBridgeMacIncrement(name);

      if ((inc_num >= 0) && (static_cast<uint32_t>(inc_num) < mac_inc_)) {
        if (used_incs.find(static_cast<uint32_t>(inc_num)) != used_incs.end()) {
          LogError("Mac for interface index " + ::std::to_string(inc_num) + " has already been assigned. " + net_dev->GetName() + " was not assigned a MAC.");
          return;
        }

        used_incs.insert(static_cast<uint32_t>(inc_num));
        auto it = ::std::find(available_incs.begin(), available_incs.end(), inc_num);
        if (it != available_incs.end()) {
          available_incs.erase(it);
        }

        AssignMac(net_dev, base_mac_address_.Increment(static_cast<uint32_t>(inc_num)));

        if (use_pn_compatible_last_bridge && net_dev == last_bridge) {
          last_bridge_increment = inc_num;

          auto assigned_port_count = GetAssignedPortCount(net_dev);
          for (uint32_t i = 0; i < assigned_port_count && i < 2; ++i) {
            auto next_inc = static_cast<uint32_t>(inc_num) + i + 1;
            if (next_inc < mac_inc_) {
              pn_reserved_incs.push_back(next_inc);
              used_incs.insert(next_inc);
              auto it_avail = ::std::find(available_incs.begin(), available_incs.end(), next_inc);
              if (it_avail != available_incs.end()) {
                available_incs.erase(it_avail);
              }
            }
          }
        }
      } else {
        LogWarning("MAC increment couldn't be determined, taking base: " + net_dev->GetInterface().GetName());
        AssignMac(net_dev, base_mac_address_);
      }
    }
  };

  ::std::for_each(net_devs.begin(), net_devs.end(), assign_mac_to_bridge);

  auto assign_from_available = [&](NetDevPtr &net_dev) {
    LOG_DEBUG("assign_from_available: " << net_dev->GetName());
    if (!available_incs.empty()) {
      auto inc = available_incs.front();
      available_incs.pop_front();
      AssignMac(net_dev, base_mac_address_.Increment(inc));
    } else {
      LogWarning("No MAC increment left, taking base MAC: " + net_dev->GetInterface().GetName());
      AssignMac(net_dev, base_mac_address_);
    }
  };

  auto assign_mac_to_ports = [&](NetDevPtr &net_dev) {
    if (net_dev->GetDeviceType() == DeviceType::Port) {
      LOG_DEBUG("assign_mac_to_ports: " << net_dev->GetName());
      auto bridge = netdev_manager_.GetParent(net_dev);

      if (use_pn_compatible_last_bridge && bridge && bridge == last_bridge && last_bridge_increment) {
        auto assigned_ports = netdev_manager_.GetChildren(bridge);
        ::std::sort(assigned_ports.begin(), assigned_ports.end(), [](const NetDevPtr &lhs, const NetDevPtr &rhs) {
          return doj::alphanum_comp(lhs->GetInterface().GetName(), rhs->GetInterface().GetName()) < 0;
        });
        auto port_it = ::std::find_if(assigned_ports.begin(), assigned_ports.end(), [&](const NetDevPtr &port) {
          return port == net_dev;
        });

        if (port_it != assigned_ports.end()) {
          auto port_index = static_cast<uint32_t>(::std::distance(assigned_ports.begin(), port_it));
          if (port_index < pn_reserved_incs.size()) {
            auto pn_it = pn_reserved_incs.begin();
            ::std::advance(pn_it, port_index);
            AssignMac(net_dev, base_mac_address_.Increment(*pn_it));
            return;
          }
        }
      }

      if (BridgeHasMoreThenOneAssignedPort(bridge)) {
        LOG_DEBUG("assign_mac_to_ports: " << net_dev->GetName() << " has more then one assigned port");
        assign_from_available(net_dev);
      } else if (BridgeHasOneAssignedPort(bridge)) {
        LOG_DEBUG("assign_mac_to_ports: " << net_dev->GetName() << " has one assigned port");
        AssignMac(net_dev, bridge->GetMac());
      } else if (!bridge) {
        LOG_DEBUG("assign_mac_to_ports: " << net_dev->GetName() << " has no bridge");
        assign_from_available(net_dev);
      }
    }
  };

  ::std::for_each(net_devs.begin(), net_devs.end(), assign_mac_to_ports);
}

bool MacDistributor::IsMacAddressAssignmentMultiple(uint32_t mac_count, uint32_t port_count) const {
  if (not IsMacAddressAssignmentFull(mac_count, port_count) && not(mac_count == 1)) {
    if (mac_count >= port_count) {
      return true;
    }
  }
  return false;
}

bool MacDistributor::IsMacAddressAssignmentFull(uint32_t mac_count, uint32_t port_count) const {
  auto max_bridges_with_exclusiv_mac = port_count / 2;
  auto required_macs                 = port_count + max_bridges_with_exclusiv_mac;

  return mac_count >= required_macs;
}

bool MacDistributor::UsePnCompatibleLastBridgeMacLayout(const NetDevs &net_devs, const NetDevPtr &last_bridge) const {
  if (!last_bridge) {
    return false;
  }

  auto last_bridge_ports = GetAssignedPortCount(last_bridge);
  if (last_bridge_ports == 0) {
    return false;
  }

  auto last_bridge_name = last_bridge->GetInterface();
  auto last_bridge_inc = DetermineBridgeMacIncrement(last_bridge_name);

  if (last_bridge_inc < 0 || static_cast<uint32_t>(last_bridge_inc) >= mac_inc_) {
    return false;
  }

  auto required_offset = static_cast<uint32_t>(last_bridge_inc) + ::std::min(last_bridge_ports, 2U);
  return required_offset < mac_inc_;
}

NetDevPtr MacDistributor::GetLastBridge(const NetDevs &net_devs) const {
  auto bridge_it = ::std::find_if(net_devs.rbegin(), net_devs.rend(), [](const NetDevPtr &net_dev) {
    return net_dev && (net_dev->GetDeviceType() == DeviceType::Bridge);
  });

  if (bridge_it == net_devs.rend()) {
    return nullptr;
  }

  return *bridge_it;
}

uint32_t MacDistributor::GetAssignedPortCount(const NetDevPtr &net_dev) const {
  if (!net_dev) {
    return 0;
  }

  return static_cast<uint32_t>(netdev_manager_.GetChildren(net_dev).size());
}

bool MacDistributor::BridgeHasMoreThenOneAssignedPort(NetDevPtr& net_dev) const {
  if (net_dev) {
    return (GetAssignedPortCount(net_dev) > 1);
  }
  return false;
}

bool MacDistributor::BridgeHasOneAssignedPort(NetDevPtr& net_dev) const {
  if (net_dev) {
    return (GetAssignedPortCount(net_dev) == 1);
  }
  return false;
}

}  // namespace netconf
