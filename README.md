# ClickFix+

Mod de Geode que compensa la latencia de entrada en mobile y alinea los clicks al tick de fisica.

## Como funciona
Encola cada toque y lo inyecta en el borde del tick objetivo (tick actual menos la latencia calibrada). Emula un hold minimo para ship, ufo y wave. No modifica fisica, tps ni stats.

## Instalacion
1. Actions, bajar el artifact `clickfix-android`.
2. Instalar el .geode desde la app de Geode.

## Calibracion
Activa "Mostrar error del ultimo tap", juga un rato y subi "Latencia (ticks)" hasta que el error se acerque a 0.# FPS-BOSST-geometry-dash-