---
name: rg合规拓扑v3
overview: 依 AISE RFC-01 的 0.2、1.1、1.3、1.5、2.1–2.4 重新定稿：五个平面、P_Compute 内按角色切分站点、Krylov 改为 DTO 请求与回应。旧的十平面版本保留，不覆盖。
todos: []
isProject: false
---

# rg 合规拓扑 v3（五平面 + 站点角色）

## 一、为什么推翻十平面版本

- **0.2 规定五个平面**：Presentation、Compute、Persistence（含 Ephemeral）、Connector、SSOT。`P_Network`、`P_Tensor`、`P_Algebra` 等十个平面都不在这个清单里，应改为 `P_Compute` 内的站点。
- **2.1 禁止跨平面 AST Import**：pybind 层直接 import 计算层 C++ 会触发 `ERR_MACROSCOPIC_ENTANGLEMENT_VIOLATION`。
- **2.3 限制 DOMAIN_CORE 的依赖**：只能 import 纯接口（InterfaceDeclaration / TypeAlias），不能依赖带方法的具体类。`Tensor`、`UniTensor`、`LinOp` 都是带方法的类。
- **2.4 限制 PORT 签名**：参数与返回值不能是带方法成员的对象，否则触发 `ERR_STATE_LEAKAGE_VIA_NON_DTO`。所以跨站点的数据只能是句柄加 DTO。

## 二、五个平面

```mermaid
flowchart LR
  SSOT["P_SSOT: DTO and schema only"]
  Pres["P_Presentation: Python and C++ facade, handle holders"]
  Comp["P_Compute: all domain sites, by role"]
  Pers["P_Persistence: codecs and files"]
  CPC{{"Conn_Presentation_Compute"}}
  CCP{{"Conn_Compute_Persistence"}}

  Pres --- CPC --- Comp
  Comp --- CCP --- Pers
  SSOT -.-> Pres
  SSOT -.-> Comp
  SSOT -.-> Pers
```

- 每条连接器只连一对平面。连接器上只传 DTO 与句柄，不传对象。
- Test lattice 依 0.5 是只读的独立晶格，不计入实现平面。
- `Distribution` 没有现有代码，不建平面，等真正需要时再加。

## 三、P_Compute 内的站点与角色

角色只用 2.2 的枚举：DOMAIN_CORE、PORT、ADAPTER、UI_SHELL、COMPOSITION_ROOT。

- **网络与张量**
  - `network_contract_core`（DOMAIN_CORE）：收缩规划与 label 接线，只持有 `TensorHandleDto`。
  - `network_tensor_port`（PORT）
  - `tensor_physics_core`（DOMAIN_CORE）：标签、方向、对称性、费米符号、区块规则。
  - `tensor_algebra_port`（PORT）
- **配置策略**
  - `placement_policy_core`（DOMAIN_CORE）：产出 `PlacementDecisionDto`，内容包括 device、memory domain、区块布局、同 device 规则。
  - `placement_decision_port`（PORT）
- **代数与实现**
  - `algebra_abstract_core`（DOMAIN_CORE）：类型提升与数组语义。
  - `algebra_realization_port`（PORT）
  - `realization_placement_broker`（COMPOSITION_ROOT）：读取各族的 capability DTO，选择 ADAPTER。
  - `realization_native_adapter`、`realization_blas_adapter`、`realization_arpack_adapter`、`realization_hptt_adapter`、`realization_cuda_adapter`、`realization_cutensor_adapter`、`realization_cuquantum_adapter`（ADAPTER，各自实现 `algebra_realization_port`）
- **内存**
  - `memory_buffer_port`（PORT）
  - `memory_host_adapter`、`memory_gpu_adapter`（ADAPTER）
- **Krylov（新增位置）**
  - `krylov_solver_core`（DOMAIN_CORE）：Lanczos、Arnoldi 的迭代与小矩阵求解，只依赖两个 PORT 与 DTO。
  - `krylov_operator_port`（PORT）：请求 DTO `{handle_in}`，回应 DTO `{handle_out}`。
  - `krylov_vector_port`（PORT）：内积、加权相加、范数，全部以句柄为参数。
  - `krylov_tensor_adapter`（ADAPTER）：把 `tensor_algebra_port` 翻译成 `krylov_vector_port`。费米符号与 `signflip` 的处理放在这里，不进求解器核心。
  - `krylov_arpack_adapter`（ADAPTER）：唯一允许持有 `ptr` 与 ARPACK 连续布局的地方。
- **应用流程**
  - `algorithm_sweep_root`（COMPOSITION_ROOT）：DMRG、TDVP、ED 流程；可同时 import PORT 与 ADAPTER，负责接线。
  - `operator_effective_adapter`（ADAPTER）：把环境与 MPO 的收缩包成 `krylov_operator_port` 的实现。
- **持久化（P_Persistence）**
  - `persistence_format_core`、`persistence_codec_adapter`：沿用魔数 555 与 556，格式不变。

## 四、Krylov 的 I/O 合规形态

- **输入**：`krylov_request_dto`（初值句柄、`KrylovConfigDto`）、`krylov_operator_port`、`krylov_vector_port`。
- **输出**：`krylov_result_dto`，包含本征值句柄、本征向量句柄、结构化的收敛记录。不再只靠 `verbose` 打印。
- **依赖**：求解器核心不 import `Tensor`、`UniTensor`、`LinOp`，也不依赖 `Network`。
- **算符**：`operator_effective_adapter` 实现请求与回应。Python 子类覆写 `matvec` 的用法，改由 Presentation 层经连接器注册。
- **原 `LinOp` 类**：不作为端口使用。它的 `matvec` 签名写死了 `Tensor` 与 `UniTensor`，违反 2.4。

## 五、与现有代码冲突的规则（需要处理）

- **1.5 命名**：文件名与导出标识符必须是三段式小写，正则为 `^[a-z0-9]+_[a-z0-9]+_[a-z0-9]+(\.[a-z0-9]+)?$`。现状：`src/linalg` 共 71 个文件，只有 2 个符合。`include/linalg.hpp` 中有 25 个大写开头的公开函数名。新代码一律按规则命名。
- **1.3 行数**：403 个实现文件中，有 26 个超过 800 行，包括 `UniTensor.hpp`（6339 行）。新文件必须控制在 800 行以内。超过的部分按 1.4 做拓扑断裂：枢纽文件只留声明与委派，子目录 `_topo_<name>/` 下的子契约标记为 `FRACTURE_VERIFY`。
- **1.1 字符**：`include/Gncon.hpp` 与 `src/linalg/Lanczos_Exp.cpp` 等 4 个文件含有非 ASCII 字符。新代码的注释与字符串只能是英文 ASCII。
- **1.2 自然语言**：核心逻辑里的错误信息属于自然语言字符串，应改为 `D_i18n` 的键，不能直接写在核心 AST 中。

## 六、只有人类能完成的事项

这些不是选项，而是规则规定只能由人类完成。agent 不能自行豁免（0.4）：

- **旧公开 API 的去向**：`Tensor`、`UniTensor`、`LinOp`、`Lanczos_Gnd` 等。如果不在授权范围内，它们会按 0.3 被 Annihilate。人类需要决定是否写入 `.prg` 作为兼容 ADAPTER，还是直接迁移。
- **Python 层的句柄化**：2.1 下 pybind 不能直接持有计算层的 `Tensor` 对象。Python 端的 `Tensor` 只能是持有句柄的壳，运算以 DTO 请求送入连接器。这一改动范围很大，需要人类在 `.prg` 中确认。

## 七、执行顺序

1. **Stage 1（DRAFT）**：agent 只草拟所有站点的 `.prg`、`.rg`、`.trg`，以及 P_SSOT 的 DTO。`.prg` 与 `.rg` 的草拟权限仅限提案。
2. **Stage 2（AUTHORIZED）**：人类签署。签署后契约只读，agent 不能修改。
3. 只有签署后才实作。每个站点单独实作，文件 ASCII 英文，三段式命名，不超过 800 行。
4. Checker 对每个站点做局部扫描，只检查该站点的入口与出口 DTO。
5. 候选代码通过静态检查后，才投射进 test lattice 执行。失败即终止，不在测试沙箱中循环修改（0.5）。

## 八、Todos

- 草拟五平面与各站点的 `.prg`（DRAFT）。
- 草拟 P_SSOT 的 DTO：`krylov_request_dto`、`krylov_result_dto`、`krylov_config_dto`、`placement_decision_dto`、`tensor_handle_dto`。
- 草拟 Krylov 的三个 PORT 与 `krylov_solver_core` 的 `.rg`。
- 等人类签署后，再实作第一个垂直切片：`krylov_solver_core` 加 `krylov_vector_port` 加 `krylov_tensor_adapter`，并以 P_Test 冻结行为。
