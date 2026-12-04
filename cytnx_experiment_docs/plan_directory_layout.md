---
name: 实验目录整理计划
overview: 项目根目录就是现有的 /home/cloud/workspace/Cytnx-RgFramework，不新建外层容器。把现有 Cytnx 全部收进 cytnx_baseline_snapshot，复制出 control 与 treatment 两组，并把散落在仓库外的计划与笔记整理进 cytnx_experiment_docs。
todos:
  - id: branch-and-tag
    content: 新建分支 experiment/layout 并打 experiment-baseline 标记
    status: pending
  - id: move-baseline
    content: 把现有受控条目 git mv 进 cytnx_baseline_snapshot
    status: pending
  - id: copy-groups
    content: 复制出 cytnx_control_plain 与 cytnx_treatment_rg
    status: pending
  - id: register-submodules
    content: 为三组各登记三个子模块，共九条 gitlink，并重写根 .gitmodules
    status: pending
  - id: place-rules
    content: 把三份 aise 规则移入 treatment，并调整 treatment 的 .gitignore
    status: pending
  - id: organize-docs
    content: 整理 cytnx_experiment_docs，并新建根 README、AGENTS.md、.gitignore
    status: pending
  - id: verify-layout
    content: 按第六节逐项验证后提交，不 push
    status: pending
isProject: false
---

# 实验目录整理计划

## 一、前提（更正上一版）

- **项目根目录就是 `/home/cloud/workspace/Cytnx-RgFramework`**，同时是 git 仓库根。上一版写的 `cytnx_rg_experiment/` 是我的错，不存在这个外层目录，实作 agent 不得创建。
- 现状（已核对）：分支 `master`，HEAD `e28145ac`，3908 个 commit，1919 个受控文件，工作区干净。唯一未受控的是 `.cursor/`，它被 `.gitignore` 忽略，里面是你复制进来的三份 aise 规则。
- 三个子模块（`thirdparty/hptt`、`thirdparty/doxygen-awesome-css`、`cmake_modules/morse_cmake`）都没有初始化。
- `.git/hooks` 没有安装 pre-commit。

## 二、目标布局

```
/home/cloud/workspace/Cytnx-RgFramework/        项目根目录，git 仓库根
  .git/
  .gitmodules                  留在根目录，重写路径（见第四节）
  .gitignore                   新建，只写 build/
  AGENTS.md                    新建，只写目录护栏，不含 rg 规则
  README.md                    新建，说明三组实验的关系
  cytnx_experiment_docs/       计划、笔记、实验协议；不属于任何一组
  cytnx_baseline_snapshot/     现有全部内容，冻结
  cytnx_control_plain/         baseline 的复制，不用 rg-framework
  cytnx_treatment_rg/          baseline 的复制，加 .cursor/rules 三份规则
```

- 三个组目录名都是三段式小写 ASCII。以后要加实验组，并排新增，例如 `cytnx_control_plain_2`，不改动已有目录。
- 每个组目录是一个独立的 workspace：构建在组内 `build/<preset>/`（`CMakePresets.json` 的 `binaryDir` 是 `${sourceDir}/build/${presetName}`），不会互相污染。

## 三、现有资料的去向

- **移动（保留 git 历史）**：根目录下全部受控条目，除 `.gitmodules` 外，用 `git mv` 进入 `cytnx_baseline_snapshot/`。包括 `.agents`、`.claude`（内含相对符号链接 `skills -> ../.agents/skills`，一起移动不会断）、`.github`、`.gitignore`、`.idea`、`.pre-commit-config.yaml`、`AGENTS.md`、`CLAUDE.md`、`GEMINI.md`、`CMakeLists.txt`、`CMakePresets.json`、`include`、`src`、`pybind`、`cytnx`、`tests`、`pytests`、`example`、`docs`、`thirdparty`、`cmake_modules` 等。
- **复制**：baseline 复制成 control 与 treatment，用 `cp -a`（保留符号链接与空的子模块目录）。
- **移动（未受控）**：根目录 `.cursor/rules/` 三份规则移到 `cytnx_treatment_rg/.cursor/rules/`。根目录不再留任何 aise 规则。
- **复制到文档目录**（原件不动，因为 `~/.cursor/plans` 之外的 workspace 看不到）：
  - `分層實作框架_309edc6d.plan.md` 复制为 `plan_layering_inventory.md`：十平面拓扑加完整盘点。盘点是数据来源；平面数量以 v3 为准。
  - `平面连接器拓扑_v2_c9c06d06.plan.md` 复制为 `plan_planes_connectors_v2.md`
  - `rg合规拓扑v3_f253e5f3.plan.md` 复制为 `plan_rg_topology_v3.md`
  - `规则原样汇入计划_b556539b.plan.md` 复制为 `plan_rules_import.md`
  - `/home/cloud/notes/cytnx-rgf-architecture-discussion-2026-12-04.md` 复制为 `notes_architecture_discussion.md`
- **不动**：`/home/cloud/workspace/antitrash_spec/`（规则的原始来源）、`~/.cursor/plans/` 里其他无关计划。

## 四、执行步骤（按顺序，在新分支上做）

1. `git switch -c experiment/layout master`。不得直接在 `master` 上操作，也不得 push。
2. 打标记保存起点：`git tag experiment-baseline e28145ac`。
3. `mkdir cytnx_baseline_snapshot`，然后把 `git ls-tree --name-only HEAD` 列出的条目（排除 `.gitmodules`）逐个 `git mv` 进去。
4. `cp -a cytnx_baseline_snapshot cytnx_control_plain`，`cp -a cytnx_baseline_snapshot cytnx_treatment_rg`。
5. **子模块路径**：git 只读根目录的 `.gitmodules`，所以三个子模块要为三个组各登记一份，共九条，路径带组目录前缀，url 与原来相同。baseline 的 gitlink 已随 `git mv` 移动；control 与 treatment 的 gitlink 用 `git update-index --add --cacheinfo 160000,<sha>,<路径>` 离线登记，sha 取自现有 `git submodule status`：
   - `cmake_modules/morse_cmake`：`8090b37305a01ea2321fb1856b0fc7ec3a70a6d2`
   - `thirdparty/doxygen-awesome-css`：`245c7c94c20eac22730ef89035967f78b77bf405`
   - `thirdparty/hptt`：`c444619b7baeca6d7f74d45199142139349e0014`
   登记后 `git ls-files -s | grep '^160000'` 必须正好九行。初始化留到各组要构建时，在根目录执行 `git submodule update --init <组目录>/thirdparty/hptt <组目录>/cmake_modules/morse_cmake`（morse_cmake 在 gitlab，需要放行网络）。
6. **treatment 的规则**：`mkdir -p cytnx_treatment_rg/.cursor`，`mv .cursor/rules cytnx_treatment_rg/.cursor/rules`，删除根目录空的 `.cursor/`。
7. **treatment 的 `.gitignore`**：上游写了 `.cursor/` 会忽略规则，要改成 `.cursor/*` 加一行 `!.cursor/rules/`，让规则受版本控制。这是 treatment 相对 baseline 唯一的 `.gitignore` 差异。根目录的 `.gitignore` 不要写 `.cursor/`，否则会盖掉这条例外。
8. 新建 `cytnx_experiment_docs/`，放入第三节列出的五份文件，另写 `experiment_protocol.md`（起点 commit、同一份任务描述、同一份验收测试、记录项）。
9. 新建根目录 `README.md`、`AGENTS.md`（只写第五节护栏）、`.gitignore`（只写 `build/`）。
10. 提交：`chore(repo): lay out baseline, control and treatment experiment groups`，带 `Co-Authored-By:` 行（`AGENTS.md` 的要求）。不 push。

## 五、护栏（写进根目录 `AGENTS.md`）

- 根目录是 `/home/cloud/workspace/Cytnx-RgFramework`。只允许存在这四个顶层目录：`cytnx_experiment_docs`、`cytnx_baseline_snapshot`、`cytnx_control_plain`、`cytnx_treatment_rg`。不得新增、改名或移动顶层目录。
- 只在被指派的那一组目录里工作，不得读写另外两组，也不得把文件从一组复制到另一组。
- `cytnx_baseline_snapshot` 永远只读，任何任务都不得修改。
- control 与 treatment 里现有的 `tests/`、`pytests/` 是验收基准，不得改动。
- `cytnx_treatment_rg/.cursor/rules/aise-*.mdc` 是人类维护的规则，agent 不得修改。
- 开始工作前先确认当前 workspace 就是被指派的组目录，并核对对话开头注入的强制规则清单：control 与 baseline 不得出现 aise 规则，treatment 必须出现。

## 六、验证

- `diff -r cytnx_baseline_snapshot cytnx_control_plain` 结果为空（排除 `build/`）。
- `diff -r cytnx_baseline_snapshot cytnx_treatment_rg` 只差 `.cursor/` 与 `.gitignore`。
- `git diff -M --summary experiment-baseline HEAD` 里，baseline 文件全部是 100% 重命名，没有内容变化。
- `git ls-files -s | grep '^160000'` 为九行。
- `cmp` 核对 `cytnx_treatment_rg/.cursor/rules/*.mdc` 与 `/home/cloud/workspace/antitrash_spec/.cursor/rules/*.mdc` 逐字节一致。
- 在 `cytnx_control_plain` 里做一次配置冒烟（用 `build-test-workflow` 技能），确认移到子目录后能配置。不在 baseline 里构建，保持原样。

## 七、已知风险

- `.github/workflows` 随 baseline 进入子目录后，GitHub 不会再读取它，CI 实际上停用。这是预期结果，不要把它移回根目录。
- 移动后根目录没有 `.pre-commit-config.yaml`，在组目录里运行 `pre-commit` 时要用 `--config <组目录>/.pre-commit-config.yaml`。目前没有安装 git hook，所以不影响提交。
- treatment 里现有代码没有 `.prg`，按 `aise-02` 的 rootless check，每个目录都会被判违规。treatment 内部怎么划出受管辖范围与遗留范围，由人类在根 `.prg` 里决定，属于下一份计划，不在本计划内。

## 八、不在本计划内

- treatment 内部的 `.prg`、`.rg`、`.trg` 与站点结构。
- v3 计划里带 `adapter`、`port` 等词的站点名重命名。
- 十平面与规则 0.2 的冲突修正，由人类修改规则文本。
