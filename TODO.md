# 次バージョン計画 - v0.2 (TODO)

項目ごとにブランチを切って、上から順に小分けに進めるためのタスクリストです。

## バグ修正（優先）
- [x] **右クリックでの背景色描画が白になるバグの修正** (`fix/right-click-bg-color`)
  - エディター画面で背景色を赤などに設定しても右クリックで白が描画される問題を修正する

## リフォーム計画
### Phase 1: 安全性・バグ要因の修正
- [ ] **Creator のファイルI/O改善** (`fix/creator-file-io`)
  - `new char[]` / `delete[]` や 1バイトずつの `seekg`/`read` をやめ、`std::vector<char>` 等で一括読み書きする
  - `ReplaceColor` で 4バイト比較する際の配列末尾の境界チェックを追加する
- [ ] **保存ダイアログのメインスレッド化とキャンセル対応** (`fix/save-dialog-thread`)
  - `Dialog::SaveFile` をワーカースレッドではなくメインスレッド側で呼ぶようにする
  - ダイアログをキャンセルした場合は生成処理を中断する
- [ ] **スレッド間変数の atomic 化** (`fix/creator-atomic-progress`)
  - `DotCurrentStep`, `ByteCurrentStep` などの進捗変数を `std::atomic` にする
- [ ] **CreateProcess のコマンドライン引数修正** (`fix/create-process-buffer`)
  - 一時文字列の `.c_str()` キャストをやめ、書き換え可能なバッファ（`std::wstring` 等）を渡す

### Phase 2: 設定・データ定義の整理
- [ ] **プレート定義・サイズ定義の整理** (`refactor/plate-config`)
  - `Config::ChangeSize` やプレート一覧のハードコードをテーブル化（または外部ファイル化）する
- [ ] **リソースパスの定数化** (`refactor/resource-paths`)
  - `res\work\` や `res\template\` などのパス定数を一箇所にまとめる

### Phase 3: 構造の整理（責務の分離）
- [ ] **ドットキャンバスの分離** (`refactor/extract-canvas`)
  - `Editor` からドットデータの保持・操作ロジックを別クラスへ切り出す
- [ ] **UI・描画処理の整理** (`refactor/editor-ui`)
  - `Editor` 内のUI描画・入力処理を整理する
- [ ] **サイズ変更時の再生成処理の見直し** (`refactor/resize-handling`)
  - サイズ変更時に `Editor` を丸ごと破棄・再生成せず、必要な状態だけ更新できるようにする

## 機能追加（リフォーム後）
- [ ] **RGB入力欄の Tab / Enter フォーカス移動** (`feat/rgb-focus-navigation`)
  - `refactor/editor-ui` 完了後に、RGB入力欄を Tab や Enter で移動できるようにする
- [ ] **色の履歴機能** (`feat/color-history`) *(余裕があれば今回、難しければ次回)*
  - 最近使った色の履歴を保持・選択できるUIを追加する

---

# 今後のバージョン候補（バックログ）
- [ ] **動的に ply を生成する機能**
  - テンプレートベースから動的生成への対応（リフォーム完了後に独立した機能追加として検討）
