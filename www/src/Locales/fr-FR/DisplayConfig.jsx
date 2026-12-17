export default {
	'header-text': "Configuration de l'affichage",
	'sub-header-text':
		"Un écran monochrome peut être utilisé pour afficher l'état du contrôleur et l'activité des boutons. Assurez-vous que votre module d'affichage possède les attributs suivants :",
	'list-text':
		"<1>Écran monochrome avec une résolution de 128x64</1> <1>Utilise I2C avec un SSD1306, SH1106, SH1107 ou autre circuit intégré d'affichage compatible</1> <1>Supporte le fonctionnement en 3.3v</1>",
	section: {
		'hardware-header': 'Options matérielles',
		'screen-header': "Options d'écran",
		'layout-header': 'Options de disposition',
		'mode-header': 'Options de mode',
		'button-layout-header': 'Disposition des boutons',
		'custom-layout-header': 'Dispositions personnalisées (avancé)',
		'status-layout-header': "Disposition de la barre d'état",
		'history-layout-header': "Disposition de l'historique des entrées",
		'splash-image-header': 'Image de démarrage',
		'splash-text-header': 'Texte de démarrage',
		'display-saver-header': "Économiseur d'écran",
	},
	table: {
		header:
			'Utilisez ces tableaux pour déterminer quel bloc I2C sélectionner en fonction des broches SDA et SCL configurées :',
		'sda-scl-pins-header': 'Broches SDA/SCL',
		'i2c-block-header': 'Bloc I2C',
	},
	form: {
		'i2c-block-label': 'Bloc I2C',
		'sda-pin-label': 'Broche SDA',
		'scl-pin-label': 'Broche SCL',
		'i2c-address-label': 'Adresse I2C',
		'i2c-speed-label': 'Vitesse I2C',
		'flip-display-label': "Retourner l'affichage",
		'invert-display-label': "Inverser l'affichage",
		'button-layout-label': 'Disposition des boutons (Gauche)',
		'button-layout-right-label': 'Disposition des boutons (Droite)',
		'button-layout-orientation': 'Orientation de la disposition des boutons',
		'custom-layout-description':
			"Saisissez votre disposition personnalisée sous forme de tableau JSON d'éléments. Consultez la documentation pour le format correct et des exemples.",
		'custom-layout-preview-tip':
			"Activez ou désactivez l'aperçu en direct en appuyant sur {{button}} sur votre manette.",
		'custom-layout-left-label': 'Code de la disposition personnalisée (gauche)',
		'custom-layout-right-label':
			'Code de la disposition personnalisée (droite)',
		'custom-layout-element-count': '{{count}} élément(s) analysé(s)',
		'custom-layout-empty': 'Aucune disposition personnalisée définie',
		'custom-layout-format-button': 'Formater',
		'splash-mode-label': "Mode de l'écran d'accueil",
		'splash-duration-label':
			"Durée de l'écran d'accueil (en secondes, 0 pour toujours activé)",
		'splash-text-lines-label': 'Lignes du texte de démarrage',
		'splash-text-duration-label':
			'Durée du texte de démarrage (secondes, 0 pour toujours affiché)',
		'splash-text-line-label': 'Ligne {{line}}',
		'splash-text-help':
			"Jusqu'à {{max}} caractères par ligne, chacune centrée à l'écran.",
		'splash-text-preview-help':
			'En mode configuration web, appuyez sur {{button}} pour afficher un aperçu.',
		'display-saver-timeout-label': "Délai d'extinction de l'écran (en minutes)",
		'display-saver-timeout-short-label':
			"Délai de l'économiseur d'écran (min, 0 pour désactivé)",
		'screen-saver-mode-label': "Mode de l'économiseur d'écran",
		'inverted-label': 'Inversé',
		'power-management-header': "Gestion de l'alimentation",
		'turn-off-when-suspended': 'Éteindre lors de la mise en veille',
		'input-history-label': 'Historique des entrées',
		'display-contrast-label': 'Contraste de l’écran',
		'display-state': {
			disabled: 'Désactivé',
			enabled: 'Activé',
		},
		'flip-display': {
			none: 'Aucun',
			flip: 'Retourner',
			mirror: 'Miroir',
			'flip-mirror': 'Retourner et Miroir',
		},
		'splash-modes': {
			enabled: "Activé (Écran d'accueil personnalisé)",
			'image-only': 'Activé (image de démarrage uniquement)',
			'text-only': 'Activé (texte de démarrage uniquement)',
			'image-then-text': 'Activé (image puis texte)',
			'text-then-image': 'Activé (texte puis image)',
			'close-in': 'Zoom sur le logo',
			'close-in-custom': 'Zoom sur le logo personnalisé',
			disabled: 'Désactivé',
		},
		'saver-modes': {
			'display-off': 'Écran éteint',
			snow: 'Neige',
			bounce: 'Rebond du logo',
			pipes: 'Tuyaux',
			toast: 'Toast',
		},
		'layout-modes': {
			standard: 'Défaut',
			southpaw: 'Gaucher',
			switched: 'Inversé',
		},
		'status-header': {
			'input-mode': "Mode d'entrée",
			'turbo-mode': 'Turbo',
			'dpad-mode': 'Mode D-Pad',
			'socd-mode': 'Mode SOCD',
			'macro-mode': 'Macro',
			'profile-mode': 'Profil',
		},
	},
};
