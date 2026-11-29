# bxi_pci_drv

同一个 main 分支保存 PCI 测试工具源码、公共头和两种架构的闭源 SDK。SDK 无源码；make 编译 drv_test、motor_test，不重编 libbxi_pci_drv.a。

| 文件 | 架构 | SHA256 |
| --- | --- | --- |
| lib/libbxi_pci_drv.a | x86_64 | `2af265d095d49a8976955fa9531e7dd4068c1b6dd256814dfa88a2682d82b875` |
| lib/libbxi_pci_drv_arm.a | aarch64 | `daac39670682c324193e52417cea8ad3aa24d6df9e88a1a37a2fd278d65291c9` |
| lib/bxi_pci_drv.h | 共用头 | `ba19a5dca54c84748777f70a813c92499e2c214da3da9a1835151c83caee5f2f` |

2026-11-24 修正来源：x86 SDK 使用本仓库 `a4c0ea1c11564d57831ffe424ae11e68f91ee66f:lib/libbxi_pci_drv.a`，恢复 `set_gpio` 通过 `pcie_gpio_tx_get` 读取输出再修改的修复。此前统一依赖时误用 pkg_src f3aef6b 内置的旧 2a8ee966 版本，导致143启动时后续GPIO操作覆盖电机电源位。ARM SDK 保持 `cd2913f54875faffb5faeb36ad04bafe6763e43d:lib/libbxi_pci_drv.a`（经 pkg_src simon_dev 2cc8f2f / f3aef6b 引入）；公共头逐字一致，不变更轮询实现。

在上一级 hardware_packge 执行 `make`、`make x86` 或 `make arm`，统一生成最终 ROS 安装包。独立在本目录 `make` 仅用本机编译器构建测试程序，缓存默认 ~/.cache/bxi-build/pci-native，交叉工具链通过 FLAGS_USER 传给 CMake。

**drv_test、motor_test 会操作 PCI、电源和电机，不能直接执行作为普通编译验收。** 统一构建只检查其目标架构，不运行它们。

升级 SDK 时需同步核对公共头及目标架构并更新本表；本地父仓库构建仍使用 pkg_src/hardware_elf3 的默认固定 SHA256，升级时同步更新默认值。CI 从固定 PCI 提交提取并校验对应头文件与库的 SHA256，不必每次手工修改源码仓库的校验值。

## GitHub Actions 联动

推送 `main` 后，`Build PCI tools and update ROS sources` 分别在 Ubuntu 22.04 x86/ARM64 编译并检查 `drv_test`、`motor_test` 架构，不运行硬件。两套通过后，向 [bxi_ros2_pkg_src](https://github.com/bxirobotics/bxi_ros2_pkg_src) 发送 `pci-driver-updated` 通知；源码仓库自动提交 `pci-version.txt` 更新，触发 ROS 双架构构建，再原子更新 [bxi_ros2_pkg](https://github.com/bxirobotics/bxi_ros2_pkg) 的 `main` 和 `arm64`。

本仓库和源码仓库均需配置 Actions Secret `BXI_RELEASE_TOKEN`，授权读取本仓库、写入源码及产物仓库。需先把源码仓库的接收 workflow 发布到默认分支 `master`。完整权限与首次启用顺序见源码仓库 README 的「一次性 Actions 配置」。仅在本地 commit 不会触发 CI，需 push `main`。
