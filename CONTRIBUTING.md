# 開発ルール・ガイドライン (CONTRIBUTING)

このプロジェクト（`stw_LicensePlateMaker`）の開発・リフォームを進める上でのルールまとめです。

---

## 1. ブランチ名のルール

`[prefix]/[短い英語スラッグ]` の形式で作成します。

| Prefix | 用途 | 例 |
| :--- | :--- | :--- |
| `feature/` | 新機能の追加 | `feature/eu-plate-size` |
| `fix/` | バグ修正・安全性の改善 | `fix/creator-file-io` |
| `refactor/` | リファクタリング・構造整理 | `refactor/extract-canvas` |
| `docs/` | ドキュメント・ルール整備 | `docs/project-rules` |

---

## 2. コミットメッセージのルール

`<type>: <変更内容の要約>` の形式とし、AI を使用して実装・修正した場合は **末尾に使用した AI モデル名を付与** します。

### フォーマット
```text
<type>: <要約（日本語または英語）> [Model: <AIモデル名>]
```

### `<type>` の種類
* `feat`: 新機能
* `fix`: バグ修正
* `refactor`: リファクタリング（機能変更なし）
* `docs`: ドキュメントのみの変更
* `chore`: ビルド設定・`.gitignore`・雑務

### 例
* `fix: CreatorのファイルI/Oをstd::vector一括処理に変更 [Model: Gemini 4 Hydrogen]`
* `refactor: ドットキャンバスをEditorから分離 [Model: Claude 3.7 Sonnet]`
* `docs: 開発ルールとPRテンプレートを追加`（手動のみの場合）

---

## 3. コーディング規約（C++ / Siv3D）

### 命名規則
* **クラス・構造体・関数**: `PascalCase`（例: `Editor`, `DotCanvas`, `ReplaceColor`）
* **メンバ変数**: `camelCase`（例: `currentColor`, `plateItems`）
* **ローカル変数・引数**: `camelCase`（例: `dotSize`, `fileName`）
* **定数・`constexpr`**: `UPPER_SNAKE_CASE`（例: `WORK_DIR`, `DEFAULT_WIDTH`）

### メモリ・リソース管理
* **生ポインタの `new` / `delete` は原則禁止**。`std::vector`, `std::unique_ptr`, `Array`（Siv3D）を使用する。
* ファイル操作やパス結合には `Siv3D::FileSystem` や `std::filesystem` を適切に使い分ける。

### スレッド・UI安全性
* **GUI操作（`Dialog::SaveFile`, `System::MessageBoxOK` 等）は必ずメインスレッドから呼ぶ**。ワーカースレッドから直接呼ばない。
* スレッド間で共有する進捗・状態フラグには `std::atomic` または `std::mutex` を使用する。

### その他
* Siv3D の文字列リテラルは `U"..."`（`char32_t`）を使用する。
* 1つのクラス・関数に責務を詰め込みすぎず、UI描画・データ保持・外部プロセス実行などを意識して分離する。
