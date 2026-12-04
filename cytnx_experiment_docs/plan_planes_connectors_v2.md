---
name: 平面连接器拓扑 v2
overview: 以 Plane、Site、Connector、DTO 四个词重画 Cytnx 的分层：Network、Tensor、Algebra、Realization、Memory、Distribution 各为独立平面，每个平面内部是一张 site 网络，平面之间只有一对一的 Connector。原 v1 计划文件保留不动。
todos:
  - id: confirm-planes
    content: 确认平面清单与九条一对一连接器
    status: pending
  - id: decide-rule-wording
    content: 决定规则原文中的角色词汇是否保持原样
    status: pending
  - id: copy-rules
    content: 按规则原样汇入计划复制 .cursor/rules
    status: pending
  - id: draft-prg-rg
    content: 草拟根 .prg、P_SSOT DTO 与各平面 .rg
    status: pending
isProject: false
---

# Cytnx × rg-framework 平面与连接器拓扑（v2）

## 0. 这一版的约定

- 文件里只用四个词：**Plane（平面）**、**Site（平面内的节点）**、**Connector（连接器）**、**DTO**。
- 平面之间只能经 Connector 通讯，每个 Connector 只连一对平面。
- 每个平面内部是一张 site 网络，site 之间的连线也是 DTO 契约，写在该平面的 `.rg`。
- Checker 的检查范围是一个平面：只看它在每个 Connector 登记的输入 DTO 与输出 DTO 是否符合契约，不往下游平面追查实现。各平面独立合规，DTO 契约把它们接起来。
- 实现层 AST 如何落实这些契约、各 site 如何登记，由人类设计师在 `.rg` 规定，agent 依 `.rg` 写代码。本计划不描述 AST。
- 命名暂定：带标签、带物理性质的物件叫 **Tensor**；无标签的数学数组叫 **Array / Matrix**。`UniTensor` 与旧 `Tensor` 的最终名称留待框架被接受后再定。

## 1. 平面清单

- **P_SSOT**：全系统唯一的 DTO 字典。内容包括 dtype、shape、label、bond、symmetry 规则、network 描述、各类 handle、placement 描述、capability 描述、错误码。没有行为。
- **P_Presentation**：Python wrapper、C++ 公开门面、图形与文字渲染（`Network.Diagram`、`print_diagram`）。
- **P_Network**：多个 Tensor 依 bond label 组成的网络、收缩顺序规划、`ncon`、Krylov 求解（`LinOp`、Lanczos、Arnoldi）。
- **P_Tensor**：带标签的物理 Tensor。包括 Bond、Symmetry、费米符号、区块结构、二元收缩、截断、`Physics` 局域算符目录。
- **P_Algebra**：纯数学的 Matrix、Vector、Array 与线性代数契约、类型提升、数值不变量。这一层没有任何厂商库或内存表示用词。
- **P_Realization**：每一种具体实现各为一个 site：CPU 原生、MKL、OpenBLAS、HPTT、ARPACK、CUDA 原生、cuBLAS/cuSOLVER、cuTENSOR、cuQuantum、对角结构、格式转换，以及各库的 handle 与 workspace。
- **P_Memory**：缓冲区所有权、分配与释放、共享引用、主机与设备间搬运、放置。承接原 `Storage` 的职责。
- **P_Distribution**：多 GPU 与集群的设备拓扑、数据切分、集体通信（NCCL、MPI 一类）。这是 Cytnx 现在没有的能力，只先保留 DTO 位置，不改现有行为。
- **P_Persistence**：二进位编解码（魔数 555/556）与 `.net` 文件。
- **P_Test**：唯读测试晶格，封装 `tests/` 与 `pytests/`。

## 2. 连接器（全部一对一）

- Conn_Presentation_Network
- Conn_Presentation_Tensor
- Conn_Network_Tensor
- Conn_Tensor_Algebra
- Conn_Algebra_Realization：**弹性发生在这里**。它读取各 Realization site 登记的 capability DTO，依输入 handle 所在位置、dtype、是否连续，选择可用实现或要求转换。
- Conn_Realization_Memory
- Conn_Memory_Distribution
- Conn_Tensor_Persistence
- Conn_Network_Persistence

```mermaid
flowchart LR
  SSOT["P_SSOT: DTO dictionary"]
  Pres["P_Presentation"]
  Net["P_Network"]
  Ten["P_Tensor"]
  Alg["P_Algebra"]
  Real["P_Realization"]
  Mem["P_Memory"]
  Dist["P_Distribution"]
  Pers["P_Persistence"]
  Test["P_Test: read-only"]

  Pres ---|"Conn_Presentation_Network"| Net
  Pres ---|"Conn_Presentation_Tensor"| Ten
  Net ---|"Conn_Network_Tensor"| Ten
  Ten ---|"Conn_Tensor_Algebra"| Alg
  Alg ---|"Conn_Algebra_Realization"| Real
  Real ---|"Conn_Realization_Memory"| Mem
  Mem ---|"Conn_Memory_Distribution"| Dist
  Ten ---|"Conn_Tensor_Persistence"| Pers
  Net ---|"Conn_Network_Persistence"| Pers

  SSOT -.->|"schema read"| Net
  SSOT -.->|"schema read"| Ten
  SSOT -.->|"schema read"| Alg
  SSOT -.->|"schema read"| Real
  SSOT -.->|"schema read"| Mem
  Test -.->|"observe"| Pres
```

## 3. 检查范围示例

- P_Network 的检查：它在 Conn_Network_Tensor 登记发出「收缩请求 DTO」、收到「结果 DTO」。只验证这两个 DTO 的使用是否合契约。Tensor 内部怎么做对称性、怎么拆区块，不在这个检查里。
- P_Tensor 的检查：它在 Conn_Network_Tensor 的入口收到请求、在 Conn_Tensor_Algebra 发出矩阵级请求。只验证入口与出口。
- 整图收缩（例如 cuTensorNet）的合法路径：P_Network 发请求给 P_Tensor，P_Tensor 判断物理合法性后发多数组收缩请求给 P_Algebra，经 Conn_Algebra_Realization 选到 cuQuantum site，缓冲区由 P_Memory 提供。没有任何跨层箭头。

## 4. 弹性的合法写法

- 每个 Realization site 在自己的 `.rg` 里登记一份 capability DTO，字段暂定：`realization_id`、`memory_domain`、`device_kinds`、`dtype_set`、`dependency_tags`、`permitted_ops`、`constraints`。
- `constraints` 要能写出现有限制，例如 GPU 非连续原地乘除须先连续化（#988）、整数不进 SVD。
- Conn_Algebra_Realization 只依这些 DTO 决定路由与转换。新增或移除一个实现，只改该 site 的登记与 `.rg`，上层平面不动。

## 5. Cytnx 现有模块对应

- P_SSOT：`Type.hpp`、`Scalar.hpp`、`Accessor.hpp`、`cytnx_error.hpp`、`Device.hpp` 中的纯标识。
- P_Presentation：`pybind/*.cpp`、`cytnx/*.py`（含 `Network_conti.py`）、`cytnx.hpp`。
- P_Network：`Network*`、`contraction_tree`、`search_tree`、`ncon`、`Gncon`（重复，退役）、`LinOp`、Lanczos、Arnoldi。
- P_Tensor：`UniTensor.hpp` 及四个子类、`Bond`、`Symmetry`、`Physics`、`UniTensor` 版的 `linalg` 多载。
- P_Algebra：旧 `Tensor` 的数学契约、`src/linalg` 的纯数学部分、`algo`、`random`、`stat`、`Generator`。
- P_Realization：`src/backend/*_internal_cpu`、`*_internal_gpu`、`lapack_wrapper`、HPTT、ARPACK、`cutensornet`、`cuLibraryHandle_gpu`。
- P_Memory：`Storage*`、`StorageImplementation`、`Device.cpp`、`Device_gpu.cu`。
- P_Distribution：现有代码没有对应，属新增位置。
- P_Persistence：散落在各类中的 `_Save` / `_Load` 与 `.net` 读写。
- P_Test：`tests/`、`pytests/`。

## 6. 待你决定

- 规则原文（`aise-00` 第 18 行、`aise-02` §2.3、`.prg` 角色枚举）仍含有你要求不出现在文件里的那组词。规则是否保持原样，还是要改写，需要你定。本计划已避开这些词。
- Presentation 直接连 Tensor 是否合法：使用者会直接操作 Tensor，不经 Network。目前画成两条独立 Connector。
- Algebra 是否要对使用者开放（例如直接对无标签数组做 SVD）。若要，需要再加一条 Conn_Presentation_Algebra。
- Krylov 求解放 P_Network 还是独立平面。
- 分散式算法需要 Realization 知道数据切分。目前只能经 P_Memory 的 handle 携带切分 DTO，是否足够。
- 数值红线不变：收缩平手规则、dtype 提升、费米符号属于人类审核项。

## 7. 执行顺序

- 先按《规则原样汇入计划》复制 `.cursor/rules`。
- 再写根 `.prg`（DRAFT）、P_SSOT 的 DTO 草稿、各平面 `.rg` 草稿，交人类签署。
- 之后挑一条垂直切片（Algebra、Realization、Memory 最小路径）试行。
