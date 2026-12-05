export default {
	'header-text': 'ディスプレイ設定',
	'sub-header-text':
		'モノクロのディスプレイを利用し、コントローラの状態やボタン操作状態を表示できます。利用しているディスプレイは以下の要件を満たすことを確認してください：',
	'list-text':
		'<1>解像度128x64のモノクロディスプレイ</1> <1>SSD1306, SH1106, SH1107 のいずれか、または互換のI2C ディスプレイICを採用</1> <1>3.3v での動作に対応</1>',
	section: {
		'hardware-header': 'ハードウェア設定',
		'screen-header': 'スクリーン設定',
		'layout-header': 'レイアウト設定',
		'mode-header': 'モード設定',
		'button-layout-header': 'ボタンレイアウト',
		'custom-layout-header': 'カスタムレイアウト (上級者向け)',
		'status-layout-header': 'ステータスバーレイアウト',
		'history-layout-header': '入力履歴レイアウト',
		'splash-image-header': 'スプラッシュイメージ',
		'splash-text-header': 'スプラッシュ文',
		'display-saver-header': 'スクリーンセイバー',
	},
	table: {
		header:
			'以下の表を参照してSDAとSCL端子割当から利用I2Cブロックを確認してください',
		'sda-scl-pins-header': 'SDA/SCL 端子',
		'i2c-block-header': 'I2C ブロック',
	},
	form: {
		'i2c-block-label': 'I2Cブロック',
		'sda-pin-label': 'SDA端子',
		'scl-pin-label': 'SCL端子',
		'i2c-address-label': 'I2C アドレス',
		'i2c-speed-label': 'I2C 速度',
		'flip-display-label': '表示反転',
		'invert-display-label': '白黒反転',
		'button-layout-label': 'ボタンレイアウト（左）',
		'button-layout-right-label': 'ボタンレイアウト（右）',
		'button-layout-orientation': 'ボタンレイアウト',
		'custom-layout-description':
			'カスタムレイアウトをJSON配列要素として入力してください。フォーマットの詳細仕様についてはドキュメントを確認してください。',
		'custom-layout-preview-tip':
			'コントローラの {{button}} 押下でライブプレビューを切り替えてください',
		'custom-layout-left-label': 'カスタムレイアウトコード（左）',
		'custom-layout-right-label': 'カスタムレイアウトコード（右）',
		'custom-layout-element-count': '{{count}} 個の要素処理完了',
		'custom-layout-empty': 'カスタムレイアウトは設定されていません',
		'custom-layout-format-button': 'フォーマット',
		'splash-mode-label': 'スプラッシュモード',
		'splash-duration-label': 'スプラッシュ表示時間 (秒, 0=常時)',
		'splash-text-lines-label': 'スプラッシュ文章',
		'splash-text-duration-label':
			'スプラッシュ文表示時間（秒, 0で常時表示）',
		'splash-text-line-label': '{{line}}行目',
		'splash-text-help':
			'1行あたり最大 {{max}} 文字で中央寄せ表示します。',
		'splash-text-preview-help':
			'Web Configモード中{{button}}押下でプレビューできます。',
		'display-saver-timeout-label':
			'スクリーンセーバータイムアウト時間 (分, 0=無効)',
		'display-saver-timeout-short-label':
			'スクリーンセーバータイムアウト時間 (分, 0=無効)',
		'screen-saver-mode-label': 'スクリーンセーバーモード',
		'inverted-label': '白黒反転',
		'power-management-header': '電源管理',
		'turn-off-when-suspended': 'サスペンド中OFFにする',
		'input-history-label': '入力履歴',
		'display-contrast-label': 'コントラスト',
		'display-state': {
			disabled: '無効',
			enabled: '有効',
		},
		'flip-display': {
			none: '無し',
			flip: '180度回転',
			mirror: '左右反転',
			'flip-mirror': '回転して左右反転',
		},
		'splash-modes': {
			enabled: '有効 (カスタムスプラッシュ)',
			'image-only': '有効 (スプラッシュイメージのみ)',
			'text-only': '有効 (スプラッシュ文のみ)',
			'image-then-text': '有効 (スプラッシュイメージ → 文)',
			'text-then-image': '有効 (スプラッシュ文 → イメージ)',
			'close-in': 'ロゴズームイン',
			'close-in-custom': 'ロゴズームインカスタム',
			disabled: '無効',
		},
		'saver-modes': {
			'display-off': 'ディスプレイオフ',
			snow: '雪',
			bounce: 'ロゴ',
			pipes: 'パイプ',
			toast: 'トースター',
		},
		'layout-modes': {
			standard: 'デフォルト',
			southpaw: '左利き',
			switched: '左右入れ替え',
		},
		'status-header': {
			'input-mode': '入力モード',
			'turbo-mode': 'ターボ',
			'dpad-mode': '十字キーモード',
			'socd-mode': 'SOCDモード',
			'macro-mode': 'マクロ',
			'profile-mode': 'プロファイル',
		},
	},
};
