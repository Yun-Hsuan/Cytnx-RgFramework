---
name: 规则原样汇入计划
overview: 把 antitrash_spec/.cursor/rules 的三份 .mdc 原样复制到 Cytnx-RgFramework/.cursor/rules，不升级、不改写，并列出它们与 Cytnx 现况之间的缺口。
todos: []
isProject: false
---

---

# 规则原样汇入计划

## 范围

- 来源：`/home/cloud/workspace/antitrash_spec/.cursor/rules/`
  - `aise-00-governance.mdc`
  - `aise-01-constitution.mdc`
  - `aise-02-planes.mdc`
- 目标：`/home/cloud/workspace/Cytnx-RgFramework/.cursor/rules/`（同名三份）
- 方式：逐档 `cp`，之后逐档 `diff` 验证 byte 一致。不升级到 RFC 1.6.2，不改写任何字句。
- `docs/aise_rfc_1.6.md` 为未整理草稿，本计划不依赖它。

## 不做的事

- 不改 `AGENTS.md`、`CLAUDE.md`、`.agents/skills/*`。
- 不新增 `aise-03-cytnx-domain.mdc`（待用户决定）。
- 不动 `src/`、`include/`、`pybind/`、`cytnx/`。

## 汇入后会暴露的缺口（先记录，不在本计划内修）

- 规则是通用 rg-framework 语言，没有 C++、CUDA、pybind11 的 AST 映射。
- 规则没有 Cytnx 的数值不变量（dtype 精度顺序、`type_promote`、收缩平手规则、费米符号、GPU 原地乘除限制）。
- 规则没有 `L_max = 800` 之外的 Cytnx 文件现况盘点。
- 现有 `AGENTS.md` 的 guardrails 与规则之间可能有重叠或冲突，需要之后逐条对照。

## 验证

- `diff -r` 或逐档 `cmp`，三份必须 byte 一致。
- 不触发任何 build 或 test。

## 待用户确认

- 是否现在执行复制。
- 是否之后新增 Cytnx 专属规则档。
