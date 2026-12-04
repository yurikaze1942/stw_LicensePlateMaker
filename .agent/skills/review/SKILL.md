---
name: review
description: Review code changes, diffs, or PRs against docs/REVIEW_GUIDELINES.md and CONTRIBUTING.md. Use when the user asks to review code, check changes before committing/PR, or run /review.
---

# Code Review Skill

`stw_LicensePlateMaker` のコード変更や PR を、`docs/REVIEW_GUIDELINES.md` および `CONTRIBUTING.md` に沿ってレビューします。

## 手順

1. **変更内容の把握**
   - `git status` や `git diff`（または `git diff main...HEAD`）を実行し、変更されたファイルと差分を確認する。
   - 必要に応じて変更箇所の周辺コードも `read_file` で確認する。

2. **ガイドラインに沿ったチェック**
   - `docs/REVIEW_GUIDELINES.md` の観点（メモリ・境界安全性、スレッド・並行処理、エラーハンドリング、設計・可読性）をすべて確認する。
   - `CONTRIBUTING.md` のコーディング規約・命名規則に違反していないか確認する。

3. **レビュー結果の出力**
   - PR テンプレート（`.github/pull_request_template.md`）の `## AIレビュー結果` にそのまま貼り付けられる形式でまとめる。
   - 指摘事項がある場合は「ファイル名・行番号」「問題点」「修正案」を簡潔に記載する。
   - 問題がない場合は、確認した観点ごとにチェック済みであることを明記する。
