# Cytnx-Rgf 架構討論備份

日期：2026-12-04
狀態：討論中途停住。使用者發現 fork 用了公司帳號（`cloud-fst/Cytnx-Rgf`），要砍掉，改用個人帳號重開。這份檔在 repo 外面，不進那個 fork。

本地副本當時在：`/home/cloud/workspace/Cytnx-Rgf`
遠端當時是：`git@github.com:cloud-fst/Cytnx-Rgf.git`，分支 `master`
這份樹的內容是上游 Cytnx（Cytnx-dev/Cytnx）的快照，不是已經改過的重構。

同一份檔也複製到個人儲存：
`/home/cloud/.local/state/cursor/agent-stores/cursor_agent_stores/u344211497/files/cytnx-rgf-architecture-discussion-2026-12-04.md`

---

## 這次要做的事（尚未開始改碼）

使用者的前指導教授把 Cytnx 分享給他，希望一起合作。他要用領域驅動的方式做一次實驗性重構，並把這份樹留作 A/B 對照（A = 現況，B = 重構）。開始改之前，先把架構平面談清楚。

討論走到這裡就停了：上層領域問題已經對過，記憶體下面的執行工具、選擇、硬體調整也補上了，上游用 Claude / Codex 的現況也掃過。使用者正要講他自己的切法，然後發現帳號用錯，先備份。

沒有改過 `src/`、公開標頭、也沒有提交。

---

## 討論怎麼修正過

1. 第一版從檔案和 include 往上數（約 90 條交纏點、C1–C8）。使用者說這樣開不了討論。
2. 改成由上往下：每一層只回答「要解決什麼問題」和「被拆成哪些結構」。
3. 使用者指出第 5 層只寫了「一塊帶型別的記憶體」，執行工具、多套實作、硬體調整沒有進層級。已補成第 6、7、8 層。
4. 使用者判斷：以正規系統架構看，耦合太高，派 agent 實作一定會出大問題。並問是不是用 Claude 做的。掃描結論見文末。

---

## 最上層要解決的問題

一位做量子（或古典）多體的人，要把一個系統寫成張量網路，然後跑完演算法：精確對角化、iTEBD、DMRG、iDMRG。他腦子裡的東西是：

- 局域的物理物件：自旋、泡利矩陣、守恆量子數的升降算符、量子閘。
- 一張圖：每顆張量有若干條有名字、有方向的腿，同名的腿要縮掉。
- 把一顆張量切開（SVD、QR、本徵分解），並決定留下哪些奇異值。
- 一個大到不能存成矩陣的算符，只知道「怎麼作用在一個態上」，用它找最小本徵值。這就是 DMRG 的一步。
- 對稱性：腿上帶量子數，不允許的區塊根本不存在。費米子再加交換正負號。
- 同一套寫法，資料可以在 CPU 或 GPU；先用 Python 試，再原句搬到 C++。

庫的承諾是：這些句子不要由人自己管指標、裝置和結構性的零。庫沒有把 ED / DMRG 收成一個應用服務，那些演算法留在範例裡，人自己寫。

程式自己的介紹寫明函式庫是由下往上長的（先記憶體和陣列，再加物理工具，`docs/source/Intro.rst`）。人使用的順序相反。使用者指南把 UniTensor、分解、迭代求解放在前面，把 Tensor、Storage、Device 放在後面的「進階 / 後端」（`docs/source/Guide.rst`）。討論沿使用者的順序走。

```mermaid
flowchart TB
  job["要完成的工作：把多體系統寫成張量網路並跑完演算法"]
  diagram["1 圖：哪些腿要縮在一起"]
  uniten["2 有名字的張量：腿、方向、量子數、區塊"]
  cut["3 切開與找極端本徵值"]
  array["4 稠密陣列"]
  mem["5 記憶體：一塊帶型別的 buffer"]
  tools["6 執行工具：自寫核、BLAS、CUDA 庫，多套並存"]
  choose["7 選擇：編譯旗標與每個算子自己分支"]
  hw["8 硬體調整：執行緒、handle、搬運快取，沒有統一管理者"]
  lang["旁路 同一句話的兩種說法：C++ 與 Python"]
  job --> diagram
  job --> cut
  diagram --> uniten
  cut --> uniten
  cut --> array
  uniten --> array
  array --> mem
  mem --> tools
  tools --> choose
  choose --> hw
  lang -.-> diagram
  lang -.-> uniten
  lang -.-> array
```

第 5 層才是領域裡的「一塊記憶體」。它下面還有三件今天沒有被命名的事：用什麼工具去算、多套工具裡選哪一套、這台機器的執行緒和快取怎麼調。語言綁定是旁路，只翻譯上面的句子，不擁有自己的物理規則。

---

## 1. 圖：哪些腿要縮在一起

問題。張量網路演算法的每一步，幾乎都是「把若干顆張量乘起來，把共有的腿求和」。人要能描述連接關係、換一批數字重用同一張圖、自己指定收縮順序，或請庫找一個比較省的順序（`docs/source/guide/contraction.rst`）。

被拆成的結構。

- `Network`：一張具名的圖。腿用標籤稱呼，圖可以寫在檔案裡，算過的順序可以留著再用。底下是 `Network_base`，再分成 `RegularNetwork` 與 `FermionNetwork`。
- `Contract`：兩顆以上的張量，同名標籤就縮。多顆的時候，內部會臨時組一張 `Network` 再執行。
- `ncon`：腿用整數編號，不看標籤。給已經自己盯著指標順序的人。
- `Gncon`：與 `Network` 平行的第二套圖，自己有一棵收縮樹。
- 順序本身：`ContractionTree` 負責照順序執行，`SearchTree` 負責搜一個順序。GPU 上另有一條 cuTensorNet 工作階段，掛在 `Network` 物件裡。

邊界上的問題。領域裡這是一件事：描述一張圖並把它縮掉。程式裡有三套對外說法（`Network`、`Contract`、`ncon`），加上一套對內的複本（`Gncon`），費米子圖還是空的。要討論的是：這三套說法是同一件事的三種寫法，還是已經長成三個模型？順序搜尋是這張圖的一種能力，還是一個不該住在 `Network` 裡面的獨立服務？

## 2. 有名字的張量

問題。圖上的一顆張量不只是一堆數字。每條腿要有名字（label）、方向（bra/ket），才對得上要縮的那一條。若系統有對稱性，腿上還有量子數，不允許的電荷區塊不必存。費米子還要在搬腿的時候自動補上正負號。使用者指南把 `UniTensor` 定義成三部分：區塊（數字）、鍵（這條腿是什麼）、標籤（這條腿叫什麼）（`docs/source/guide/uniten.rst`）。沒有對稱性時，它就是一顆 `Tensor` 加上鍵和標籤。

被拆成的結構。

- 對外是一個 `UniTensor`。對內是 `UniTensor_base`（標籤、鍵、rowrank、是否 braket 形式），再依「數字怎麼擺」分成三個子類：`DenseUniTensor`（一個區塊）、`BlockUniTensor`（多個區塊加電荷對照）、`BlockFermionicUniTensor`（區塊再加號）。
- `Bond`：一條腿的維度、方向、簡併度、量子數。
- `Symmetry`：這條腿服從哪種守恆。已收成一個值，裡面是 U1、Zn、費米宇稱、費米子數四選一。
- 區塊的本體不是新的數字型別，就是下一層的 `Tensor`。

邊界上的問題。領域把「一顆張量」說成一個東西的三個部分，對稱性是腿的性質。程式把「數字是一塊還是很多塊」做成了型別階層，費米子又是第三種型別，而文件寫明費米這部分仍在發展中。要討論的是：型別應該跟著「腿上的對稱性」走，還是跟著「數字的存放方式」走？`Bond` 和 `Symmetry` 是 `UniTensor` 的一部分，還是一組可以單獨存在的腿的詞彙？

## 3. 切開，以及找極端本徵值

問題。演算法要做兩種和「縮圖」不同的事。第一，把一顆張量拆成幾顆再丟掉小的部分（SVD、QR、本徵分解，以及依奇異值截斷）。截斷是物理決定：留多少、每個電荷區段留多少。第二，算符大到不能存成矩陣，人只提供「作用在一個態上會得到什麼」（`LinOp`，對齊 SciPy 的 `LinearOperator`），用 Lanczos / Arnoldi 找極端本徵值。DMRG 的有效哈密頓量通常就是上一層的一張圖。

被拆成的結構。

- `linalg` 的自由函式：`Svd`、`Eigh`、`Qr`、各種 truncate。同一批名字同時接受 `Tensor` 和 `UniTensor`。
- `LinOp`：人覆寫 `matvec`。它可以預存一些 `Tensor` 塊，也可以什麼都不存、每次用一張圖去作用。
- `Lanczos`、`Arnoldi`：吃 `LinOp` 或直接吃張量。

邊界上的問題。「把一個矩陣分解」是稠密陣列的事。「依對稱性決定每個區段留幾個奇異值」是有名字的張量的事。現在兩件事都住在 `linalg`。要討論的是：`linalg` 應該只對稠密陣列說話，截斷政策回到 `UniTensor`；還是「切開一顆物理張量」本來就是一個獨立的領域動作，不該塞回上一層？

## 4. 稠密陣列

問題。一塊多維陣列：形狀、換軸、改形狀、逐元素算術、和 NumPy 互轉。裝置不該改變寫法。這一層是給「沒有對稱性、或已經從區塊裡取出一塊數字」的時候用的。使用者指南把它放在後端，因為寫張量網路的人平常不該住在這裡。

被拆成的結構。

- `Tensor`：人拿在手上的物件。本體是 `Tensor_impl`，管形狀、軸的對應（mapper）、是否連續，以及下一層的那塊記憶體。
- 算術和分解有兩套說法。`Tensor` 的方法（`Add`、`Svd`…）轉去呼叫 `linalg::` 的同名自由函式。
- `algo`：堆疊、切開、排序。和 `linalg` 並列，不在 `linalg` 裡面。

邊界上的問題。方法與自由函式是同一件事的兩種寫法。這一層往下該停的地方，是「對一塊記憶體做這個運算」。今天它直接看見第 6 層的某一套工具，也看見第 2 層的 `UniTensor`。

## 5. 記憶體

問題。配置、持有、共享一塊某種數值型別的 buffer，並能在 CPU 與 GPU 之間搬。拷貝預設共享同一塊記憶體。純量要知道自己是哪種數。這一層只回答「數字放在哪」，不回答「誰來算」。

被拆成的結構。

- `Storage` 是外殼。本體是 `Storage_base`，每種數值型別一個 `StorageImplementation<T>`。
- `Scalar`：一個帶型別的數。`Type`：dtype 與提升規則。`Device`：這塊 buffer 在哪一台裝置。

邊界上的問題。到這裡領域詞彙就結束了。配置、搬運、共享是這一層的工作。矩陣乘、轉置、分解不該是 `Storage` 的方法，它們是下一層工具的工作。今天公共標頭把 `lapack_wrapper` 和 `Tensor_impl` 跟 `Storage` 裝在一起，所以上面的人分不出「持有一塊記憶體」和「呼叫某一套 BLAS」。

## 6. 執行工具

問題。同一種運算（乘、分解、轉置、逐元素、收縮）要有一個實作者。實作者不是一個，而且是在編譯時選進去的，不是執行中再插上的。

被拆成的結構。多套，依編譯旗標疊加，不是執行期的外掛。

- 自寫的 CPU 核，永遠在：`src/backend/linalg_internal_cpu`、`utils_internal_cpu`、`algo_internal_cpu`、`random_internal_cpu`。逐元素、以及 BLAS 沒有的形狀，走這裡。
- CPU 的矩陣運算，二選一：`USE_MKL` 開著用 MKL，否則用 OpenBLAS 加 LAPACKE。入口是 `include/backend/lapack_wrapper.hpp`，裡面還有一批手寫的 Fortran `gemm_` / `axpy_` 宣告。
- CPU 轉置，可選：`USE_HPTT` 開著，浮點轉置交給 HPTT；關掉、或是整數張量，走庫自己的序列轉置。HPTT 還要再選指令集（ARM Neon、AVX、POWER AltiVec），並可選針對這台機器做 `-march=native`。GPU 轉置庫 CUTT 留在 CMake 裡，是註解掉的，沒有接上。
- GPU 核，只有 `USE_CUDA` 才編譯：與 CPU 成對的 `*_internal_gpu`。開了 CUDA 就帶 cuBLAS、cuSOLVER。
- GPU 上再疊兩套可選廠商庫。`USE_CUTENSOR`：轉置與 tensordot 改走 cuTENSOR。`USE_CUQUANTUM`：SVD、QR 改走 cuQuantum，整張圖的收縮還可以走 cuTensorNet。沒開這些旗標時，同一種運算仍走自寫核或 cuBLAS。
- 迭代求解另接 ARPACK（`include/backend/arpack_wrapper.hpp`），給 Lanczos / Arnoldi 用。

邊界上的問題。領域裡「做一次矩陣乘」是一句話。實作裡這句話至少有四個實作者：自寫核、MKL 或 OpenBLAS、cuBLAS、以及可選的 cuTENSOR / cuQuantum。它們沒有一個共同的介面型別，各自被呼叫端點名 include。要討論的是：上面只應該看見「做這個運算」，實作者的名字停在這一層。

## 7. 選擇

問題。多套工具同時存在時，要有一個地方決定這一呼叫用哪一套。這個地方今天不存在。

被拆成的結構。選擇散在兩個時間點，沒有一個物件代表它。

- 編譯期：`USE_MKL`、`USE_HPTT`、`USE_CUDA`、`USE_CUTENSOR`、`USE_CUQUANTUM` 決定哪些原始檔進函式庫。選過就不能在同一個行程裡換成另一套 BLAS。
- 執行期：約 54 個 `src/linalg` 檔案自己寫 `Device.cpu` 分支；dtype 用整數當索引，查 `lii` / `uii` 函數表；較新的算術改走 `std::visit`。三套選擇法並存，同一個 `Add` 裡可以同時看得到查表和拜訪。

邊界上的問題。選擇是一種政策。今天政策寫在每個算子裡，所以上一層無法只換選擇、不動運算本身。要討論的是：要不要有一個選擇層，對上只回答「這塊 buffer、這個裝置、這種運算，交給哪一個實作者」。

## 8. 硬體調整

問題。工具決定了之後，還要管這台機器怎麼跑：CPU 開幾條執行緒、GPU 之間能不能直接搬、昂貴的廠商 handle 要不要留著、重複的轉置要不要省掉。這也不是 `Storage` 的職責。

被拆成的結構。有調整，沒有管理者。

- CPU 執行緒不由庫擁有。`Device.Ncpus` 已經從 API 拿掉。轉置看 `OMP_NUM_THREADS` 和 `HPTT_NUM_THREADS`，BLAS 看 `MKL_NUM_THREADS` 或 `OPENBLAS_NUM_THREADS`，等待方式看 `OMP_WAIT_POLICY` 和 `OPENBLAS_THREAD_TIMEOUT`。文件要求使用的人自己設、自己量（`docs/source/Perf_tune.rst`、`docs/source/guide/Device.rst`）。
- GPU 只做盤點：`Device.Ngpus`、卡與卡之間的 peer access、`Print_Property`。沒有排程，也沒有「這一呼叫用哪張卡」以外的政策。裝置編號寫在每塊 `Storage` 上。
- 局部的效能記憶，散落在呼叫點。cuTENSOR 的 handle 建立大約要 3.4 毫秒，所以有人把它留著；`linalg::Tensordot` 有一個輸入快取，避免同一對張量每次都重新 permute 再做成連續。這些快取沒有一個共同的生命週期。

邊界上的問題。硬體調整今天是環境變數加幾處私有快取。上面的演算法無法詢問「現在執行緒怎麼配、這個 handle 還在不在」，也無法在測試裡把調整換成另一套政策。要討論的是：這一層該不該成為一個物件（這台機器的執行設定），讓第 6 層的工具向它要執行緒和 handle，而不是各自讀環境變數。

## 9. 同一句話的兩種說法

問題。不是一個新的物理問題。C++ 和 Python 要能寫同一句話，先用 Python 試，再幾乎原句搬到 C++。Intro 寫的是大約 95% 的 API 同形。

被拆成的結構。

- `pybind/` 把 C++ 型別綁出去，約七千行。`UniTensor` 與 `Tensor` 的綁定是大頭。
- `cytnx/` 的純 Python 只有約 670 行：`from_numpy`、把方法掛回類別、可選的網路圖。數值沒有在 Python 重寫一份。

邊界上的問題。翻譯層應不發明規則。今天它為了零拷貝會握住 `Storage` 的指標。要討論的是：零拷貝是第 5 層的一句話（「把這塊 buffer 借出去」），還是翻譯層繞過第 5 層，直接碰到第 6 層才看得懂的指標。

---

## 停在這裡的三個討論題

上面第 1 到第 4 層的問題先留著。補上的是第 5 層以下，先前被收成「一塊記憶體」的三件事：

1. 執行工具要不要收成一個介面，讓 MKL、OpenBLAS、自寫核、cuBLAS、cuTENSOR、cuQuantum 都只是這個介面的實作者？
2. 選擇要不要從每個算子裡抽出來，變成單獨的一層？編譯期選哪一套 BLAS，和執行期選 CPU 還是 GPU，是不是同一種政策？
3. 硬體調整要不要有一個擁有者？執行緒、廠商 handle、Tensordot 的搬運快取，今天沒有人統一負責。

這三題不改變第 1 到第 3 層的領域模型。它們決定稠密陣列往下看的時候，看見的是「一塊記憶體」，還是同時看見工具、選擇和機器設定。

使用者的切法還沒講。下一動是聽他的想法，不是開始改碼。

---

## 規模（掃描時的數量，給以後對照）

不含 `build/`：`include/` 約 2.0 萬行、`src/` 約 7.1 萬行、`pybind/` 約 7 千行、C++ 測試約 4.7 萬行。

最大的單檔：`include/UniTensor.hpp` 6339 行、`include/linalg.hpp` 3529 行、`src/BlockFermionicUniTensor.cpp` 2872 行、`pybind/unitensor_py.cpp` 2735 行、`include/Tensor.hpp` 1841 行。

依賴方向的抽樣：`src/backend` 有 14 個檔案 `#include "Tensor.hpp"`；`src/linalg` 有 33 個翻譯單元 `#include "UniTensor.hpp"`；約 54 個 `src/linalg/*.cpp` 自己寫 `Device.cpu` 分支。

物件模型：`Tensor`、`Storage`、`UniTensor`、`Bond`、`Network` 是值語意外殼加 `boost::intrusive_ptr` 本體。`Symmetry` 和 `Scalar` 已是 `std::variant`。這兩種模式並存，不是錯誤，是遷移停在半路。

---

## 上游怎麼用 agent（掃描結論）

耦合高到不適合讓 agent 直接改結構。上游自己也是這個判斷，而且已經用 Claude / Codex 在這棵樹上工作。

- 維護者高英哲在 2026-03-30 開了 issue #759（2026-07-09 關閉）：把 Claude Code 和 Codex 引進工作流。順序是先寫 `CLAUDE.md` / `AGENTS.md`，再讓 agent 做全庫架構審查，然後才動 GPU。Ian McCulloch 在同一串留言寫明：可以請 agent 做機械性的清理，以及把 issue #650 的函數表改成 `std::variant`；但不要讓它在這個規模的庫上自由發揮，否則會做出很奇怪的東西，物理仍要人審。
- 落地的是窄的修補，不是結構重切。`docs/dev/plans/` 的 phase 0（記憶體安全）、phase 1（pybind）、phase 2（API 語意）都寫著給 agent 執行，提交模板帶 `Co-Authored-By: Claude`。那些計畫裡的勾選框仍是空的，因為檔案被留成歷史紀錄；真正的裁決在 `docs/dev/api-decisions.md`，對應已合併的 #997、#998、#1000、#1001、#1005、#1010。計畫正文還寫著高英哲機器上的路徑（`/Users/yjkao/...`、`/private/tmp/claude-501/...`）。
- 結構性的工作停在半路。dtype 派發仍是函數表、`std::visit`、每個算子自己判斷裝置，三套並存。issue #1003 要求把 CUDA 逐元素收成一套有型別的核，後續 PR 有在做，這份樹裡還沒收乾淨。
- 核心物件維持者自己也看不下去。issue #1029（Ian McCulloch，2026-07-09 開，2026-11-29 仍在更新，指派給高英哲）標題是 UniTensor 無法理解：人和 AI 都看不懂，標籤、量子數、形狀、置換全是 `vector<整數>`，編譯器守不住邊界。他要的是輕量的不同型別，不是再讓 agent 在現有檔案裡修。

所以 agent 目前的狀態是：被授權做小、可測、人先裁決過的補丁，而且那些補丁已經進 master。沒有人用它把第 6 到第 8 層拆開。以現在的耦合，直接派 agent 做那件事，會同時碰到上帝檔、三套派發和費米符號，靜默改到數值。

---

## 重開時不要弄丟的約束

- A 側行為凍結：數值結果、dtype 提升、截斷、收縮順序的平手規則、GPU 原地乘除的既有限制、費米符號，都不在「把層切開」的時候順便改。
- dtype 枚舉是行為：索引越小精度越高（ComplexDouble=1 比 Double=3 小）。提升必須走 `Type.type_promote`，不能拿 enum 當寬度。
- 這份備份不在 git 裡。個人帳號的新 repo 建好之後，若要把平面放進 `docs/dev/`，是下一步，要使用者明確說了再做。
