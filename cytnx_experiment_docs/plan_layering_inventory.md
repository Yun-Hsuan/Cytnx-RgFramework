---
name: 分層實作框架
overview: 以 Plane、Site、Connector、DTO 重写 Cytnx 的分层，并对 repo 现有全部模块做逐项盘点，确认每项既有功能在新拓扑中都有落点与合法路径；无法直接覆盖的项目列为待决。
todos:
  - id: review-fractal-topology
    content: 检视两级拓扑（平面与一对一连接器、平面内 site 网络），确认另一个 AI 与 Checker 能无歧义判读
    status: pending
  - id: review-placement-and-families
    content: 检视新增的 P_Placement（宣告后先定配置策略再调用）与 P_Realization 按第三方库分族的结构
    status: pending
  - id: review-inventory-coverage
    content: 检视第四、五节的盘点与覆盖路径，确认没有遗漏的既有功能
    status: pending
  - id: decide-open-items
    content: 对第七节待决事项逐条裁决（公开 Storage、零拷贝、LinOp 回调、Gncon、共用工具等）
    status: pending
  - id: import-rules
    content: 按《规则原样汇入计划》复制 antitrash_spec/.cursor/rules 三份 .mdc
    status: pending
  - id: bootstrap-root-prg-and-ssot
    content: 草拟根 .prg（DRAFT）、P_SSOT DTO 与各平面 .rg，送人类签署
    status: pending
  - id: strangler-first-slice
    content: 以 Strangler 方式落地第一条垂直切片（P_Placement、P_Algebra、P_Realization 两个族、P_Memory 最小路径）
    status: pending
isProject: false
---

# Cytnx × rg-framework 两级拓扑与既有功能盘点

## 一、本版修订说明

- **用词**：全文只用 Plane（平面）、Site（平面内节点）、Connector（连接器）、DTO。跨平面只经 Connector；每个平面内部是一张 site 网络，site 之间的连线也是 DTO 契约，由该平面的 `.rg` 规定。实现层 AST 如何落实，由 agent 依 `.rg` 完成，本计划不描述。
- **上一版的 Tier 2 到 Tier 6 改为独立平面**：Network、Tensor、Algebra、Realization、Memory 各自成为平面，彼此只经一对一 Connector 相连。上一版的中央仲裁器取消，弹性改由 `Conn_Algebra_Realization` 依 capability DTO 完成。
- **补上内存与分散**：原 `Storage` 的职责（所有权、共享、搬运、多 GPU 放置）独立为 `P_Memory`；多 GPU 切分与集群通讯独立为 `P_Distribution`。
- **Checker 的范围是单一平面**：只检查该平面在各 Connector 登记的输入与输出 DTO，不往下游平面追查。各平面独立合规，DTO 契约把它们接起来。
- **新增第四至第七节**：repo 现有内容的逐项盘点、功能覆盖路径、耦合证据、无法直接覆盖的待决项。
- **新增 `P_Placement`（配置策略层）**：放在 Tensor 与 Algebra 之间。物理宣告（bonds、symmetry、dtype、device）完成后，区块数量、大小、dtype、device 都已确定（现有 `BlockUniTensor::Init` 在 `src/BlockUniTensor.cpp:184`、`208` 就是依 bond 简并度当场配置区块）。先由这一层定出配置决策，之后的调用链（Algebra、Realization）只依决策执行。`P_Memory` 退为执行配置的机制层，不再由 Realization 临时决定配置。
- **`P_Realization` 按第三方库分族**：以建置开关与库的生命周期为分类节点（原生 CPU、BLAS/LAPACK、HPTT、ARPACK、CUDA 原生、CUDA 数学库、cuTENSOR、cuQuantum），各族管理自己的开关、能力登记、handle 与错误翻译；`dispatch` 只面对族节点，不直接面对个别实现。

## 二、Level 1：平面与连接器

```mermaid
flowchart LR
  SSOT["P_SSOT: data-only DTO dictionary"]
  Pres["P_Presentation"]
  Net["P_Network"]
  Ten["P_Tensor"]
  Place["P_Placement: allocation strategy"]
  Alg["P_Algebra"]
  Real["P_Realization: library families"]
  Mem["P_Memory: allocation mechanism"]
  Dist["P_Distribution: reserved"]
  Pers["P_Persistence"]
  Test["P_Test: read-only"]

  Pres ---|"Conn_Presentation_Network"| Net
  Pres ---|"Conn_Presentation_Tensor"| Ten
  Pres ---|"Conn_Presentation_Placement"| Place
  Pres ---|"Conn_Presentation_Memory"| Mem
  Net ---|"Conn_Network_Tensor"| Ten
  Ten ---|"Conn_Tensor_Placement"| Place
  Place ---|"Conn_Placement_Algebra"| Alg
  Place ---|"Conn_Placement_Memory"| Mem
  Alg ---|"Conn_Algebra_Realization"| Real
  Real ---|"Conn_Realization_Memory"| Mem
  Mem ---|"Conn_Memory_Distribution"| Dist
  Net ---|"Conn_Network_Persistence"| Pers
  Ten ---|"Conn_Tensor_Persistence"| Pers
  Alg ---|"Conn_Algebra_Persistence"| Pers
  Mem ---|"Conn_Memory_Persistence"| Pers

  SSOT -.->|"schema read"| Pres
  SSOT -.->|"schema read"| Net
  SSOT -.->|"schema read"| Ten
  SSOT -.->|"schema read"| Place
  SSOT -.->|"schema read"| Alg
  SSOT -.->|"schema read"| Real
  SSOT -.->|"schema read"| Mem
  SSOT -.->|"schema read"| Pers
  Test -.->|"observe"| Pres
```

- 每条 Connector 只连一对平面，没有一对多。
- 主链是「宣告、定配置、调用、执行」：`Network - Tensor - Placement - Algebra - Realization`。每个运算请求都先经 `P_Placement` 附上配置决策 DTO，再往下送；Algebra 与 Realization 只读这份决策，不自行决定配置。
- 配置有两条执行路线：宣告时的配置由 `Conn_Placement_Memory` 直接执行；运算输出的缓冲区（例如截断后才知道大小的 SVD 结果）由 Realization 经 `Conn_Realization_Memory` 依同一份决策申请。大小可以在执行时才定，但放在哪里、用什么策略，在调用前已经定好。
- 无标签 `Tensor` 的公开 API 改由 `Conn_Presentation_Placement` 进入，所以无标签数组同样先定配置再调用；`Conn_Presentation_Memory` 只为现有公开 `Storage` 与 numpy 零拷贝保留，是否保留见第七节。
- 四条 Persistence 连接器分别承接网络文件、带标签张量元数据、无标签数组元数据、缓冲区位元组。

## 三、Level 2：各平面内的 site 网络

以下 site 名称都对应现有代码，第四节逐项列出来源。

- **P_SSOT**（只有数据）：`dtype_registry`、`placement_spec`（device id、memory domain、peer 拓扑快照、切分描述预留）、`layout_spec`（shape、mapper、invmapper、contiguous）、`bond_spec`、`symmetry_spec`、`tensor_meta`（labels、rowrank、is_diag、区块索引、费米标记）、`network_spec`（槽位、label 接线、order 字串、树）、`krylov_config`、`placement_decision`（device、memory domain、区块到 device 的对应、连续性、输出配置规则、切分预留）、`op_request`、`realization_capability`、`handle`（BufferHandle、ArrayHandle、TensorHandle，皆为不透明识别码）、`error_code`、`file_header`（魔数 555/556）。
- **P_Presentation**：各 pybind 子模组 site、`py_glue`、`numpy_exchange`、`diagram_render`、`cpp_public_facade`、`runtime_probe`。
- **P_Network**：`network_definition`、`network_slots`、`order_search`、`contraction_tree`、`network_launch`、`ncon_frontend`、`fermion_network`、`krylov`（Lanczos 系列、Arnoldi、LinOp）。
- **P_Tensor**：`tensor_identity`、`bond_rules`、`symmetry_rules`、`dense_form`、`block_form`、`fermionic_block_form`、`diagonal_form`、`shape_ops`、`coefficient_access`、`pairwise_contract`、`tensor_decomposition`、`tensor_elementwise`、`fermion_sign`、`physics_catalog`、`tensor_generators`。
- **P_Placement**（配置策略，只做决定、不做配置）：
  - `declaration_intake`：接收 Tensor 宣告（bond 简并度、symmetry 区块、dtype、device 要求），或无标签数组的 shape、dtype、device。
  - `block_layout_plan`：区块数量、各区块大小、对角形式只存对角、连续性。对应现有 `BlockUniTensor::Init` 的区块计算。
  - `device_policy`：使用者明确指定的 device 优先（保持现行行为）；运算元必须同 device 的规则（现有 `BlockUniTensor.cpp:1078` 不同 device 直接报错，行为不变）；运算输出跟随输入。
  - `topology_view`：从 `P_Memory.device_registry` 取得 `Ngpus`、`CanAccessPeer` 快照。
  - `transfer_policy`：`to`、`to_` 的搬移决定。
  - `network_memory_plan`（预留）：依 Network 的收缩树估计中间张量的配置与峰值内存。现有代码没有对应。
  - `partition_policy`（预留）：多 GPU 与集群切分。现有代码没有对应。
- **P_Algebra**：`array_view`、`elementwise`、`reduction`、`matrix_product`、`decomposition`、`truncation`、`type_promotion`、`array_generators`、`random`、`array_algo`、`stat`、`slicing`。
- **P_Realization**（两级：族节点管理成员 site）：
  - `dispatch`：取代现有 `*_ii` 函数表，只面对族节点。
  - `capability_registry`：汇总各族登记的能力 DTO。
  - `fam_native_cpu`（无第三方库，永远建置）：CPU 原生 kernel、`utils_internal_cpu` 中的运算、`algo_internal_cpu`、`random_internal_cpu`。
  - `fam_blas_lapack`（`USE_MKL` 选 MKL，否则 OpenBLAS）：`lapack_wrapper`、Gemm、Gesvd、Sdd、Eigh、Eig、QR、Det、InvM、Lstsq、Tridiag 等；`batch_gemm` 只在 MKL 下可用，能力 DTO 标明，其他情况退回 Matmul。BLAS 整数宽度（现 `Type.cpp`）与 Python 端 BLAS 执行期探测都归这一族回报。
  - `fam_hptt`（`USE_HPTT`）：`Movemem_cpu` 的转置加速、`HPTT_NUM_THREADS`。
  - `fam_arpack`（一律链接，无开关）：`arpack_wrapper`、`arpack_block_layout`。
  - `fam_cuda_native`（`USE_CUDA`）：`linalg_internal_gpu` 的 dispatch kernel、`utils_internal_gpu` 的 kernel（cuReduce、cuFill、cuSetElems 等）。
  - `fam_cuda_math`（`USE_CUDA`，cuBLAS、cuSOLVER、cuRAND、CUB）：cuGemm、cuMatmul、cuSvd、cuEigh、cuQr、cuDet、cuNormal、cuUniform、cuSort；handle 由 `cuLibraryHandle`、`cuScopedResource` 管理。
  - `fam_cutensor`（`USE_CUTENSOR`）：cuTensordot、cuTNPerm、cuMovemem 的 cuTENSOR 路径；handle 由 `cuTensorHandle` 管理。
  - `fam_cuquantum`（`USE_CUQUANTUM`）：cuQuantumGeSvd、cuQuantumQr、cutensornet 的整图收缩与最佳顺序。
  - 每个族节点负责：建置开关、能力登记、库 handle 与资源生命周期、库错误字串翻译成 `P_SSOT.error_code`。
- **P_Memory**（配置机制，只依决策执行）：`buffer_store`、`host_allocator`、`gpu_allocator`、`transfer`（主机与设备、GPU 之间 peer 复制）、`device_registry`、`aliasing`（共享引用、`same_data`）、`external_borrow`（numpy 零拷贝）、`element_io`、`cast`。
- **P_Distribution**（预留）：`process_group`、`partition`、`collective`。现有代码没有对应。
- **P_Persistence**：`array_codec`、`buffer_codec`、`tensor_codec`、`bond_symmetry_codec`、`network_file`、`format_version`。
- **P_Test**：gtest 与 pytest 晶格。

## 三之一、完整架构图（平面、site、连接器）

- 方框群组是平面，群组内的方框是 site，六角形是连接器。
- 平面内箭头表示 site 之间的 DTO 依赖，依现有代码画出（例如 `ncon` 内部建立 Network 再 `Launch`，`RegularNetwork` 先以 `SearchTree` 求顺序、再沿 `ContractionTree` 逐对 `Contract`）。
- 平面之间只经连接器；虚线表示读取 `P_SSOT` 的 schema。

```mermaid
flowchart TB
  subgraph pPres [P_Presentation]
    pyGlue["cytnx py glue: conti, utils, init"]
    pyBind["pybind modules: Storage, Tensor, UniTensor, Bond, Symmetry, Network, LinOp, linalg, algo, random, physics"]
    npEx["numpy_exchange: share_mem"]
    diagRender["diagram_render: Diagram, print_diagram, PrintNet"]
    cppFacade["cpp_public_facade: cytnx.hpp"]
    probe["runtime_probe: BLAS checks"]
    pyGlue --> pyBind
    pyGlue --> diagRender
    npEx --> pyBind
    probe --> pyBind
  end

  cPN{{"Conn_Presentation_Network"}}
  cPT{{"Conn_Presentation_Tensor"}}
  cPPl{{"Conn_Presentation_Placement"}}
  cPM{{"Conn_Presentation_Memory"}}

  subgraph pNet [P_Network]
    nconF["ncon_frontend"]
    netDef["network_definition: Fromfile, FromString"]
    netSlots["network_slots: PutUniTensor, RmUniTensor"]
    orderSearch["order_search: SearchTree, OptimalTreeSolver"]
    ctTree["contraction_tree"]
    netLaunch["network_launch: Launch"]
    fermNet["fermion_network: empty stub"]
    krylov["krylov: LinOp, Lanczos family, Arnoldi"]
    nconF --> netDef
    nconF --> netLaunch
    netDef --> netSlots
    netSlots --> orderSearch
    orderSearch --> ctTree
    ctTree --> netLaunch
  end

  cNT{{"Conn_Network_Tensor"}}

  subgraph pTen [P_Tensor]
    symRules["symmetry_rules: U1, Zn, FermionParity, FermionNumber"]
    bondRules["bond_rules: KET, BRA, qnums, combine"]
    tIdent["tensor_identity: labels, rowrank, name"]
    denseF["dense_form"]
    blockF["block_form"]
    fermF["fermionic_block_form"]
    diagF["diagonal_form: is_diag"]
    fSign["fermion_sign: twist, signflip"]
    shapeOps["shape_ops: permute, reshape, combineBond, to_dense"]
    coeff["coefficient_access: at, get_block, put_block"]
    pairC["pairwise_contract: cacheL, cacheR"]
    tDecomp["tensor_decomposition and truncation"]
    tElem["tensor_elementwise"]
    phys["physics_catalog: spin, pauli, qgates"]
    tGen["tensor_generators"]
    symRules --> bondRules
    bondRules --> tIdent
    tIdent --> denseF
    tIdent --> blockF
    tIdent --> fermF
    tIdent --> diagF
    fSign --> fermF
    shapeOps --> tIdent
    coeff --> tIdent
    pairC --> shapeOps
    tDecomp --> shapeOps
    tElem --> tIdent
    phys --> tGen
    tGen --> tIdent
  end

  cTPl{{"Conn_Tensor_Placement"}}

  subgraph pPlace [P_Placement: decide before invoke]
    declIntake["declaration_intake: bonds, symmetry, dtype, device"]
    blockPlan["block_layout_plan: block count, sizes, diag, contiguity"]
    devPolicy["device_policy: explicit device first, same-device rule, output follows input"]
    topoView["topology_view: Ngpus, CanAccessPeer snapshot"]
    xferPolicy["transfer_policy: to, to_"]
    netMemPlan["network_memory_plan: reserved"]
    partPolicy["partition_policy: reserved"]
    decision["placement_decision DTO"]
    declIntake --> blockPlan
    blockPlan --> devPolicy
    devPolicy --> topoView
    xferPolicy --> topoView
    partPolicy --> topoView
    netMemPlan --> devPolicy
    devPolicy --> decision
    xferPolicy --> decision
    partPolicy --> decision
  end

  cPlA{{"Conn_Placement_Algebra"}}
  cPlM{{"Conn_Placement_Memory"}}

  subgraph pAlg [P_Algebra]
    arrView["array_view: shape, mapper, contiguous"]
    typeProm["type_promotion"]
    elemw["elementwise"]
    reduc["reduction"]
    matProd["matrix_product: Matmul, Gemm, Gemm_Batch, Tensordot, Kron"]
    decomp["decomposition: Svd, Qr, Eigh, Eig, InvM, Lstsq, ExpM"]
    trunc["truncation"]
    arrGen["array_generators"]
    rnd["random"]
    arrAlgo["array_algo: Concatenate, split, stack, Sort"]
    stat["stat: Histogram"]
    slicing["slicing: Accessor"]
    elemw --> typeProm
    matProd --> typeProm
    elemw --> arrView
    reduc --> arrView
    matProd --> arrView
    decomp --> arrView
    trunc --> decomp
    slicing --> arrView
    arrAlgo --> arrView
  end

  cAR{{"Conn_Algebra_Realization: capability matching"}}

  subgraph pReal [P_Realization: grouped by library family]
    dispatch["dispatch: replaces ii tables"]
    capReg["capability_registry"]
    dispatch --> capReg

    subgraph famNativeCpu [fam_native_cpu: always built]
      ncKernels["native linalg kernels"]
      ncUtils["utils, algo, random cpu"]
    end
    subgraph famBlas [fam_blas_lapack: USE_MKL or OpenBLAS]
      blasWrap["lapack_wrapper: Gemm, Gesvd, Sdd, Eigh, QR, Det, InvM, Lstsq"]
      blasBatch["batch_gemm: MKL only"]
      blasProbe["blas_int_width and runtime probe"]
    end
    subgraph famHptt [fam_hptt: USE_HPTT]
      hpttPerm["Movemem permute, HPTT_NUM_THREADS"]
    end
    subgraph famArpack [fam_arpack: always linked]
      arpWrap["arpack_wrapper, arpack_block_layout"]
    end
    subgraph famCudaNative [fam_cuda_native: USE_CUDA]
      cnKernels["gpu dispatch kernels, cuReduce, cuFill, cuSetElems"]
    end
    subgraph famCudaMath [fam_cuda_math: USE_CUDA]
      cmBlas["cuBLAS and cuSOLVER: cuGemm, cuSvd, cuEigh, cuQr, cuDet"]
      cmRand["cuRAND: cuNormal, cuUniform"]
      cmSort["CUB: cuSort"]
      cmHandles["cuLibraryHandle, cuScopedResource"]
      cmBlas --> cmHandles
    end
    subgraph famCutensor [fam_cutensor: USE_CUTENSOR]
      ctContract["cuTensordot"]
      ctPerm["cuTNPerm, cuMovemem cuTENSOR path"]
      ctHandle["cuTensorHandle"]
      ctContract --> ctHandle
      ctPerm --> ctHandle
    end
    subgraph famCuquantum [fam_cuquantum: USE_CUQUANTUM]
      cqDecomp["cuQuantumGeSvd, cuQuantumQr"]
      cqNet["cutensornet: whole-network contraction and order"]
    end

    dispatch --> famNativeCpu
    dispatch --> famBlas
    dispatch --> famHptt
    dispatch --> famArpack
    dispatch --> famCudaNative
    dispatch --> famCudaMath
    dispatch --> famCutensor
    dispatch --> famCuquantum
  end

  cRM{{"Conn_Realization_Memory"}}

  subgraph pMem [P_Memory: execute allocation]
    bufStore["buffer_store: StorageImplementation"]
    hostAlloc["host_allocator"]
    gpuAlloc["gpu_allocator"]
    transfer["transfer: host-device, cudaMemcpyPeer"]
    devReg["device_registry: Ngpus, CanAccessPeer"]
    aliasing["aliasing: shared refs, same_data"]
    extBorrow["external_borrow: numpy buffers"]
    elemIo["element_io: get, set, fill, resize, append"]
    castS["cast: astype"]
    bufStore --> hostAlloc
    bufStore --> gpuAlloc
    transfer --> bufStore
    transfer --> devReg
    aliasing --> bufStore
    extBorrow --> bufStore
    elemIo --> bufStore
    castS --> bufStore
  end

  cMD{{"Conn_Memory_Distribution"}}

  subgraph pDist [P_Distribution reserved, no existing code]
    procGroup["process_group"]
    partition["partition"]
    collective["collective"]
    partition --> procGroup
    collective --> procGroup
  end

  cNP{{"Conn_Network_Persistence"}}
  cTP{{"Conn_Tensor_Persistence"}}
  cAP{{"Conn_Algebra_Persistence"}}
  cMP{{"Conn_Memory_Persistence"}}

  subgraph pPers [P_Persistence]
    netFile["network_file: .net"]
    tensorCodec["tensor_codec"]
    bondSymCodec["bond_symmetry_codec"]
    arrayCodec["array_codec: Tofile, Fromfile"]
    bufferCodec["buffer_codec"]
    formatVer["format_version: magic 555, 556"]
    tensorCodec --> bondSymCodec
    tensorCodec --> formatVer
    arrayCodec --> formatVer
    bufferCodec --> formatVer
  end

  subgraph pSSOT [P_SSOT data-only]
    ssDtype["dtype_registry"]
    ssPlace["placement_spec"]
    ssLayout["layout_spec"]
    ssBond["bond_spec, symmetry_spec"]
    ssMeta["tensor_meta"]
    ssNet["network_spec, krylov_config"]
    ssOp["op_request, realization_capability"]
    ssHandle["handles: Buffer, Array, Tensor"]
    ssErr["error_code, file_header"]
  end

  subgraph pTest [P_Test read-only]
    gtest["tests gtest and gpu"]
    pytest["pytests"]
    examples["example: DMRG, ED, TDVP, iTEBD"]
  end

  pPres --- cPN --- pNet
  pPres --- cPT --- pTen
  pPres --- cPPl --- pPlace
  pPres --- cPM --- pMem
  pNet --- cNT --- pTen
  pTen --- cTPl --- pPlace
  pPlace --- cPlA --- pAlg
  pPlace --- cPlM --- pMem
  pAlg --- cAR --- pReal
  pReal --- cRM --- pMem
  pMem --- cMD --- pDist
  pNet --- cNP --- pPers
  pTen --- cTP --- pPers
  pAlg --- cAP --- pPers
  pMem --- cMP --- pPers

  pSSOT -.-> pPres
  pSSOT -.-> pNet
  pSSOT -.-> pTen
  pSSOT -.-> pPlace
  pSSOT -.-> pAlg
  pSSOT -.-> pReal
  pSSOT -.-> pMem
  pSSOT -.-> pPers
  pTest -.->|"observe"| pPres
```

## 四、repo 盘点与落点（基准 commit `e28145ac`）

### 4.1 `include/` 与 `src/` 核心

- `Type.hpp`（561 行）、`Type.cpp`：dtype 枚举进 `P_SSOT.dtype_registry`；`type_promote` 规则进 `P_Algebra.type_promotion`；`Type.cpp` 引入 `mkl.h` 求 BLAS 整数宽度，移入 `P_Realization.fam_blas_lapack`。
- `backend/Scalar.hpp`（759 行）、`Scalar.cpp`：值部分进 `P_SSOT`；Scalar 带算术行为，算术进 `P_Algebra.elementwise`。
- `Device.hpp`、`Device.cpp`、`Device_gpu.cu`：`Ngpus`、`CanAccessPeer`、`getname`、`Print_Property` 进 `P_Memory.device_registry`，并以快照提供给 `P_Placement.topology_view`；`cpu=-1`、`cuda=0` 标识进 `P_SSOT.placement_spec`。
- `cytnx_error.hpp`（574 行）：错误码进 `P_SSOT.error_code`；其中 `cudaGetErrorString`、`cutensorGetErrorString` 移入对应族节点（`fam_cuda_math`、`fam_cutensor`、`fam_cuquantum`）翻译为错误码。
- `intrusive_ptr_base.hpp`：各平面内部的所有权实现，不跨平面。
- `Accessor.hpp`、`Accessor.cpp`：`P_SSOT` 的切片描述加 `P_Algebra.slicing`。
- `Tensor.hpp`（1841 行）、`Tensor.cpp`（993 行）、`backend/Tensor_impl.*`：无标签数组。数学操作进 `P_Algebra`；`_shape`、`_mapper`、`_invmapper`、`_contiguous` 进 `P_SSOT.layout_spec`；`ptr`、`gpu_ptr`、`storage`、`from_storage` 见第七节；`Save`、`Load`、`Tofile`、`Fromfile` 进 `P_Persistence.array_codec`。
- `backend/Storage.hpp`（1025 行）、`Storage.cpp`、`Storage_base.cpp`（685 行）、`StorageImplementation.cpp`（909 行）：进 `P_Memory`（`buffer_store`、`host_allocator`、`gpu_allocator`、`transfer`、`element_io`、`cast`）；`Save`、`Load` 进 `P_Persistence.buffer_codec`。
- `UniTensor.hpp`（6339 行）、`UniTensor.cpp`、`UniTensor_base.cpp`（831 行）、`DenseUniTensor.cpp`（1728 行）、`BlockUniTensor.cpp`（2127 行）、`BlockFermionicUniTensor.cpp`（2872 行）：进 `P_Tensor`，四个类分别对应 `dense_form`、`block_form`、`fermionic_block_form`，`is_diag` 对应 `diagonal_form`；`print_diagram`、`print_block` 进 `P_Presentation.diagram_render`；`_Save`、`_Load` 进 `P_Persistence.tensor_codec`。
- `Bond.hpp`、`Bond.cpp`：`P_SSOT.bond_spec` 加 `P_Tensor.bond_rules`。
- `Symmetry.hpp`、`Symmetry.cpp`（U1、Zn、FermionParity、FermionNumber、Qs）：`P_SSOT.symmetry_spec` 加 `P_Tensor.symmetry_rules`。
- `Network.hpp`、`Network.cpp`、`Network_base.cpp`、`RegularNetwork.cpp`（1132 行）、`FermionNetwork.cpp`（空壳，只有注解 "Fermion Network is developing!"）：进 `P_Network`；`Savefile`、`Fromfile` 进 `P_Persistence.network_file`；`RegularNetwork.cpp` 直接使用 cutensornet，移入 `P_Realization.fam_cuquantum`。
- `contraction_tree.*`、`search_tree.*`：`P_Network.contraction_tree`、`order_search`。`PseudoUniTensor` 已是只含元数据的结构，可直接成为 `P_SSOT.tensor_meta` 的雏形。
- `ncon.hpp`、`ncon.cpp`：`P_Network.ncon_frontend`。
- `Gncon.hpp`（363 行）、`Gncon.cpp`、`Gncon_base.cpp`、`RegularGncon.cpp`（720 行）：与 Network 重复；有 C++ 公开标头，没有 Python 绑定。见第七节。
- `LinOp.hpp`、`LinOp.cpp`：`P_Network.krylov`。
- `Physics.hpp`、`Physics.cpp`：`P_Tensor.physics_catalog`（spin、pauli、qgates）。
- `Generator.hpp`、`Generator.cpp`（zeros、ones、arange、linspace、eye、identity）：`P_Algebra.array_generators`；UniTensor 版本进 `P_Tensor.tensor_generators`。
- `random.hpp`、`src/random/*`（normal、uniform、random_tensor）：`P_Algebra.random`。
- `algo.hpp`、`src/algo/*`（Concatenate、Hsplit、Vsplit、Hstack、Vstack、Sort）：`P_Algebra.array_algo`。
- `stat.hpp`、`src/stat/histogram.cpp`：`P_Algebra.stat`。
- `include/utils/*`（23 个标头）、`src/utils/*`（vec_*、str_utils、cartesian、dynamic_arg_resolver）：通用工具，跨平面共用。见第七节。
- `src/utils/cutensornet.{hpp,cu}`：`P_Realization.fam_cuquantum`。

### 4.2 `linalg`

- `include/linalg.hpp`（3529 行），`src/linalg/` 65 个 `.cpp`，约 60 个函数族：
  - 逐元素：Abs、Add、Sub、Mul、Div、Mod、Pow、Cpr、Conj、Exp、Expf、Inv、iAdd、iSub、iMul、iDiv。
  - 约化：Sum、Max、Min、Norm、Trace、Det。
  - 乘积：Matmul、Matmul_dg、Gemm、Gemm_Batch、Ger、Dot、Vectordot、Outer、Kron、Tensordot、Tensordot_dg、Directsum。
  - 分解：Svd、Gesvd、Rsvd、Hosvd、Qr、Qdr、Eig、Eigh、InvM、Lstsq、ExpH、ExpM、Tridiag、Diag、Rand_isometry。
  - 截断：Svd_truncate、Gesvd_truncate、Eigh_truncate。
  - Krylov：Lanczos、Lanczos_ER、Lanczos_Exp、Lanczos_Gnd、Lanczos_Gnd_Ut、Arnoldi。
- 落点：无标签版本进 `P_Algebra` 对应 site；65 个文件中 35 个含 UniTensor 多载，这部分进 `P_Tensor.tensor_decomposition`、`tensor_elementwise`；截断辅助 `block_truncation_helpers.hpp` 进 `P_Tensor`；Krylov 进 `P_Network.krylov`；`arpack_block_layout.hpp` 进 `P_Realization.fam_arpack`。

### 4.3 `src/backend/` 实现层

- `linalg_internal_interface.*`：以 `std::vector<...> *_ii` 函数表按 dtype 派发，CPU、cu、cuQuantum 各一组。改为 `P_Realization.dispatch`，并依 AGENTS.md 改用 `std::variant` 派发。
- 建置开关（`CMakeLists.txt:172-191`）：`USE_MKL`（否则 OpenBLAS）、`USE_HPTT`、`USE_CUDA`、`USE_CUTENSOR`、`USE_CUQUANTUM`；ARPACK 无开关，一律链接（`CMakeLists.txt:435`）。族节点即依此划分。
- `linalg_internal_cpu/`（65 个文件）：LAPACK 相关进 `fam_blas_lapack`；`Gemm_Batch_internal.hpp` 进 `fam_blas_lapack` 的 MKL 专属能力；其余进 `fam_native_cpu`。
- `linalg_internal_gpu/`（78 个文件）：cuBLAS、cuSOLVER 相关进 `fam_cuda_math`；`cuTensordot_internal` 进 `fam_cutensor`；`cuQuantumGeSvd`、`cuQuantumQr`（内部也使用 cutensornet）进 `fam_cuquantum`；其余 dispatch kernel 进 `fam_cuda_native`。
- `utils_internal_cpu/`（26 个文件）：`Alloc_cpu` 进 `P_Memory.host_allocator`；`Cast`、`GetElems`、`SetElems`、`SetZeros`、`SetArange`、`Complexmem` 进 `P_Memory.element_io` 与 `cast`；`Movemem_cpu`（含 HPTT）进 `fam_hptt`，无 HPTT 时的路径进 `fam_native_cpu`；`blocks_mvelems` 进 `fam_native_cpu`。
- `utils_internal_gpu/`（33 个文件）：`cuAlloc` 进 `P_Memory.gpu_allocator`；`cuMovemem`、`cuTNPerm` 的 cuTENSOR 路径与 `cuTensorHandle` 进 `fam_cutensor`；`cuLibraryHandle`、`cuScopedResource` 进 `fam_cuda_math`；`cuReduce`、`cuFill` 等进 `fam_cuda_native`。
- `random_internal_*`：`fam_native_cpu` 与 `fam_cuda_math`（cuRAND）。
- `algo_internal_*`：`fam_native_cpu` 与 `fam_cuda_math`（CUB 排序）。
- `lapack_wrapper.hpp`（810 行）、`arpack_wrapper.hpp`：`fam_blas_lapack`、`fam_arpack`。
- `boostraps/`：建置期程式码产生器（Kron、Outer kernel），不属于执行期平面，列入建置工具。

### 4.4 Python

- `pybind/`：`cytnx.cpp`、`storage_py.cpp`（603 行）、`tensor_py.cpp`（1566 行）、`unitensor_py.cpp`（2735 行）、`bond_py`、`symmetry_py`、`network_py`、`linop_py`（含 `PyLinOp` 让 Python 覆写 matvec）、`linalg_py`（814 行）、`algo_py`、`random_py`、`generator_py`、`ncon_py`、`physics_related_py`（physics、qgates 子模组）、`pyint_dispatch.hpp`、`complex_arg.hpp`。全部进 `P_Presentation`。
- `cytnx/*.py`：`*_conti.py` 以 `add_method` 补 `astype`、`to`、`contiguous`、`at`、迭代器；`Network_conti.py` 的 graphviz `Diagram`；`linalg_conti.py` 的 Lanczos 包装；`__init__.py` 的 `from_numpy`、BLAS 执行期探测（sdot、zgemm、zheevd、dgesdd）、编译旗标查询、`torch` 死分支。全部进 `P_Presentation`；BLAS 探测见第七节。
- numpy 零拷贝：`tensor_py.cpp:109` 与 `storage_py.cpp:26` 的 `share_mem` 路径，进 `P_Presentation.numpy_exchange` 与 `P_Memory.external_borrow`。

### 4.5 测试、范例、建置

- `tests/`（gtest，含 `tests/gpu/`、`linalg_test/`、`algo_test/`、`random_test/`、`utils_test/`、`downstream_find_package/`、`testNet.net`）与 `pytests/`（约 37 个）：进 `P_Test`，作为行为冻结基准。
- `example/`（DMRG、ED、TDVP、iTEBD 等）：端到端验收案例，不移动。
- 建置旗标出现次数：`UNI_GPU` 313、`UNI_CUQUANTUM` 28、`UNI_DEBUG` 26、`UNI_CUTENSOR` 24、`UNI_MKL` 13、`UNI_HPTT` 5。目标是这些旗标只出现在 `P_Realization`、`P_Memory` 与建置设定。

## 五、既有功能覆盖路径

每条路径只经过相邻平面，Checker 在每个平面只验证该平面的入口与出口 DTO。

- **UniTensor 建构（Init、zeros、ones、normal 等）**：Presentation 到 Tensor，Tensor 依 bonds 与 symmetry 产出宣告 DTO，经 `Conn_Tensor_Placement` 交给 `P_Placement`；`block_layout_plan` 与 `device_policy` 定出配置决策，经 `Conn_Placement_Memory` 由 Memory 配置；需要填值（normal、uniform、arange）时，再带着决策经 Algebra 到 Realization。
- **labels、rowrank、bonds、permute、reshape、combineBond、group_basis、to_dense、convert_from**：元数据操作在 `P_Tensor` 内完成；需要搬动数据时，先经 Placement 定输出配置，再经 Algebra、Realization 执行。
- **UniTensor 系数存取（at、get_block、put_block）**：Presentation 到 Tensor 到 Placement 解析区块到缓冲区的对应，再到 Memory 的 `element_io`。逐元素存取的性能风险见第七节。
- **二元 Contract（含 cacheL、cacheR）**：Presentation 或 Network 到 Tensor（`pairwise_contract`）；Tensor 把区块对列成矩阵乘积请求，经 Placement 检查同 device 规则并附上输出配置决策，交给 Algebra；Algebra 经 `Conn_Algebra_Realization` 依决策中的 memory domain 只在合格的族中选择（CPU 资料选 `fam_blas_lapack` 的 batch_gemm 或 Gemm，GPU 资料选 `fam_cuda_math` 或 `fam_cutensor`）。现有 `BlockUniTensor.cpp:1083` 与 `BlockFermionicUniTensor.cpp:1652` 中的 `#ifdef UNI_MKL` 选择，改由 `fam_blas_lapack` 的能力 DTO 决定。
- **Network（Fromfile、PutUniTensor、setOrder、getOptimalOrder、Launch）**：文件经 `Conn_Network_Persistence`；order 搜寻在 `P_Network.order_search`；Launch 依树逐对调用 `Conn_Network_Tensor`。
- **整图收缩与 cuTensorNet 最佳顺序**：Network 把 `network_spec` 交给 Tensor；Tensor 检查方向、对称性、费米符号后，产生无标签多数组收缩请求；Placement 附上配置决策（全部在同一张 GPU 才合格）；Algebra 经连接器选到 `fam_cuquantum`，没有可用实现时退回逐对收缩。最佳顺序请求走同一条链。
- **ncon**：Presentation 到 Network 的 `ncon_frontend`，之后同 Network。
- **Krylov（Lanczos 系列、Arnoldi、LinOp）**：Presentation 到 Network 的 `krylov`；向量运算经 Network、Tensor、Placement 到 Algebra；ARPACK 由 Algebra 经连接器选 `fam_arpack`。Python 覆写 matvec 是反向回调，见第七节。
- **UniTensor 分解与截断（Svd、Qr、Eigh、Svd_truncate 等 35 个多载）**：Tensor 依区块拆成矩阵请求，经 Placement 附上输出配置规则（截断后的大小在执行时才知道，但配置位置已定），交给 Algebra；截断规则留在 `P_Tensor.tensor_decomposition`。
- **无标签 Tensor 全部操作、linalg、algo、random、stat、Generator**：Presentation 经 `Conn_Presentation_Placement` 到 Placement 定配置，再经 Algebra、Realization 执行，Memory 依决策配置。
- **Storage 公开 API（Init、at、resize、append、astype、to、from_vector、fill）**：Presentation 经 `Conn_Presentation_Memory` 到 Memory。
- **device 搬移（to、to_）与多 GPU 放置**：现有能力是单一张量放在某一张 GPU（device id），以及 GPU 之间 `cudaMemcpyPeer` 复制（`StorageImplementation.cpp:243`、`301`、`589`）。搬移决定由 `P_Placement.transfer_policy` 做出，执行由 `P_Memory.transfer` 完成。现有代码没有跨 GPU 切分，也没有集群；切分决定预留在 `P_Placement.partition_policy`，执行预留在 `P_Distribution`。
- **Save、Load、Tofile、Fromfile**：分别经四条 Persistence 连接器，格式与魔数不变。
- **Physics、qgates**：Presentation 到 Tensor 的 `physics_catalog`。
- **print_diagram、PrintNet、Network.Diagram**：Tensor 或 Network 提供元数据 DTO，渲染在 `P_Presentation.diagram_render`。
- **执行绪设定**：现有代码只有 HPTT 读取 `HPTT_NUM_THREADS`，没有 OpenMP pragma。由 `P_Realization.fam_hptt` 承接。

## 六、盘点得到的耦合证据

- 张量层直接选厂商库：`BlockUniTensor.cpp:1083`、`BlockFermionicUniTensor.cpp:1652`（`#ifdef UNI_MKL`）。
- dtype 层引入厂商标头：`Type.cpp:5`（`mkl.h`）。
- 错误层带厂商错误字串：`cytnx_error.hpp`（cuda、cutensor）。
- 网络层直接调用 cutensornet：`RegularNetwork.cpp`、`Network.hpp`。
- 公开 linalg 层带设备分支：`src/linalg` 中 `Device.cpu` 出现 205 次。
- 公开 linalg 层与 UniTensor 绑定：65 个文件中 35 个。
- 对角形式散落：`is_diag` 在 `src` 出现 232 次。
- 函数表派发：`linalg_internal_interface.hpp` 约 45 张 `*_ii` 表。
- 保存逻辑散落 14 个文件。

## 七、无法直接覆盖或需要裁决的项目

- **裸指针与零拷贝**：`Tensor::ptr`、`gpu_ptr`、`Storage::data()`、numpy `share_mem` 让使用者直接持有缓冲区。新拓扑只能以不透明 `BufferHandle` 加 `Conn_Presentation_Memory` 覆盖。是否保留裸指针公开 API，需要裁决。
- **公开 Storage**：文件说一般使用者不直接用 Storage，但 Python 有 603 行绑定。保留则需要 `Conn_Presentation_Memory`；不保留则是 API 破坏。
- **LinOp 反向回调**：Lanczos 在 C++ 内回呼 Python 的 matvec。`Conn_Presentation_Network` 必须支援回调登记 DTO，方向与其他连接器相反。
- **共享别名与原地操作**：`same_data`、permute 视图共享缓冲区、`*_` 原地方法、`Contract` 的 cacheL、cacheR 会改变输入的内存排列。DTO 必须用 handle 加 layout 描述表达别名，否则会改变现有语义。
- **逐元素存取性能**：`at`、`item`、`Accessor` 切片要经多个连接器。必须用 `cross-revision-benchmark` 实测，不能凭推论。
- **共用工具**：`include/utils` 与 `src/utils` 的 vec_* 被所有平面使用。平面间禁止 import，需要裁决是在 `.rg` 白名单中列为语言层工具，还是各平面各自持有。
- **有行为的值型别**：`Scalar` 带算术，`Type` 带 `type_promote`。`P_SSOT` 只能放数据，行为要搬到 `P_Algebra`。
- **Gncon**：与 Network 重复，C++ 公开、Python 未绑定。退役会影响 C++ 下游，需要裁决。
- **FermionNetwork**：`FermionNetwork.cpp` 是空壳，只有注解 "Fermion Network is developing!"。图中保留 site 位置，是否在这次重构中实作需要裁决。
- **Krylov 位置**：放 `P_Network` 或独立平面。
- **Python BLAS 执行期探测**：`__init__.py` 直接探测 BLAS，须改为由 `fam_blas_lapack` 回报能力 DTO。
- **配置决策的自动化程度**：现行行为是使用者明确指定 device，运算元不同 device 直接报错。`P_Placement` 第一阶段只把这套规则搬进来、行为不变；自动挑 device、自动搬移、Network 峰值内存规划都是新能力，需另行裁决。
- **每个运算都经过 Placement 的开销**：小运算（例如 Lanczos 内的向量更新）也要多经一层。必须用 `cross-revision-benchmark` 实测。
- **分散式**：多 GPU 切分与集群没有现有代码，`P_Distribution` 只预留 DTO 位置，不改行为。分散式算法是否需要 Realization 直接知道切分，需要裁决。
- **数值红线**：收缩平手规则、dtype 提升、费米符号、GPU 非连续原地乘除限制（#988）、禁止 device 端 kernel 启动，皆属人类审核项。

## 八、规则与执行顺序

- 先按《规则原样汇入计划》复制 `antitrash_spec/.cursor/rules` 三份 `.mdc`。规则原文（`aise-00` 第 18 行、`aise-02` §2.3、`.prg` 角色枚举）仍使用上一版的角色词，是否改写需要裁决。
- 再草拟根 `.prg`（DRAFT）、`P_SSOT` DTO 与各平面 `.rg`，交人类签署。
- 第一条垂直切片：一个无标签矩阵运算，从 `P_Placement` 定配置开始，经 `P_Algebra`、`Conn_Algebra_Realization` 接 `fam_native_cpu` 与 `fam_blas_lapack` 两个族，缓冲区由 `P_Memory` 依决策配置，以 `P_Test` 冻结行为。
